# Instruction Set Architecture

**Date:** 12/24/26
**Status:** Initial ISA Draft
**Author:** William Wallace

## ISA Explanation

Opcodes are 8-bits wide and carry.
The first 4 bits describe the instruction type.
The last 4 bits describe the operations within that instruction type.

8-bit opcode: 0b00010001 [0001] [0001] -> 0001 means arithmetic type, 0001 means operation type within the arithmetic.

## Supported Instructions

### Immediate Operations - 0000

ADDI - 0001
SUBI - 0010
ANDI - 0011
ORI - 0100

### Arithmetic - 0001

ADD - 0001
SUB - 0010
INC - 0011
DEC - 0100

### Logical - 0010

AND - 0001
OR - 0010
NOT - 0011
XOR - 0100

### Shift - 0011

SHL - 0001
SHR - 0010

### Branching - 0100

JMP - 0000
BEQ - 0001
BNE - 0010
BLT - 0011
BGT - 0100

### Data Movement - 0101

LDI - 0000
MOV - 0010

### Memory Handling - 0110

LDW - 0001
STW - 0010
LDB - 0011
STB - 0100

### Stack - 0111

PUSH - 0000
POP - 0010

### Processor - 1000

HALT - 0000
NOP - 0010

### Function Calls

**TBD**

### Security and Exception Handling

**TBD**

## Instruction Formats

### R-type

[Opcode]    [Destination Register]  [Source Register 1] [Source Register 2] [Excess]
[8-Bits]    [4-bits]                [4-bits]            [4-bits]            [12-bits]

R-type instructions,

- ADD
- SUB
- INC
- DEC
- AND
- OR
- NOT
- XOR
- MOV
- LDW
- STW
- LDB
- STB
- PUSH
- POP

### I-type

[Opcode]    [Destination Register]  [Source Register]   [Immediate]
[8-bits]    [4-bits]                [4-bits]            [16-bits]

I-type instructions,

- ADDI
- SUBI
- ANDI
- ORI
- LDI
- SHL
- SHR

### J-type

[Opcode]    [Excess]                [Jump Address]
[8-bits]    [12-bits]               [12-bits]

J-type instructions,

- JMP
- BEQ
- BNE
- BLT
- BGT

### N-type

[Opcode]    [Excess]
[8-bits]    [24-bits]

N-type instructions,

- HALT
- NOP

## ISA Cheat Sheet

### Bit Mapping


| Field        | R-type | I-type | J-type | N-type |
| -------------- | -------- | -------- | -------- | -------- |
| Opcode       | 31:24  | 31:24  | 31:24  | 31:24  |
| Rd           | 23:20  | 23:20  | -      | -      |
| Rs1          | 19:16  | 19:16  | -      | -      |
| Rs2          | 15:12  | -      | -      | -      |
| Immediate    | -      | 15:0   | -      | -      |
| Jump address | -      | -      | 11:0   | -      |
| Excess       | 11:0   | -      | 23:12  | 23:0   |

### Instruction Operand Mapping

#### R-type

| Instruction | Opcode | Rd                 | Rs1     | Rs2     |
| ------------- | -------- | -------------------- | --------- | --------- |
| ADD         | 0x11   | Destination        | OpA     | OpB     |
| SUB         | 0x12   | Destination        | OpA     | OpB     |
| INC         | 0x13   | Source/Destination | -       | -       |
| DEC         | 0x14   | Source/Destination | -       | -       |
| AND         | 0x21   | Destination        | OpA     | OpB     |
| OR          | 0x22   | Destination        | OpA     | OpB     |
| NOT         | 0x23   | Destination        | Source  | -       |
| XOR         | 0x24   | Destination        | OpA     | OpB     |
| MOV         | 0x52   | Destination        | Source  | -       |
| LDW         | 0x61   | Destination        | Address | -       |
| STW         | 0x62   | -                  | Data    | Address |
| LDB         | 0x63   | Destination        | Address | -       |
| STB         | 0x64   | -                  | Data    | Address |
| PUSH        | 0x70   | -                  | Data    | -       |
| POP         | 0x72   | Destination        | -       | -       |

#### I-type

| Instruction | Opcode | Rd          | Rs1    | Immediate    |
| ------------- | -------- | ------------- | -------- | -------------- |
| ADDI        | 0x01   | Destination | OpA    | OpB          |
| SUBI        | 0x02   | Destination | OpA    | OpB          |
| ANDI        | 0x03   | Destination | OpA    | OpB          |
| ORI         | 0x04   | Destination | OpA    | OpB          |
| LDI         | 0x50   | Destination | -      | Data         |
| SHL         | 0x31   | Destination | Source | Shift amount |
| SHR         | 0x32   | Destination | Source | Shift amount |

#### J-type

| Instruction | Opcode | Jump Address |
| ------------- | -------- | -------------- |
| JMP         | 0x40   | Address      |
| BEQ         | 0x41   | Address      |
| BNE         | 0x42   | Address      |
| BLT         | 0x43   | Address      |
| BGT         | 0x44   |  Address     |

#### N-type

| Instruction | Opcode | Operands |
| ------------- | -------- | ---------- |
| HALT        | 0x80   | -        |
| NOP         | 0x82   | -        |
