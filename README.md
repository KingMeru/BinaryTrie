# COMP 3203: ASSIGNMENT 03 (Binary Trie IP Address Manager)
## AUTHOR: OLU OGUNMERU
## STUDENT NUMBER: 101229829

## Description

This program stores IPv4 addresses in a binary trie (one node per bit, 32 levels deep) and processes a text file of commands against it. It supports adding an address, removing an address, searching for an address, and finding the length of the longest prefix match for an address.

## Files Included

|      |             |
|------|-------------|
| `main.cc` | Entry point. Reads the instruction file line by line and runs each command on the trie. |
| `BinaryTrie.h` | Class declaration for `BinaryTrie` and its inner `Node` class. |
| `BinaryTrie.cc` | Implementation of the trie: add, delete, search, longest prefix, and IP parsing/validation helpers. |
| `Makefile` | Build instructions for compiling the program with `g++`. |
| `btrie.sh` | Shell script that runs the compiled program, passing along the instruction file. |
| `README.md` | This file. |
|             |             |


## Compile Instructions

Requires `g++` with C++17 support and `make`.

From the project directory, run:

```
make
```

This produces the executable `btrie`. To remove the executable and object files:

```
make clean
```

## Run Instructions

Run the program directly, giving it the instruction file as the only argument:
> **IMPORTANT:** Ensure that the instruction file is in the same directory as all the files needed for the program.

```
./btrie <instructionfile>
```

Or use the provided script (make sure it is executable with `chmod +x btrie.sh` first):

```
./btrie.sh <instructionfile>
```

### Instruction File Format

Each line has a single-letter command, a space, then an IPv4 address:

| Command | Meaning | Output |
|---------|---------|--------|
| `a <ip>` | Add the IP address to the trie | none |
| `r <ip>` | Remove the IP address from the trie | none |
| `s <ip>` | Search for the IP address | `FOUND` or `NOT FOUND` |
| `p <ip>` | Longest prefix match for the IP address | prefix length (integer) |

Processing stops when a line containing `END` is reached. Empty lines are skipped. Invalid addresses print `Invalid IP address: <ip>`.

### Example

Instruction file `input.txt`:

```
a 192.168.1.1
a 192.168.1.2
s 192.168.1.1
p 192.168.1.2
r 192.168.1.1
s 192.168.1.1
END
```

Run:

```
./btrie input.txt

OR

sh btrie.sh input.txt
```