/**
 * @file exprtreenode.h
 * @brief Expression tree node for E++ language
 * @details Defines nodes used to build an abstract syntax tree (AST) representing
 *          arithmetic expressions and variable assignments in the E++ language.
 */
#pragma once
#include <string>
using namespace std;

/**
 * @class ExprTreeNode
 * @brief Node in an expression syntax tree
 * @details Represents either an operator (ADD, SUB, MUL, DIV), operand (VAL, VAR),
 *          or statement (DEL, RET) in the E++ expression tree.
 */
class ExprTreeNode {
public:
    /// Node type: "ADD", "SUB", "MUL", "DIV", "VAL" (literal), "VAR" (variable),
    /// "DEL" (delete), ":=" (assignment), or "RET" (return)
    string type;

    /// Variable name (identifier), used when type is "VAR"
    string id;
    
    /// Numeric value, used when type is "VAL"
    int num;

    /// Pointer to left child in expression tree
    ExprTreeNode* left = NULL;
    
    /// Pointer to right child in expression tree
    ExprTreeNode* right = NULL;

    /// @brief Default constructor
    ExprTreeNode();
    
    /// @brief Constructor with type and value
    /// @param t The node type (e.g., "ADD", "VAL", "VAR")
    /// @param v The numeric value if applicable
    ExprTreeNode(string t,int v);

    /// @brief Destructor
    ~ExprTreeNode();
};