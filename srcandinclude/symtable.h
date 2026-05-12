/**
 * @file symtable.h
 * @brief Symbol table using AVL tree for variable management
 * @details Manages variable names and their assigned memory addresses using
 *          a self-balancing AVL binary search tree for O(log n) operations.
 */
#pragma once
#include "symnode.h"
#include "string"
using namespace std;

/**
 * @class SymbolTable
 * @brief Symbol table for variable name to memory address mapping
 * @details Maintains a balanced binary search tree of variables with their
 *          assigned memory addresses. Provides efficient insertion, deletion,
 *          and lookup operations.
 */
class SymbolTable {
private:
    int size = 0;             ///< Number of variables in the symbol table
    SymNode* root = NULL;     ///< Root of the AVL tree

public: 

    /// @brief Constructor
    SymbolTable();
    
    /// @brief Destructor
    ~SymbolTable();

    /// @brief Insert a variable name into the symbol table
    /// @param k The variable name to insert
    /// @details Inserts the key without assigning an address initially.
    ///          Does nothing if key already exists.
    void insert(string k);

    /// @brief Remove a variable from the symbol table
    /// @param k The variable name to remove
    /// @details Removes both the key and its associated memory address.
    void remove(string k);
 
    /// @brief Search for a variable's memory address
    /// @param k The variable name to search for
    /// @return The memory address if found, -1 if not found, -2 if not inserted
    int search(string k);

    /// @brief Assign a memory address to a variable
    /// @param k The variable name
    /// @param idx The memory address to assign
    void assign_address(string k,int idx);

    /// @brief Get the number of variables in the symbol table
    /// @return The size (number of entries)
    int get_size();

    /// @brief Get the root node of the AVL tree
    /// @return Pointer to the root SymNode
    SymNode* get_root();
};