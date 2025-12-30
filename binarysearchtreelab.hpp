/*
  Filename   : SearchTree.hpp
  Author     : Gary M. Zoppetti, Nicoletta Beltrante
  Course     : CSCI 362
  Description: Binary search tree class, 
                 a basis for implementing associative ADTs
		 like set and map. 
*/

/************************************************************/
// Macro guard, done by professor.

#ifndef SEARCHTREE_HPP
#define SEARCHTREE_HPP

/************************************************************/
// System includes, done by professor.

#include <iostream>
#include <algorithm>
#include <iterator>
#include <queue>

/************************************************************/
// Local includes

/************************************************************/
// Using declarations, done by professor.

using std::ostream;
using std::queue;

/************************************************************/

template<typename T>
struct Node
{
  using NodePtr = Node*;

  //Constructor
  //Initializes node with data d and no children or parent.
  Node (const T& d = T ())
  : data(d), left(nullptr), right(nullptr), parent(nullptr)
  {
    
  }

  //Constructor
  //Initializes node with given data, children, and parent.
  Node (const T& d, NodePtr l, NodePtr r, NodePtr p)
  : data(d), left(l), right(r), parent(p)
  {
   
  }

  //**

  T        data;
  NodePtr  left;
  NodePtr  right;
  NodePtr  parent;
};

/************************************************************/

// Forward declaration
template <typename T>
class SearchTree;

/************************************************************/

template <typename T>
struct TreeIterator
{
  friend class SearchTree<T>;

  using Self = TreeIterator<T>;
  using NodePtr = Node<T>*;
  using ConstNodePtr = const Node<T>*;

  using difference_type = ptrdiff_t;
  using iterator_category = std::bidirectional_iterator_tag;

  using value_type = T;
  using pointer = const T*;
  using reference = const T&;

  //Constructor
  //Creates an empty tree iterator.
  TreeIterator ()
    : m_nodePtr ()
  { }

  //Constructor
  //Creates a tree iterator with m_nodePtr at n.
  explicit
  TreeIterator (ConstNodePtr n)
    : m_nodePtr (n)
  { }

  // Return node's data.
  reference
  operator* () const
  {
    return m_nodePtr->data;
  }

  // Return address of node's data member.
  pointer
  operator-> () const
  {
    return &(m_nodePtr->data);
  }

  //Pre-increment
  Self&
  operator++ ()
  {
    m_nodePtr = increment(m_nodePtr);
    return *this;
  }

  // Post-increment
  Self
  operator++ (int)
  {
    auto copy = *this;
    m_nodePtr = increment(m_nodePtr);
    return copy;
  }

  // Pre-decrement
  Self&
  operator-- ()
  {
    m_nodePtr = decrement (m_nodePtr);
    return *this;
  }

  // Post-decrement
  Self
  operator-- (int)
  {
    auto copy = *this;
    m_nodePtr = decrement (m_nodePtr);
    return copy; 
  }

  //Done by professor.
  bool
  operator== (const Self& i) const
  {
    return m_nodePtr == i.m_nodePtr;
  }

  //Done by professor.
  bool
  operator!= (const Self& i) const
  {
    return m_nodePtr != i.m_nodePtr;
  }

private:
  
  //Increment method.
  //Returns in-order successor of node n.
  static ConstNodePtr
  increment (ConstNodePtr n)
  {
    //If n has a right subtree, find the right subtree's leftmost node.
    if(n->right != nullptr){
      n = n->right;
      while(n->left != nullptr){
        n = n->left;
      }
      return n;
    }

    //If not, move up tree until n is a left child.
    //Parent is then the successor.
    else{
      while(n->parent->right == n && n->parent->parent != n){
        n = n->parent;
      }
      return n->parent;
    }
  }

  //Decrement method.
  //Finds in-order predecessor of node n.
  static ConstNodePtr
  decrement (ConstNodePtr n)
  {
    //If n has a left subtree, then find left subtree's rightmost node.
    if(n->left != nullptr){
      n = n->left;
      while(n->right != nullptr){
        n = n->right;
      }
      return n;
    }

    //If not, move up tree until n is a right child.
    //Parent is then predecessor.
    else{
      while(n->parent->left == n && n->parent->parent != n){
        n = n->parent;
      }
      return n->parent;
    }
  }

  // FOR TESTING, otherwise would be PRIVATE
public:

  ConstNodePtr m_nodePtr;
};

/************************************************************/

template <typename T>
class SearchTree
{
  friend class TreeIterator<T>;

public:

  // Type aliases written by professor.
  using value_type = T;
  using pointer =  T*;
  using const_pointer = const T*;
  using reference = T&;
  using const_reference = const T&;

  using iterator = TreeIterator<T>;
  using const_iterator = TreeIterator<T>;

  // Header parent points to root of tree or is nullptr
  //   if the tree is empty.
  // Header left points to LARGEST node or is nullptr
  //   if the tree is empty.  
  // Header right points to SMALLEST node or is nullptr
  //   if the tree is empty.
  // size represents the number of elements in the tree.
  SearchTree ()
    : m_header (), m_size (0)
  {
  }

  // Copy constructor
  SearchTree (const SearchTree& t)
  : m_header(), m_size()
  {
    m_header.parent = nullptr;
    //Initialize left and right to reference m_header, 
    // to ensure it functions as an empty tree.
    m_header.left = &m_header;
    m_header.right = &m_header;
    m_size = 0;

    //If tree t is empty, there is nothing to copy.
    if(t.m_header.parent == nullptr) return;
    
    //If not, then copy tree rooted at t.
    if(t.m_header.parent != nullptr){
      copySubtree(t.m_header.parent);
    }
    //Update header pointers
    m_header.right = minimum(m_header.parent);
    m_header.left = maximum(m_header.parent);
  }

  //Destructor method.
  ~SearchTree ()
  {
    clear ();
  }

  // Return whether the tree is empty.
  bool
  empty () const
  {
    return m_size == 0;
  }

  // Return the size.
  size_t
  size () const
  {
    return m_size;
  }

  // Depth method.
  // Uses recursive depth helper method.
  int
  depth () const
  {
    return depth (m_header.parent);
  }
  
  // Return an iterator pointing to the smallest element. 
  iterator
  begin ()
  {
    return iterator(m_header.right);
  }

  const_iterator
  begin () const
  {
    return const_iterator(m_header.right);
  }

  // Return an iterator pointing one beyond the last element,
  //   i.e. the header node. 
  iterator
  end ()
  {
    return iterator(&m_header);
  }

  
  const_iterator
  end () const
  {
    return const_iterator(&m_header);
  }

  //Method completed by professor.
  //Find parameter v within the tree.
  iterator
  find (const T& v) const
  {
    // Call private helper method
    ConstNodePtr n = findHelper (v);
    if (n == nullptr)
    {
      // Wasn't found so return end ()
      n = &m_header;
    }
    return iterator (n);
  }

  //Method completed by professor.
  //Insert method, uses another recursive insert method.
  std::pair<iterator, bool>
  insert (const T& v)
  {
    NodePtr insertedNode = insert (v, m_header.parent, &m_header);
    bool inserted = insertedNode != nullptr;
    if (inserted)
    {
      // Update header right to point to smallest node
      if (m_header.right == nullptr || v < m_header.right->data)
        m_header.right = insertedNode;
      // Update header left to point to largest node
      if (m_header.left == nullptr || v > m_header.left->data)
        m_header.left = insertedNode;
    }
    return { iterator (insertedNode), inserted };
  }

  // Method completed by professor.
  // Erase method, uses another recursive erase method.
  size_t
  erase (const T& v)
  {
    // Update header right to point to smallest node
    if (m_header.right != nullptr && v == m_header.right->data)
      m_header.right =
        const_cast<NodePtr> (iterator::increment (m_header.right));
    // Update header left to point to largest node
    else if (m_header.left != nullptr && v == m_header.left->data)
      m_header.left =
        const_cast<NodePtr> (iterator::decrement (m_header.left));
    
    bool erased = erase (v, m_header.parent);
    // If we erased the last value set header left and right to nullptr
    if (erased && empty ())
      m_header.left = m_header.right = nullptr;
    
    return erased ? 1 : 0;
  }

  // Clear method.
  // Delete all nodes, set header's parent, left, and right links to nullptr,
  // and set size to 0. Utilizes a private, recursive "clear" declared below. 
  void
  clear ()
  {
    clear(m_header.parent);
    m_header.parent = nullptr;
    m_header.left = nullptr;
    m_header.right = nullptr;
    m_size = 0;
  }

  void
  printInOrder (ostream& out) const
  {
    printInOrder (out, m_header.parent);
  }

  void
  printLevelOrder (ostream& out) const
  {
    printLevelOrder (out, m_header.parent);
  }

private:

  using Node = struct Node<T>;
  using NodePtr = Node*;
  using ConstNodePtr = const Node*;

  // Calculates depth of tree rooted at r.
  int
  depth (ConstNodePtr r) const
  {
    //If tree is empty, return -1.
    if (r == nullptr){
      return -1;
    }
    //Otherwise, find maximum from depth of left subtree vs right and add 1.
    return std::max (depth (r->left), depth (r->right)) + 1;
  }

  //Finds minimum of tree rooted at r.
  NodePtr
  minimum (NodePtr r) const
  {
    //If tree is empty, return nullptr.
    if(r == nullptr){
      return nullptr;
    }
    //While there is a left subtree, continue left. 
    while(r->left != nullptr){
      r = r->left;
    }
    //When there is no longer a left subtree, return r.
    return r;
  }

  //Finds maximum of tree rooted at r.
  NodePtr
  maximum (NodePtr r) const
  {
    //If tree is empty, return nullptr.
    if(r == nullptr){
      return nullptr;
    }
    //While there is a right subtree, continue right.
    while(r->right != nullptr){
      r = r->right;
    }
    //When there is no longer a right subtree, return r.
    return r;
  }

  //Helper method for find.
  //Searches for a node containing value v within the tree.
  ConstNodePtr
  findHelper (const T& v) const
  {
    //Set current to be the root of the tree.
    Node* current = m_header.parent;
    //Traverses tree until we reach a nullptr.
    while(current != nullptr){
      //If v is less than current's data, search left subtree.
      if(v < current->data){
        current = current->left;
      }
      //If v is greater than current's data, search right subtree.
      else if(v > current->data){
        current = current->right;
      }
      //Otherwise, v = current's data, and value has been found.
      else{
        return current;
      }
    }
    //Value was not found in the tree.
    return nullptr;
  }

  //Inserts new node into the tree.
  NodePtr
  insert (const T& v, NodePtr& r, NodePtr parent)
  {
    //Base case: empty tree/found insertion point.
    if(r == nullptr){
      //Increment size.
      ++m_size;
      //Create new node.
      r = new Node(v, nullptr, nullptr, parent);
      return r;
    }
    //If v is less than r's data,
    //Recursively call insert on left subtree.
    if(v < r->data){
      return insert(v, r->left, r);
    }

    //If v is greater than r's data,
    //Recursively call insert on right subtree.
    if(v > r->data){
      return insert(v, r->right, r);
    }

    //If v is equal to r's data, then do nothing.
    else{
      return nullptr;
    }
  }

  //Erases node from subtree.
  bool
  erase (const T& v, NodePtr& r)
  {
    //Base case: tree is empty.
    if(r == nullptr) return false;
    //If v is less than r's data, 
    //Recursively call erase on left subtree..
    if(v < r->data)
      return erase(v, r->left);
    //If v is greater than r's data,
    //Recursively call erase on right subtree..
    else if(v > r->data)
      return erase(v, r->right);
    //Node to be erased is found.
    else{
    //Node has two children.
      if(r->left != nullptr && r->right != nullptr){
        //Set data to be smallest value in right subtree.
        r->data = minimum(r->right)->data;
      }
      //Node has at most one child.
      //Assign child as r->left if there is a left, otherwise it is r->right.
      NodePtr child = r->left ? r-> left : r->right;
      //Update child's parent pointer.
      if(child){
        child->parent = r->parent;
      }
      //Delete current node.
      delete r;
      //Update parent's pointer to child (nullptr if no children).
      r = child;
      //Reduce size.
      --m_size;
      return true;
    }
  }

  //Recursively clears subtree.
  void
  clear (NodePtr r)
  {
    //If there is nothing to delete, return.
    if(r == nullptr) return;
    //Recursively clear left and right subtrees, then delete current node.
    clear(r->left);
    clear(r->right);
    delete r;
  }

  //Recursively prints values of subtree rooted at r in-order.
  //In-order being left, root, right.
  void
  printInOrder (ostream& out, NodePtr r) const
  {
    //If the subtree is not empty.
    if (r != nullptr)
    {
      //Print left subtree
      printInOrder (out, r->left);
      //Print current node's data.
      out << r->data << " ";
      //Print right subtree.
      printInOrder (out, r->right);
    }
  }

  //Prints values of subtree rooted at r in level-order (breadth-first)
  //Null nodes printed as "- ", Levels separated by "| ".
  void
  printLevelOrder (ostream& out, NodePtr r) const
  {
    //Base case: empty tree.
    if(r == nullptr) return;

    //Create queue to hold nodes for BFS.
    std::queue<NodePtr> q;
    //Begin with root.
    q.push (r);
    //Calculate maximum depth of tree.
    size_t maxDepth = depth(r);

    for(size_t level = 0; level <= maxDepth; ++level){
      //Calculate maximum number of nodes at current level.
      size_t NumOfNodes = std::pow(2, level);
      
      for(size_t i = 0; i < NumOfNodes; ++i){
        //Stop loop if there are no nodes in the queue.
        if(q.empty()) break;
        //Get next node in the queue.
        NodePtr node = q.front();
        q.pop();
        if(node != nullptr){
          //Print value of current node.
          out << node->data << " ";
          //Add left child to queue.
          q.push(node->left);
          //Add right child to queue.
          q.push(node->right);
        }
        else{
          //Print placeholders for null node.
          out << "- ";
          //Keep placeholders in queue for children.
          q.push(nullptr);
          q.push(nullptr);
        }
      }
      //If the level is not the maximum (last) level.
      if(level != maxDepth){
        //Print symbol for level separator.
        out << "| ";
      }
    }
  }
  

private:

  Node   m_header;
  size_t m_size;

  //Helper method for copy constructor.
  //Copies subtree rooted at r into current tree.
  void copySubtree(NodePtr r){
    //If tree is empty, return.
    if(r == nullptr) return;
    //Insert r's data into tree.
    insert(r->data);
    //Recursively traverse left subtree.
    copySubtree(r->left);
    //Recursively traverse right subtree.
    copySubtree(r->right);
  }
};

/************************************************************/
 
template<typename T>
ostream&
operator<< (ostream& out, const SearchTree<T>& tree)
{
  out << "[ ";
  tree.printLevelOrder (out);
  out << "]";

  return out;
}

/************************************************************/

#endif

/************************************************************/
