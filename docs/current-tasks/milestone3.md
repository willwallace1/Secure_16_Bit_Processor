# Milestone 3

**Date:** 12/15/26
**Status:** In-progress
**Author:** William Wallace

## C++ Processor Simulator

### Architecture

#### 16-bit Register Design
The first class I designed is my register class. It implements all 16 general purpose registers.
It contains the following functions,
- Constructor
- Read register
- Write register (Cannot overwrite the zero register)
- Reset register
- Inspect register displays the contents of all registers

#### Program Counter Design
The second class I designed is my program counter. It implements a 4-byte aligned program counter.
It contains the following functions,
- Constructor
- Read program counter
- Set program counter
- Increment program counter
- Reset program counter

#### Status Flag Design
The next class I designed is my status flags. It contains four flags in the form:
- Bit 3, Negative
- Bit 2, Zero
- Bit 1, Carry
- Bit 0, Overflow

This class could have been made using many different implementations.
I decided to use both four integers for the values of the four flags as well as an 8 bit unsigned value to hold each flag in the lower 4 bits.
I refreshed the 8 bit value using a helper function refreshFlags().

My public functions contained,
- Constructor
- Read flags
- Set a single flag
- Inspect and view all the flags in a single unsigned 8 bit value
- Set all status flags at once
- Reset all flags

#### Stack Pointer
The next class I made is the stack pointer. This pointer stores the address of the top level of the memory stack.
I used the following functions for my implementation,
- Constructor
- Read stack pointer
- Set the stack pointer
- Increment the stack pointer (Increments by 2)
- Decrement the stack pointer (Decrements by 2)
- Reset the stack pointer

#### Link Register
The next class I implemented is the link register. This is the register that holds the return address to jump back to.
I implemented it using the following functions,
- Constructor
- Read the link register
- Set the link register
- Reset the link register

#### Instruction Memory
The class I implemented next is the instruction memory. 
This memory has 3KiB of memory and stores 32-bit instruction words. 
It uses big endian so my order was important.
Similarly to the general purpose registers, I defined an array that stored bytes and made 3072 of these byte blocks.
The functions I made are,
- Constructor
- Read byte
- Read instructions (4-byte aligned with big endian)
- Load byte
- Load instruction (Again 4-byte aligned with big endian)
- Inspect memory
- Reset memory

#### Data Memory
The next class I implemented is data memory. This memory is the memory that is stored and retrieved during execution.
This class' implementation was very similar to the instruction memory just that the data words are 2-byte aligned instead of 4.
The functions I implemented are,
- Constructor
- Read byte
- Read word (2-byte aligned with big endian)
- Write byte
- Write word (2-byte aligned with big endian)
- Inspect memory
- Reset memory

#### Processor
The final architectural class is the processor class. This combines all preceding classes into the processor design that can be used going forward.

#### Testing
All files and classes for the architectural stage of the simulator have been finalized, validating the implementation.

### Instruction Decoder

#### ISA
I documented my defined instruction set architecture [here](../instruction-set-architecture.md)

#### Instruction Decoder
My instruction decoder file contains an enum class, struct, and single function to decode machine code instructions.
The enum class defines the opcodes from hex to readable human text.
The struct is the decode data that needs to be received and understood from the instruction machine code, the function's return will populate each of the struct's data.
The function's main logic for the decoding is using R, I, J, and N type instruction flags to assign the correct instruction format with its opcode. From there it uses the instruction type to carry out the rest of the bit masking logic.

### ALU
The next stage of the C++ simulator is to create the ALU. The ALU will handle the computation of the following,
- ADD
- ADDI
- SUB
- SUBI
- INC
- DEC
- AND
- ANDI
- OR
- ORI
- XOR
- NOT
- SHL
- SHR

### Execution
The execution stage goes back into the Processor class. I created a new function call "executeInstruction" which takes the decoded instructions from the instruction decoder and executes the operation across all of the architectural stage.

### Instruction Fetch and Execution Cycle
I added two simple functions to create the execution cycle. I also updated the existing execute function to account for PC updates. The function now returns a bool to track when the PC is manually changes (Like in J-type instructions). This allows me to easily increment the program counter at the end of the fetch and execution cycle.
I created the singleStep function which only executes one cycle of an instruction's fetch, execution cycle.
I also created the run function which uses the singleStep function with a while loop to execute until HALTED.