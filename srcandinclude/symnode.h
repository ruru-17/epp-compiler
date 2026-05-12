/**
 * @file symnode.h
 * @brief AVL Tree node for symbol table implementation
 * @details Defines a self-balancing binary search tree node with AVL rotation operations
 *          used for efficient variable name lookup in the symbol table.
 */
#pragma once
#include "string"
using namespace std;

/**
 * @class SymNode
 * @brief AVL Tree node for symbol table
 * @details Implements a balanced BST node with height tracking and automatic rotation
 *          to maintain O(log n) search, insert, and delete operations.
 */
class SymNode {
public:
    string key;               ///< Variable name stored in this node
    int height;               ///< Height of subtree rooted at this node
    int address=-1;           ///< Memory address assigned to the variable (-1 if unassigned)
    
    SymNode* par = NULL;      ///< Pointer to parent node
    SymNode* left = NULL;     ///< Pointer to left child (smaller keys)
    SymNode* right = NULL;    ///< Pointer to right child (larger keys)

    /// @brief Default constructor
    SymNode();
    
    /// @brief Constructor with key
    /// @param k The variable name (key) for this node
    SymNode(string k);

    /// @brief Left-Left AVL rotation (case 1: right rotation)
    /// @return Pointer to the new root after rotation
    SymNode* LeftLeftRotation();
    
    /// @brief Right-Right AVL rotation (case 2: left rotation)
    /// @return Pointer to the new root after rotation
    SymNode* RightRightRotation();
    
    /// @brief Left-Right AVL rotation (case 3: left then right rotation)
    /// @return Pointer to the new root after rotation
    SymNode* LeftRightRotation();
    
    /// @brief Right-Left AVL rotation (case 4: right then left rotation)
    /// @return Pointer to the new root after rotation
    SymNode* RightLeftRotation();

    /// @brief Destructor
    ~SymNode();
    
};