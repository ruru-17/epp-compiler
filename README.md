# E++ Compiler

A lightweight compiler that translates **E++** (a simple arithmetic expression language) into **TARG** assembly-like instructions. Built with efficient data structures including AVL trees and binary heaps for optimal performance.

## Overview

E++ is a minimalist expression-oriented language designed for learning compiler design principles. This project implements a complete compilation pipeline from tokenization to code generation, with emphasis on memory efficiency and proper data structure usage.

**Example:**
```
E++ Code:                    TARG Output:
a := (2 * 4) + 10           PUSH 2
b := 3 * 4                   PUSH 4
ret := a + b                 MUL
                             PUSH 10
                             ADD
                             mem[0] = POP
                             ...
```

## Features

- ✅ **Complete compilation pipeline**: Lexical analysis, parsing, and code generation
- ✅ **AVL tree-based symbol table**: O(log n) variable lookup and management
- ✅ **Binary min-heap memory allocator**: Efficient memory address allocation
- ✅ **Expression tree parsing**: Builds AST from infix expressions
- ✅ **Stack-based code generation**: Converts expressions to TARG instructions
- ✅ **Comprehensive error handling**: Validates syntax and semantic correctness
- ✅ **Doxygen-documented codebase**: Full API documentation

## Architecture

### Core Components

```
┌─────────────────────────────────────────┐
│         E++ Source Code                 │
└────────────────┬────────────────────────┘
                 │
                 ▼
┌─────────────────────────────────────────┐
│    main.cpp (Validator & Driver)        │
│  - Tokenization & syntax validation     │
│  - Variable counting for memory alloc   │
└────────────────┬────────────────────────┘
                 │
                 ▼
┌─────────────────────────────────────────┐
│  EPPCompiler (Main Compiler Class)      │
│  - Orchestrates compilation pipeline    │
│  - Manages memory allocation            │
└────────────┬──────────────┬─────────────┘
             │              │
             ▼              ▼
        ┌─────────────┐ ┌────────────────┐
        │   Parser    │ │   MinHeap      │
        │ - AST Build │ │ - Mem Mgmt     │
        └──────┬──────┘ └────────────────┘
               │
               ▼
        ┌─────────────────────────┐
        │  SymbolTable (AVL Tree) │
        │ - Variable tracking     │
        │ - Address assignment    │
        └─────────────────────────┘
                 │
                 ▼
        ┌──────────────────┐
        │ TARG Instructions│
        │ (Output File)    │
        └──────────────────┘
```

### Data Structures

| Component | Structure | Purpose | Complexity |
|-----------|-----------|---------|-----------|
| **Symbol Table** | AVL Tree | Fast variable lookup | O(log n) |
| **Memory Manager** | Binary Min-Heap | Efficient memory allocation | O(log n) |
| **Expression Parsing** | Binary Tree | Abstract syntax tree | O(n) |
| **Expression Evaluation** | Stack-based | Code generation | O(n) |

## File Structure

```
├── srcandinclude/              # Core compiler implementation
│   ├── eppcompiler.h/cpp       # Main compiler class
│   ├── parser.h/cpp            # Expression parser
│   ├── exprtreenode.h/cpp      # AST node definition
│   ├── symtable.h/cpp          # AVL tree symbol table
│   ├── symnode.h/cpp           # AVL tree node (with rotations)
│   ├── minheap.h/cpp           # Binary min-heap
│   └── heapnode.h/cpp          # Heap node structure
├── tests/
│   └── main.cpp                # Entry point
├── samples/                    # Example E++ programs
│   ├── e++_correct.txt         # Valid E++ code
│   ├── e++_wrong.txt           # Invalid E++ code
│   ├── targ_correct.txt        # Expected output
│   └── targ_wrong.txt          # Incorrect output example
├── bin/                        # Compiled executables
├── makefile                    # Build configuration
├── .gitignore                  # Git ignore rules
└── README.md                   # This file
```

## Requirements

- **C++11 or later**
- **GCC/G++ 4.8+** or **Clang 3.3+**
- **Make** build tool
- Linux/MacOS/Windows (with MinGW)

## Building

### Using Make

```bash
# Compile the project
make

# Clean build artifacts
make clean

# Rebuild from scratch
make clean && make
```

### Using G++ Directly

```bash
# Compile all source files
g++ -std=c++11 -o e++ tests/main.cpp srcandinclude/*.cpp -I srcandinclude/
```

## Usage

### Basic Compilation

```bash
./e++ input_file.txt
```

This generates `targ.txt` containing the TARG assembly code.

### Example: Compiling E++ Code

**Input file (`program.txt`):**
```
a := ( 2 * 4 )
b := ( 3 * 4 )
ret := ( a + b )
```

**Command:**
```bash
./e++ program.txt
```

**Output (`targ.txt`):**
```
PUSH 2
PUSH 4
MUL
mem[0] = POP
PUSH 3
PUSH 4
MUL
mem[1] = POP
PUSH mem[0]
PUSH mem[1]
ADD
RET = POP
```

## E++ Language Syntax

### Grammar

```
statement  := variable := expression
          | del variable
          | ret := expression

expression := term
           | expression + term
           | expression - term

term       := factor
           | term * factor
           | term / factor

factor     := number
           | variable
           | ( expression )

variable   := [a-z][a-z0-9_]*
number     := [0-9]+
```

### Operators

| Operator | Meaning | Associativity | Precedence |
|----------|---------|---------------|------------|
| `:=` | Assignment | Right | 1 |
| `+` | Addition | Left | 2 |
| `-` | Subtraction | Left | 2 |
| `*` | Multiplication | Left | 3 |
| `/` | Division | Left | 3 |

### Keywords

- `del` — Delete a variable (frees memory)
- `ret` — Return statement (must be last)

### Constraints

- Last statement **must** be a `ret` statement
- Variables are case-sensitive
- All parentheses must be balanced
- Each line is a single statement

## Compilation Process

### 1. **Syntax Validation** (main.cpp)
   - Tokenizes input into words
   - Validates `:=` operator presence
   - Checks balanced parentheses
   - Counts maximum concurrent variables

### 2. **Parsing** (Parser class)
   - Builds expression syntax tree from tokens
   - Inserts variables into symbol table
   - Handles deletion statements

### 3. **Memory Allocation** (EPPCompiler + MinHeap)
   - Assigns memory addresses to variables
   - Reuses addresses of deleted variables
   - Always allocates smallest available address

### 4. **Code Generation** (EPPCompiler)
   - Post-order traversal of expression tree
   - Emits stack-based TARG instructions
   - Handles assignment and return statements

### 5. **Output** (write_to_file)
   - Appends TARG instructions to output file
   - One instruction per line

## Example Walkthrough

**Input Program:**
```
x := ( 10 + 5 )
ret := x
```

**Step-by-step compilation:**

1. **Parse first statement**: `x := ( 10 + 5 )`
   - Create expression tree: `10 + 5`
   - Insert `x` into symbol table
   
2. **Allocate memory**: Assign address 0 to `x`

3. **Generate TARG code**:
   ```
   PUSH 10
   PUSH 5
   ADD
   mem[0] = POP
   ```

4. **Parse second statement**: `ret := x`
   - Lookup `x` → address 0
   - Generate: `PUSH mem[0]` and `RET = POP`

5. **Final output**:
   ```
   PUSH 10
   PUSH 5
   ADD
   mem[0] = POP
   PUSH mem[0]
   RET = POP
   ```

## Error Handling

The compiler detects and reports:

- **Syntax errors**: Invalid operators, unbalanced parentheses
- **Missing return statement**: Last line must be `ret :=`
- **File I/O errors**: Cannot open input file
- **Compilation errors**: Exceptions during compilation

**Error output example:**
```
Error: Invalid E++ expression at line 3
Error: Last E++ expression should be of return type
```

## API Documentation

Full Doxygen documentation is embedded in the code. Generate HTML documentation:

```bash
doxygen
```

### Key Classes

- **`EPPCompiler`** — Main compiler orchestrator
- **`Parser`** — Expression parser and symbol table manager
- **`SymbolTable`** — AVL tree for variable tracking
- **`MinHeap`** — Memory allocator
- **`ExprTreeNode`** — Abstract syntax tree node

## Performance

- **Parsing**: O(n) where n = number of tokens
- **Symbol lookup**: O(log m) where m = number of variables
- **Memory allocation**: O(log k) where k = heap size
- **Overall compilation**: O(n log m)

## Testing

Sample test files are provided in the `samples/` directory:

- `e++_correct.txt` — Valid E++ program
- `e++_wrong.txt` — Invalid E++ program with errors
- `targ_correct.txt` — Expected correct TARG output
- `targ_wrong.txt` — Example of incorrect output

Run tests:
```bash
./e++ samples/e++_correct.txt
# Compare output with samples/targ_correct.txt
```

## Future Enhancements

- [ ] Support for function definitions
- [ ] Variable type system
- [ ] Floating-point arithmetic
- [ ] String literals
- [ ] Control flow (if/else, loops)
- [ ] Optimizations (constant folding, dead code elimination)

## Contributing

Contributions are welcome! Please:

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/amazing-feature`)
3. Commit changes (`git commit -m 'Add amazing feature'`)
4. Push to branch (`git push origin feature/amazing-feature`)
5. Open a Pull Request

## License

This project is part of the COL106 (Data Structures) curriculum at IIT Delhi.

## Author

Created as part of **Assignment 5** for COL106 (Data Structures and Algorithms) course.

## Acknowledgments

- **Course**: COL106 - Data Structures and Algorithms
- **Institution**: Indian Institute of Technology Delhi
- Built with emphasis on practical data structure applications

---

## Quick Start

```bash
# Clone the repository
git clone https://github.com/yourusername/e-plus-plus-compiler.git
cd e-plus-plus-compiler

# Build
make

# Run with example
./e++ samples/e++_correct.txt

# View output
cat targ.txt
```

## Questions?

For questions about the project, refer to the `srcandinclude/` header files for detailed API documentation or open an issue on GitHub.

---

*Happy compiling! 🚀*