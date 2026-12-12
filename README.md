# Arbitrary Precision Calculator (APC)

A command-line **Arbitrary Precision Calculator developed using C programming** that performs arithmetic operations on large integers beyond the limitations of standard built-in integer data types.

This project uses Doubly Linked Lists to represent and process large numbers digit by digit, demonstrating the practical application of Data Structures and Algorithms in C.

## Features

- **Addition:** Performs addition of large integers using linked list traversal and carry propagation.
- **Subtraction:** Performs subtraction of large integers with borrow handling.
- **Multiplication:** Multiplies large integers using linked list-based arithmetic operations.
- **Division:** Performs division of large integers.
- **Modulo:** Calculates the remainder after division.
- **Power:** Performs exponentiation on integer operands.
- **Operand Validation:** Validates command-line operands before performing arithmetic operations.
- **Sign Handling:** Handles positive and negative operands and determines the appropriate sign of the result.
- **Linked List Representation:** Stores individual digits in Doubly Linked Lists to support arbitrary-length calculations.
- **Memory Management:** Dynamically creates and manages linked list nodes during arithmetic operations.

## Technologies Used

- C Programming
- GCC Compiler
- Visual Studio Code
- Data Structures and Algorithms
- Doubly Linked Lists
- Dynamic Memory Allocation
- Command-Line Argument Handling

## Project Structure

```text
Arbitrary-Precision-Calculator/
│
├── main.c
├── apc.c
├── apc.h
├── add.c
├── sub.c
├── mul.c
├── div.c
└── README.md
```

## Getting Started

### Prerequisites

- GCC compiler
- Visual Studio Code or any C development environment
- Basic understanding of C programming and linked lists

### Clone the Repository

```bash
git clone https://github.com/meenakshisujith16-bit/Arbitrary_Precision_Calculator.git
```

Navigate to the project directory:

```bash
cd Arbitrary_Precision_Calculator
```

### Compile the Project

```bash
gcc main.c apc.c add.c sub.c mul.c div.c -o apc
```

### Run the Application

The application accepts operands and an arithmetic operator through command-line arguments.

**Examples:**

```bash
./apc 12345678901234567890 + 98765432109876543210
```

```bash
./apc 987654321 * 123456789
```

```bash
./apc 100000000 / 25
```

*Note: These examples assume the command-line argument order and operators supported by your implementation.*

## Screenshots

Screenshots demonstrating different arithmetic operations and their results will be added here.

## Concepts Demonstrated

- Doubly Linked Lists
- Dynamic memory allocation using `malloc()`
- Pointers and structures
- Modular programming
- Command-line argument parsing
- Number representation using linked lists
- Carry and borrow operations
- Arithmetic algorithms
- Memory allocation and deallocation
- Input validation and sign handling

## Learning Outcomes

Working on this project helped me strengthen my understanding of Data Structures and Algorithms, especially Doubly Linked Lists and dynamic memory management.

It also provided practical experience in implementing arithmetic operations on large integers without relying on standard integer data type limits and organizing a complex C project into modular source files.

## Future Enhancements

- Improve arithmetic operation efficiency.
- Extend support for additional mathematical operations.
- Optimize memory management.
- Improve error handling and input validation.
- Add more comprehensive test cases for large operands and edge cases.

## Author

**Meenakshi Sujith**

- GitHub: [meenakshisujith16-bit](https://github.com/meenakshisujith16-bit)

---

⭐ If you find this project interesting, feel free to explore the repository!
