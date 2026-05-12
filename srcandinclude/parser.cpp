/**
 * @file parser.cpp
 * @brief Implementation of Parser class for E++ expressions
 */
#include "parser.h"

/// @brief Default constructor initializing the parser
Parser::Parser()
{
    symtable = new SymbolTable();
}

/// @brief In-order traversal helper function (for debugging)
/// @param root The root of the subtree to traverse
void inorder(ExprTreeNode *root)
{
    if (!root)
    {
        return;
    }
    inorder(root->left);
    inorder(root->right);
}

/// @brief Parse an E++ expression and build expression tree
/// @param expression A vector of tokens from an E++ statement
/// @details Implements a stack-based parser that builds an expression tree
///          in postfix notation, handling operators +, -, *, / and variables.
void Parser::parse(vector<string> expression)
{
    vector<string> operator_stack;
    vector<ExprTreeNode *> node_stack;
    ExprTreeNode *root = new ExprTreeNode(":=", 0);
    for (int i = 2; i < expression.size(); i++)
    {
        if (expression[i] == ")")
        {
            if (operator_stack.back() == "+")
            {
                ExprTreeNode *newnode = new ExprTreeNode("ADD", 0);
                operator_stack.pop_back();
                operator_stack.pop_back();
                newnode->right = node_stack.back();
                node_stack.pop_back();
                newnode->left = node_stack.back();
                node_stack.pop_back();
                node_stack.push_back(newnode);
            }
            else if (operator_stack.back() == "-")
            {
                ExprTreeNode *newnode = new ExprTreeNode("SUB", 0);
                operator_stack.pop_back();
                operator_stack.pop_back();
                newnode->right = node_stack.back();
                node_stack.pop_back();
                newnode->left = node_stack.back();
                node_stack.pop_back();
                node_stack.push_back(newnode);
            }
            else if (operator_stack.back() == "*")
            {
                ExprTreeNode *newnode = new ExprTreeNode("MUL", 0);
                operator_stack.pop_back();
                operator_stack.pop_back();
                newnode->right = node_stack.back();
                node_stack.pop_back();
                newnode->left = node_stack.back();
                node_stack.pop_back();
                node_stack.push_back(newnode);
            }
            else if (operator_stack.back() == "/")
            {
                ExprTreeNode *newnode = new ExprTreeNode("DIV", 0);
                operator_stack.pop_back();
                operator_stack.pop_back();
                newnode->right = node_stack.back();
                node_stack.pop_back();
                newnode->left = node_stack.back();
                node_stack.pop_back();
                node_stack.push_back(newnode);
            }
        }
        else if (expression[i] == "+" || expression[i] == "-" || expression[i] == "*" || expression[i] == "/" || expression[i] == "(")
        {
            operator_stack.push_back(expression[i]);
        }
        else if (isdigit(expression[i][0])) // value
        {
            ExprTreeNode *newnode = new ExprTreeNode("VAL", stoi(expression[i]));
            node_stack.push_back(newnode);
        }
        else // variable
        {
            ExprTreeNode *newnode = new ExprTreeNode("VAR", 0);
            newnode->id = expression[i];
            node_stack.push_back(newnode);
        }
    }
    root->right = node_stack[0];
    expr_trees.push_back(root);
    if (expression[0] == "del")
    {
        root->left = new ExprTreeNode("DEL", 0);
        last_deleted = symtable->search(root->right->id);
        symtable->remove(root->right->id);
    }
    else if (expression[0] == "ret")
    {
        root->left = new ExprTreeNode("RET", 0);
    }
    else
    {
        root->left = new ExprTreeNode("VAR", 0);
        root->left->id = expression[0];
        symtable->insert(expression[0]); // case of insertion of existing value handled in symnode::insertion()
    }
}
void deconstruct(ExprTreeNode *root)
{
    if (root != NULL)
    {
        deconstruct(root->left);
        deconstruct(root->right);
        delete root;
    }
}

Parser::~Parser()
{
    for (int i = 0; i < expr_trees.size(); i++)
    {
        deconstruct(expr_trees[i]);
    }
    delete symtable;
}