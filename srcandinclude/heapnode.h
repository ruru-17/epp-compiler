/**
 * @file heapnode.h
 * @brief Binary heap node structure for min-heap implementation
 * @details Defines a node structure used in the binary min-heap data structure
 *          to manage memory allocation in the compiler.
 */
#pragma once
#include <string>
using namespace std;

/**
 * @class HeapNode
 * @brief Node structure for a binary min-heap
 * @details Represents a single node in a binary heap with value and pointer references
 *          to parent and child nodes.
 */
class HeapNode{
  public:
  int val;                  ///< Value stored in the node
  HeapNode* par = NULL;     ///< Pointer to parent node
  HeapNode* left = NULL;    ///< Pointer to left child
  HeapNode* right = NULL;   ///< Pointer to right child
  
  /// @brief Default constructor
  HeapNode();
  
  /// @brief Constructor with value
  /// @param _val The integer value to store in the node
  HeapNode(int _val);
  
  /// @brief Destructor
  ~HeapNode();
};