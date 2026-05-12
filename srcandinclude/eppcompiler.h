/**
 * @file eppcompiler.h
 * @brief Main compiler for E++ language
 * @details Orchestrates the compilation pipeline: parsing E++ expressions,
 *          managing memory allocation, generating TARG assembly instructions,
 *          and writing output to file.
 */
#pragma once
#include "parser.h"
#include "minheap.h"
#include <vector>
#include <fstream>
using namespace std;

/**
 * @class EPPCompiler
 * @brief E++ to TARG compiler
 * @details Main compiler class that coordinates the entire compilation process:
 *          parses E++ code, allocates memory to variables, generates low-level
 *          TARG instructions, and outputs the result to a file.
 */
class EPPCompiler{
  private:
  /// Parser instance for processing E++ expressions
  Parser targ;
  
  /// Maximum memory size available for variable allocation
  int memory_size;
  
  /// Output file path for TARG assembly code
  string output_file;
  
  /// Vector tracking allocated memory locations
  vector<int> mem_loc;
  
  /// Min-heap maintaining available free memory addresses
  MinHeap least_mem_loc;

  public:

  /// @brief Default constructor
  EPPCompiler();
  
  /// @brief Constructor with output file and memory limit
  /// @param out_file The output file path for TARG code
  /// @param mem_limit The maximum number of memory addresses available
  EPPCompiler(string out_file,int mem_limit);

  /// @brief Compile E++ code
  /// @param code A vector of tokenized E++ expressions
  /// @details Processes each line of code: parses expressions, allocates memory,
  ///          generates TARG commands, and writes to output file.
  void compile(vector<vector<string>> code);
  
  /// @brief Generate TARG assembly commands for the current expression
  /// @return A vector of TARG instruction strings
  /// @details Creates low-level assembly instructions from the most recently
  ///          parsed expression tree.
  vector<string> generate_targ_commands();
  
  /// @brief Write TARG commands to output file
  /// @param commands A vector of instruction strings to write
  /// @details Appends the commands to the output file, one per line.
  void write_to_file(vector<string> commands);
  
  /// @brief Destructor
  ~EPPCompiler();
};