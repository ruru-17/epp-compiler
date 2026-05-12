/**
 * @file eppcompiler.cpp
 * @brief Implementation of EPPCompiler class
 */
#include "eppcompiler.h"


/// @brief Default constructor
EPPCompiler::EPPCompiler()
{
}

/// @brief Constructor with output file and memory limit
/// @param out_file The output file path for TARG code
/// @param mem_limit The maximum number of memory locations available
/// @details Initializes the compiler and populates the heap with all available
///          memory addresses from 0 to mem_limit-1
EPPCompiler::EPPCompiler(string out_file, int mem_limit)
{
    output_file = out_file;
    for (int i = 0; i < mem_limit; i++)
    {
        least_mem_loc.push_heap(i);
    }
}

/// @brief Compile a list of E++ expressions
/// @param code A vector of tokenized E++ statements
/// @details Main compilation loop: parses each statement, manages memory allocation,
///          generates TARG instructions, and writes to output file
void EPPCompiler::compile(vector<vector<string>> code)
{
    for (int i = 0; i < code.size(); i++)
    {
        targ.parse(code[i]);
        if (code[i][0] == "del")
        {
            least_mem_loc.push_heap(targ.last_deleted);
        }
        else if (code[i][0] != "ret")
        {
            if (targ.symtable->search(code[i][0]) == -1)
            {
                int address = least_mem_loc.get_min();
                least_mem_loc.pop();
                targ.symtable->assign_address(code[i][0], address);
            }
        }
        write_to_file(generate_targ_commands());
    }
}

/// @brief Helper function to generate TARG commands from expression tree
/// @param root The root node of the expression tree
/// @param symtable Pointer to the symbol table for variable lookups
/// @return A vector of TARG instruction strings
/// @details Performs post-order traversal of the tree to generate stack-based
///          instructions (PUSH, POP, ADD, SUB, MUL, DIV)
vector<string> commandFromRoot(ExprTreeNode *root, SymbolTable *symtable)
{
    vector<string> result;
    if (root->type == "VAL")
    {
        result.push_back("PUSH " + to_string(root->num));
        return result;
    }
    if (root->type == "VAR")
    {
        result.push_back("PUSH mem[" + to_string(symtable->search(root->id)) + "]");
        return result;
    }
    vector<string> left = commandFromRoot(root->right, symtable);
    vector<string> right = commandFromRoot(root->left, symtable);
    for (int i = 0; i < left.size(); i++)
    {
        result.push_back(left[i]);
    }
    for (int i = 0; i < right.size(); i++)
    {
        result.push_back(right[i]);
    }
    result.push_back(root->type);
    return result;
}

/// @brief Generate TARG assembly commands for the current expression
/// @return A vector of instruction strings
/// @details Creates the TARG output for variable assignment or deletion
vector<string> EPPCompiler::generate_targ_commands()
{
    vector<string> result;
    ExprTreeNode *root = targ.expr_trees.back();
    if (root->left->type == "DEL")
    {
        result.push_back("DEL = mem[" + to_string(targ.last_deleted) + "]");
        return result;
    }
    result = commandFromRoot(root->right, targ.symtable);
    if (root->left->type == "RET")
    {
        result.push_back("RET = POP");
        return result;
    }
    result.push_back("mem[" + to_string(targ.symtable->search(root->left->id)) + "] = POP");

    return result;
}

/// @brief Write TARG commands to the output file
/// @param commands A vector of instruction strings to write
/// @details Appends each command as a line to the output file
void EPPCompiler::write_to_file(vector<string> commands)
{
    ofstream file(output_file, ios::app);
    for (string i : commands)
    {
        file << i << endl;
    }
    file.close();

}

/// @brief Destructor
EPPCompiler::~EPPCompiler()
{
}

