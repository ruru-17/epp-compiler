/**
 * @file minheap.h
 * @brief Binary min-heap for memory location management
 * @details Implements a complete binary min-heap to efficiently track and allocate
 *          the smallest available memory addresses to variables.
 */
#pragma once
#include "heapnode.h"
using namespace std;

/**
 * @class MinHeap
 * @brief Binary min-heap data structure
 * @details Maintains a min-heap of memory addresses to optimize memory allocation,
 *          always providing the smallest available address for new variables.
 */
class MinHeap{
  private:
  int size = 0;             ///< Number of elements in the heap
  
  public:
  HeapNode* root = NULL;    ///< Pointer to the root of the binary heap

  /// @brief Default constructor
  MinHeap();
  
  /// @brief Destructor
  ~MinHeap();

  /// @brief Insert a value into the heap
  /// @param num The integer value to insert
  /// @details Adds the value at the next available leaf position and
  ///          maintains heap property by percolating up.
  void push_heap(int num);
  
  /// @brief Get the minimum value in the heap
  /// @return The smallest value (at the root)
  /// @pre The heap must not be empty
  int get_min();
  
  /// @brief Delete the minimum element from the heap
  /// @details Removes the root and restores heap property by percolating down.
  void pop();
};