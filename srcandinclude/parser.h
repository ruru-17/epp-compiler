/**
 * @file parser.h
 * @brief Parser for E++ language expressions
 * @details Converts tokenized E++ expressions into expression syntax trees
 *          and manages a symbol table for variable tracking.
 */
#pragma once
#include "exprtreenode.h"
#include "symtable.h"
#include <vector>
using namespace std;

/**
 * @class Parser
 * @brief E++ expression parser
 * @details Parses tokenized E++ expressions into binary expression trees,
 *          handles variable declarations, deletions, and manages the symbol table
 *          for tracking variable names and addresses.
 */
class Parser {
public:
    vector<ExprTreeNode*> expr_trees;
    SymbolTable* symtable;
    int last_deleted; 
    Parser();
    ~Parser();
    
    
    void parse(vector<string> expression);
};