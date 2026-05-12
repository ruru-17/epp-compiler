/**
 * @file exprtreenode.cpp
 * @brief Implementation of ExprTreeNode class
 */
#include "exprtreenode.h"


/// @brief Default constructor
ExprTreeNode::ExprTreeNode(){
}

/// @brief Parameterized constructor
/// @param t The type of node (ADD, SUB, MUL, DIV, VAL, VAR, DEL, RET, :=)
/// @param v The numeric value for nodes of type VAL
ExprTreeNode::ExprTreeNode(string t,int v){
  type = t;
  num = v;
}

/// @brief Destructor
ExprTreeNode::~ExprTreeNode(){

}

