# Secure 16-bit Processor

## Project Overview

### Project Summary
This project is a 16-bit processor that is to be designed in C++ as well as Verilog. The design will be built to take in Assembly instruction code use a C++ assembler and compiler to load instructions into the processor. The processor will also be designed to be secure, creating separate environments for an admin and standard user. 

### Motivation
I decided to take this project to investigate how digital hardware like this processor can use hardware security principles to better protect information. This project will be self guided and paced by my own personal motivation. 

### Project Objectives

## System Architecture

## Development Environment
**Integrated Development Environment:** Visual Studio Code
**Operating System:** Windows 11, 64-bit
**Software Language:** C++
**C++ Standard:** C++20
**C++ Compiler:** GCC (G++)
**Build System:** CMake
**Hardware Description Language:** Verilog (May change to SystemVerilog)
**HDL Simulator:** QuestaSim
**C++/RTL Integration:** Verilator
**Synthesis Software:** N/A
**FPGA Device:** TBD
**Version Control:** Git
**Repository History:** GitHub
**Documentation:** Markdown
**Command Line Environment:** PowerShell

## Repository Structure
My current repository outline (which is subject to change) follows this main outline:

Secure-16-Bit-Processor/
-- docs/
    -- repository-commit-log.md
    -- completed-deliverables/
    -- current-tasks/
-- src/
    -- cpp/
        -- simulator/
            -- architecture/
            -- decoder/
            -- tests/
                -- catch2/
                -- test_main.cpp
        -- assembler/
    -- hardware/
        -- processor/
        -- security/
-- programs/
    -- assembly/
    -- machine-code/
-- .gitignore
-- CMakeLists.txt
-- LICENSE
-- README.md

## Development Roadmap
For this project, I intend to initially follow this 10 milestone roadmap.
1. Repository Readiness
2. Architecture
3. C++ Simulator
4. C++ Assembler
5. Basic RTL Processor
6. Memory Protection Unit
7. Privilege and Exceptions
8. Automated Verification
9. FPGA Implementation
10. Final Release

## Current Project Status
**Current Milestone Number:** 1.
**Current Objective:** To initialize the repository and create the initial documentation structure.

## Build and Execution Instructions

## Verification and Testing

## Results

## License
Copyright (c) 2026 William Wallace. All Rights Reserved.

This project is not licensed for general reuse, modification, redistribution, or commercial use.

See the [LICENSE](LICENSE) file for further information.

## AI Disclosure
For this project, I have not used any LLM such as ChatGPT, Claude, Gemini, etc, assist with the implementation of my code and items within the repository.

AI use for the project may or will be used for the following reasons:
1. Helping in the case I lack any conceptual or technical understanding that I have not learned or been exposed to.
2. Adding another level of perspective to this project that I may overlook.
3. Helping me frame some of the writing. This means create an outline for me to follow when creating documentation.

I believe that AI can be a great tool. However, in many cases it is overused to reflect inaccurate abilities. It also ruins lots of actual problem solving skills and lessons that real engineering project teach. For that reason, I am reducing all AI use to the cases above.

All LLM use will be the newest version of OpenAI's ChatGPT.

## Author
This project is developed and led by William Wallace. I am the sole author and contributor to this project and all items within this repository.