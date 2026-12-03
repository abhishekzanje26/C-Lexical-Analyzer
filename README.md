# C Lexical Analyzer

A Lexical Analyzer developed using C programming to identify tokens from a source code file.

## Features
- Keyword and Identifier Detection
- Integer and Float Constant Detection
- Binary, Octal and Hexadecimal Classification
- String and Character Literal Detection
- Operator Detection
- Special Character Detection
- Single-line and Multi-line Comment Handling
- Basic Bracket Matching

## Technologies Used
- C Programming
- GCC Compiler
- Linux Terminal

## Compilation
```bash
gcc -std=c99 -Wall -Wextra main.c read_fun.c identifier.c errorchecking.c -o lexer
```

## Execution
```bash
./lexer input.c
```

## Author
Abhishek Ashok Zanje