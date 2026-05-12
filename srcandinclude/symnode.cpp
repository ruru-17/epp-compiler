/**
 * @file symnode.cpp
 * @brief Implementation of SymNode class with AVL rotations
 */
#include "symnode.h"

/// @brief Default constructor
SymNode::SymNode()
{
    key = "";
    height = 0;
    par = NULL;
    left = NULL;
    right = NULL;
}

/// @brief Calculate height of a node
/// @param root The node to calculate height for
/// @return Height of the node, or -1 if node is NULL
int height2(SymNode *root)
{
    return {root ? root->height : -1};
}

/// @brief Parameterized constructor
/// @param k The variable name (key) for this node
SymNode::SymNode(string k)
{
    key = k;
    height = 0;
    par = NULL;
    left = NULL;
    right = NULL;
}

/// @brief Left-Left rotation: right rotation of this node
/// @return Pointer to the new root (the child that moved up)
SymNode *SymNode::LeftLeftRotation()
{

    SymNode *temp = this->right;
    this->right = temp->left;
    if (this->right)
    {
        this->right->par = this;
    }
    temp->left = this;
    temp->par = this->par;

    if (this->par)
    {
        if (this->par->left == this)
        {
            temp->par->left = temp;
        }
        else
        {
            temp->par->right = temp;
        }
    }
    this->par = temp;
    SymNode *current = this;
    while (current)
    {
        current->height = max(height2(current->left), height2(current->right)) + 1;
        current = current->par;
    }
    return temp;
}

/// @brief Right-Right rotation: left rotation of this node
/// @return Pointer to the new root (the child that moved up)
SymNode *SymNode::RightRightRotation()
{
    SymNode *temp = this->left;
    this->left = temp->right;
    if (this->left)
    {
        this->left->par = this;
    }
    temp->right = this;
    temp->par = this->par;

    if (this->par)
    {
        if (this->par->right == this)
        {
            temp->par->right = temp;
        }
        else
        {
            temp->par->left = temp;
        }
    }
    this->par = temp;
    SymNode *current = this;
    while (current)
    {
        current->height = max(height2(current->left), height2(current->right)) + 1;
        current = current->par;
    }
    return temp;
}

/// @brief Left-Right rotation: first left rotate child, then right rotate this
/// @return Pointer to the new root
SymNode *SymNode::LeftRightRotation()
{
    /*  a                c
         \              / \
          b  ->        a   b
         /
        c
    */

    this->left = this->left->LeftLeftRotation();
    return RightRightRotation();
}

/// @brief Right-Left rotation: first right rotate child, then left rotate this
/// @return Pointer to the new root
SymNode *SymNode::RightLeftRotation()
{
    this->right = this->right->RightRightRotation();
    return LeftLeftRotation();
}

/// @brief Destructor
SymNode::~SymNode()
{
}