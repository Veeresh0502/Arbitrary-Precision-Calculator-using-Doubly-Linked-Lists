# Arbitrary Precision Calculator using Doubly Linked Lists

![Language](https://img.shields.io/badge/Language-C-blue)
![Data Structure](https://img.shields.io/badge/Data%20Structure-Doubly%20Linked%20List-purple)
![Topic](https://img.shields.io/badge/Topic-Big%20Number%20Arithmetic-orange)
![License](https://img.shields.io/badge/License-Open%20Source%20%28Educational%29-green)

> No integer overflow. No library shortcuts. Just pure C arithmetic on numbers of any size.

---

## 📌 Overview

Standard C integers max out at 64 bits (~18 digits). This calculator breaks that limit entirely — each digit is stored as a **node in a doubly linked list**, allowing arithmetic on numbers with hundreds or thousands of digits.

| Operation | Support |
|---|---|
| Addition | ✅ Any size, signed |
| Subtraction | ✅ Any size, signed |
| Multiplication | ✅ Any size, signed |
| Division | ✅ Any size, 1 decimal precision |

---

## 🔗 How It Works

Each large number is represented as a doubly linked list where every node holds a single digit. Arithmetic is performed **digit-by-digit**, exactly like long-hand calculation on paper — with carry, borrow, and sign handling built in.

```
Number: 9 8 7 6 5 4 3 2 1

[9] <-> [8] <-> [7] <-> [6] <-> [5] <-> [4] <-> [3] <-> [2] <-> [1]
 ↑                                                                  ↑
HEAD                                                               TAIL
```

Traversal from the **tail** enables natural digit-by-digit addition and subtraction (ones place first), while the doubly linked structure allows efficient backward and forward passes for multiplication.

---

## 📂 Project Structure

```
.
├── main.c          ← entry point, CLI, user input loop
├── operation.c     ← add, subtract, multiply, divide logic
├── header.h        ← struct definitions, function declarations
├── Makefile        ← build system
└── a.out           ← compiled binary
```

---

## ▶️ Getting Started

### Build

```bash
make
```

### Run

```bash
./a.out
```

---

## 🖥️ Example Session

```
Enter first number  : 99999999999999999999
Enter operation     : *
Enter second number : 88888888888888888888

Result: 8888888888888888888711111111111111111112
```

```
Enter first number  : 1000000000000000000
Enter operation     : /
Enter second number : 3

Result: 333333333333333333.3
```

```
Enter first number  : -987654321098765432
Enter operation     : +
Enter second number :  123456789012345678

Result: -864197532086419754
```

---

## 🛠️ Technologies Used

- C Programming Language
- Doubly Linked Lists (custom implementation)
- Dynamic memory allocation (`malloc`, `free`)
- Pointers & pointer arithmetic
- Functions & modular design
- Makefile-based build system
- Command Line Interface (CLI)

---

## 🧠 Key Learnings

- Implemented digit-by-digit arithmetic (add, subtract, multiply, divide) using doubly linked lists
- Handled negative numbers with correct sign logic across all four operations
- Implemented 1 decimal place precision for division using remainder tracking
- Managed dynamic memory carefully to avoid leaks across all code paths
- Reinforced understanding of linked list traversal in both directions

---

## ⚠️ Challenges Faced

- Carrying and borrowing across nodes during addition and subtraction
- Handling mixed-sign operands (e.g., negative + positive, positive - negative)
- Implementing long division digit-by-digit with a remainder
- Freeing all dynamically allocated nodes without memory leaks
- Robust input validation for edge cases (zero, leading zeros, negative inputs)

---

## 🚀 Roadmap

- [ ] Support floating point inputs (not just output)
- [ ] Extend division to configurable decimal precision
- [ ] Add modulo (`%`) and exponentiation (`^`) operations
- [ ] Expression parsing for multi-operation inputs (e.g., `3 + 4 * 2`)
- [ ] File-based batch calculation mode

---

## 👨‍💻 Author

**Veeresh T** (`Veeresh0502`)

Developed as part of learning Data Structures and Systems Programming in C.

---

## ⭐ License

Open source for educational use. Fork it, learn from it, build on it!
