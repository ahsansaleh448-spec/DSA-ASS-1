# DSA Assignment 1 — Expression Conversion and Evaluation

## CS F24 Afternoon

### Overview

This program:
1. Takes an **infix arithmetic expression** as input
2. Converts it to **postfix (Reverse Polish Notation)**
3. Prompts the user for values of any variables
4. **Evaluates** the postfix expression and prints the result

---

## Features

- Supports binary operators: `+`, `-`, `*`, `/`
- Supports grouping symbols: `()`, `[]`, `{}`
- Supports integer constants and C++ identifier-style variable names
- Correct operator precedence: `* /` > `+ -`
- Error handling with proper exit codes

---

## Compilation

### Using Make (recommended)

```bash
make
```

### Manual Compilation

```bash
g++ -std=c++17 -Wall -o expression_evaluator src/main.cpp
```

---

## Usage

```bash
./expression_evaluator
```

Then type your infix expression and press Enter.

### Example

**Input:**
```
a + b * (c + 2)
```

**stderr (prompts):**
```
Enter value for a: 3
Enter value for b: 5
Enter value for c: 2
```

**stdout (result):**
```
a b c 2 + * +
23
```

---

## Exit Codes

| Code | Meaning |
|------|---------|
| `0`  | Successful execution |
| `1`  | Syntax error in expression |
| `2`  | Runtime error during evaluation |
| `3`  | Logical error (e.g., division by zero) |

---

## Error Examples

```bash
# Mismatched brackets
echo "a + (b * c]" | ./expression_evaluator
# → Syntax error: Mismatched brackets '(' and ']'

# Division by zero
echo "a / b" | ./expression_evaluator  # then enter b = 0
# → Logical error: Division by zero
```

---

## Project Structure

```
dsa_assignment1/
├── src/
│   └── main.cpp       # Main program source
├── Makefile           # Build configuration
└── README.md          # This file
```

---

## Notes

- All prompts and error messages are written to **stderr**
- Only the postfix expression and final result are written to **stdout**
- Variable names follow C++ identifier rules (start with letter or `_`, followed by letters/digits/`_`)
