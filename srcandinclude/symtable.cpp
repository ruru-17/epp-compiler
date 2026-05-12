/**
 * @file symtable.cpp
 * @brief Implementation of SymbolTable class
 */
#include "symtable.h"

/// @brief In-order traversal helper for symbol table (debugging)
/// @param root The root of the subtree to traverse
void inorder(SymNode *root)
{
    if (!root)
    {
        return;
    }
    inorder(root->left);
    string x = {root->left ? root->left->key : "NULL"};
    string y = {root->right ? root->right->key : "NULL"};
    string z = {root->par ? root->par->key : "NULL"};
    inorder(root->right);
}

/// @brief Constructor initializing an empty symbol table
SymbolTable::SymbolTable()
{
    root = NULL;
    size = 0;
}

/// @brief Get height of a node in the AVL tree
/// @param root The node to check
/// @return Height of the node, or -1 if node is NULL
int height(SymNode *root)
{
    return {root ? root->height : -1};
}

/// @brief Insert a variable name into the symbol table
/// @param k The variable name to insert
/// @details Uses AVL tree insertion with automatic rebalancing.
///          Exits early if key already exists.
void SymbolTable::insert(string k)
{
    if (search(k) != -2)
    {
        return;
    }
    size++;
    SymNode *current = root;
    SymNode *parent = NULL;
    if (!root)
    {
        root = new SymNode(k);
        return;
    }
    bool flag;
    while (current)
    {
        parent = current;
        if (k < current->key)
        {
            current = current->left;
            flag = 0;
        }
        else
        {
            current = current->right;
            flag = 1;
        }
    }
    if (flag == 0)
    {
        parent->left = new SymNode(k);
        parent->left->par = parent;
    }
    else
    {
        parent->right = new SymNode(k);
        parent->right->par = parent;
    }
    current = parent;
    while (current)
    {
        current->height = max(height(current->left), height(current->right)) + 1;
        current = current->par;
    }

    // rotation
    current = parent;
    
    while (current)
    {
        if (height(current->right) - height(current->left) > 1)
        {
            if (height(current->right->left) > height(current->right->right))
            {

                if (root != current)
                {
                    current = current->RightLeftRotation();
                }
                else
                {
                    root = current->RightLeftRotation();
                    current = root;
                }
            }

            else
            {
                if (current == root)
                {
                    root = current->LeftLeftRotation();
                    current = root;
                }
                else
                {
                    current = current->LeftLeftRotation();
                }
            }
        }
        else if (height(current->left) - height(current->right) > 1)
        {
            if (height(current->left->right) > height(current->left->left))
            {
                if (current == root)
                {

                    root = current->LeftRightRotation();
                    current = root;
                }
                else
                {
                    current = current->LeftRightRotation();
                }
            }

            else
            {
                if (current == root)
                {
                    root = current->RightRightRotation();
                    current = root;
                }
                else
                {
                    current = current->RightRightRotation();
                }
            }
        }
        current = current->par;
    }
}

/// @brief Remove a variable from the symbol table
/// @param k The variable name to remove
/// @details Removes the node and rebalances the AVL tree
void SymbolTable::remove(string k)
{
    size--;
    SymNode *current = root;
    while (current->key != k)
    {
        if (current->key > k)
        {
            current = current->left;
        }
        else
        {
            current = current->right;
        }
    }
    SymNode *temp = current->par;
    if (!(current->left || current->right))
    {
        if (current->par)
        {
            if (current->par->left == current)
            {
                current->par->left = NULL;
            }
            else
            {
                current->par->right = NULL;
            }
        }
        else{
            root = NULL;
        }
        delete current;
        current = temp;
        while (current)
        {
            current->height = max(height(current->left), height(current->right)) + 1;
            current = current->par;
        }
        current = temp;
    }
    else if ((current->left || current->right) && !((current->left && current->right)))
    {
        if (current->left)
        {
            current->left->par = current->par;
            if (current->par)
            {
                if (current->par->left == current)
                {
                    current->par->left = current->left;
                }
                else
                {
                    current->par->right = current->left;
                }
            }
            else
            {
                root = current->left;
            }
            delete current;
        }
        else
        {
            current->right->par = current->par;
            if (current->par)
            {
                if (current->par->left == current)
                {
                    current->par->left = current->right;
                }
                else
                {
                    current->par->right = current->right;
                }
            }
            else
            {
                root = current->right;
            }
            delete current;
        }
        current = temp;
        while (current)
        {
            current->height = max(height(current->left), height(current->right)) + 1;
            current = current->par;
        }
        current = temp;
    }
    else
    {
        SymNode *succ = current->right;
        while (succ->left)
        {
            succ = succ->left;
        }
        if (succ == current->right)
        {
            succ->left = current->left;
            succ->left->par = succ;
            succ->par = current->par;
            if (current->par)
            {
                if (current->par->left == current)
                {
                    current->par->left = succ;
                }
                else
                {
                    current->par->right = succ;
                }
            }
            else
            {
                root = succ;
            }
            delete current;
            current = succ;
            while (current)
            {
                current->height = max(height(current->left), height(current->right)) + 1;
                current = current->par;
            }
            current = succ;
        }
        else
        {
            if (current->par)
            {
                if (current->par->left == current)
                {
                    current->par->left = succ;
                }
                else
                {
                    current->par->right = succ;
                }
            }
            else
            {
                root = succ;
            }
            succ->left = current->left;
            succ->right = current->right;
            succ->left->par = succ;
            succ->right->par = succ;
            succ->par->left = NULL;

            SymNode *succpar = succ->par;
            succ->par = current->par;
            delete current;
            current = succpar;
            while (current)
            {
                current->height = max(height(current->left), height(current->right)) + 1;
                current = current->par;
            }
            current = succpar;
        }
    }
    // rotation
    while (current)
    {
        if (height(current->right) - height(current->left) > 1) //right heavy
        {
            if (height(current->right->left) > height(current->right->right)) //right child is left heavy
            {
                if (current == root)
                {

                    root = current->RightLeftRotation();
                    current = root;
                }
                else
                {
                    current = current->RightLeftRotation();
                }
            }

            else
            {
                if (current == root)
                {
                    root = current->LeftLeftRotation();
                    current = root;
                }
                else
                {
                    current = current->LeftLeftRotation();
                }
            }
        }
        else if (height(current->left) - height(current->right) > 1)
        {
            if (height(current->left->right) > height(current->left->left))
            {
                if (root != current)
                {
                    current = current->LeftRightRotation();
                }
                else
                {
                    root = current->LeftRightRotation();
                    current = root;
                }
            }

            else
            {
                if (current == root)
                {
                    root = current->RightRightRotation();
                    current = root;
                }
                else
                {
                    current = current->RightRightRotation();
                }
            }
        }
        current = current->par;
    }
}

/// @brief Search for a variable's memory address
/// @param k The variable name to search for
/// @return The memory address if found and assigned, -1 if not found, -2 if not inserted
int SymbolTable::search(string k)
{
    SymNode *current = root;
    while (current && current->key != k)
    {
        if (k < current->key)
        {
            current = current->left;
        }
        else
        {
            current = current->right;
        }
    }
    if (!current)
    {
        return -2;
    }
    return current->address;
}

/// @brief Assign a memory address to a variable
/// @param k The variable name
/// @param idx The memory address to assign
/// @details Sets the address field for the specified variable node
void SymbolTable::assign_address(string k, int idx)
{
    SymNode *current = root;
    while (current->key != k)
    {
        if (k < current->key)
        {
            current = current->left;
        }
        else
        {
            current = current->right;
        }
    }
    current->address = idx;
}

/// @brief Get the number of variables in the symbol table
/// @return The count of entries
int SymbolTable::get_size()
{
    return size;
}

/// @brief Get the root of the AVL tree
/// @return Pointer to the root SymNode
SymNode* SymbolTable::get_root()
{
    return root;
}
void recdestructor(SymNode *root)
{
    if (!root)
    {
        return;
    }
    recdestructor(root->left);
    recdestructor(root->right);
    delete root;
}

SymbolTable::~SymbolTable()
{
    recdestructor(root);
}