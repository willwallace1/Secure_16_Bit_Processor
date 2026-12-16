# Milestone 3

**Date:** 12/15/26
**Status:** In-progress
**Author:** William Wallace

## C++ Processor Simulator

### 16-bit Register Design
The first class I designed is my register class. It implements all 16 general purpose registers.
It contains the following functions,
- Constructor
- Read register
- Write register (Cannot overwrite the zero register)
- Reset register
- Inspect register displays the contents of all registers

### Program Counter Design
The second class I designed is my program counter. It implements a 4-byte aligned program counter.
It contains the following functions,
- Constructor
- Read program counter
- Set program counter
- Increment program counter
- Reset program counter