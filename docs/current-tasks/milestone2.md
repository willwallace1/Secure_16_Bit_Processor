# Milestone 2

**Date:** 12/15/26
**Status:** In-progress
**Author:** William Wallace

## System Architecture

For this project I will be using the following major components,

- Custom ISA, defines the processor's behavior. Will not be using RISC-5 or MIPS ISA's.
- C++ assembler, takes assembly instructions, and outputs machine readable code.
- C++ instruction set simulator, simulates the hardware behavior.
- RTL processor, Implements the ISA in sysnthesizible hardware.
- Memory protection unit (MPU), Authorizes the permissions within register usage.
- Privilege mechanism, distinction between trusted and untrusted execution.
- Exception mechanism, handles the faults and supervisor entry.
- Verification framework, compares between the implementations and security properties.
- FPGA implementation, functionality on physical hardware, may be pushed back to a later date.

## Design Priority

For this design, my main emphasis is security. I want to ensure that my design is secure and survive extensive attacks and injection tests. A successful design pass these many attacks while also being able to perform strong enough to be worthwhile.

Priority of tasks,

1. Security
2. Functional Correctness
3. Verifiability
4. Performance
5. Resource Efficiency
6. Architectural Simplicity

## Baseline Metric Goals

### Security Enforcement


| Metric                                    | Target |
| ----------------------------------------- | -------- |
| Unauthorized memory read success rate     | 0%     |
| Unauthorized memory write success rate    | 0%     |
| Unauthorized instruction execution rate   | 0%     |
| Unauthorized privilege escalation rate    | 0%     |
| Authorized operation success rate         | 100%   |
| Exception handling correctness            | 100%   |
| Protected state integrity                 | 100%   |
| Permission matrix coverage                | 100%   |
| Security boundary coverage                | 100%   |

### Speed and Performance

| Metric                                    | Target |
| ----------------------------------------- | -------- |
| Operating clock frequency     | 0%     |
| Average CPI    | 0%     |
| Instruction throughput   | 0%     |
| Setup and hold violations at target clock    | 0%     |
| Unexpected execution stalls           | 100%   |

## Threat Model

### Protected Assets
- Memory contents
- Supervisor instructions
- Current privilege state
- Memory protection config
- Protected processor registers

### Threat Actor
The main threat actor is a malicious program acting in user mode.

### Capabilities of the Attacker
- Unauthorized memory reads and writes
- Execution of protected instructions
- Execution of invalid instructions
- Arbitrary control transfers
- Address overflow and bounds violations
- Changing the privileges

## Initial Processor Design
- 16-bit processor width
- 16-bit register width
- 32-bit, fixed instruction width
- 12-bit address width
- Byte addressable memory and memory transfers
- Numerical representation will include both unsigned and signed 2's complement
- Memory capacity will be 4,096 bytes
- Single-cycle (For now)
- Instructions require four-byte alignment
- Two-byte word alignment
- Big-endian processor

## Initial Register Design
- 16 16-bit General purpose registers
    - Follow the naming R0, R1, R2, etc.
- Dedicated zero register, R0
- 12-bit wide program counter
- Four status flags
    - Negative
    - Zero
    - Carry
    - Overflow
- Design will use 12-bit dedicated stack pointer and link register
- Two register file read and write port
- Dedicated privilege state
- Dedicated protected registers

### Dedicated Security Registers
- MODE
    - 1 bit
    - User or supervisor mode
- EPC
    - 12 bits
    - Preserves exception PC
- CAUSE
    - Cause for exception
- PMODE
    - 1 bit
    - Previous privilege mode
- PSTATUS
    - 4 bits
    - Displays the previous status flags
- EVALID
    - 1bit
    - Indicates valid exception context

## Memory Architecture
The memory organization I am deciding to use for this project is the Harvard architecture.
Its main functions and use align better for the processor constraints.
For the memory capacity I will use an instruction heavy Harvard that allocates for 3 KiB for instruction memory and 1 KiB for data memory.