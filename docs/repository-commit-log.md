# Repository Commit Log

**Creation Date:** 12/13/26
**Author:** William Wallace
**Date of Last Commit:** 12/24/26

## Purpose
The purpose of this document is to record the git commits to track progress as well as track what happened when. All commits and pushes are tracked and must include the commit date, commit number, and a description of what the commit contributes.

## Git Commit Log

### Commit 1
**12/13/26**
Initial commit of the initialized repository and its structure. Also included the initial documentation. 

### Commit 2
**12/15/26**
Partial completion of design choices for processor design as well as instruction execution and memory architecture.
Milestone 2 was concluded short and later decisions are going to be deferred until I actually face them.

### Commit 3
**12/16/26**
First implementation of the C++ simulator. Created classes for the general purpose registers as well as the program counter.

### Commit 4
**12/16/26**
Continued implementation of the C++ simulator. New classes include status flags, stack pointer and link register.

### Commit 5
**12/16/26**
Continued implementation of the C++ simulator. I implemented two new classes, instruction memory and data memory.

### Commit 6
**12/17/26**
Continued implementation of the C++ simulator. Implemented the processor class to take all of the existing architectural pieces together.

### Commit 7
**12/18/26**
Test files for the register and the program counter.

### Commit 8
**12/24/26**
A bit unorganized, completed the test files for the stack pointer, link register, and instruction memory. Moved all existing C++ files for the simulator into an architecture folder to add to the organization of the directory.

### Commit 9
**12/24/26**
Finalized all tests for the architecture part of the simulator. All tests pass and my files are validated.

### Commit 10
**12/25/26**
Merry Christmas. Created the first draft for my ISA documentation for my processor. I also created the skeleton for the instruction decoder for the C++ simulator.

### Commit 11
**12/25/26**
Finalized the instruction decoder and its test file for the C++ simulator.

### Commit 12
**12/25/26**
First 6 operations of the ALU are implemented within the executeALU function. Tests verify the computation and functionality of these operations.

### Commit 13
**12/26/26**
All operations of the ALU have been implemented into the executeALU function. Tests have validated the computation of these operations.

### Commit 14
**12/26/26**
All R-type instructions are implemented into executeInstruction. The instruction validation is yet to run.

### Commit 15
**12/26/26**
All r-type instructions are implemented, tested, and validated in execution. Also fixed a minor size bug in the stack pointer.

### Commit 16
**12/29/26**
All instructions but N-type are implemented, tested, and validated in execution.

### Commit 17
**12/29/26**
First initial fetch-execute cycle tests have passed.