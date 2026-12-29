#ifndef PROCESSOR_HPP
#define PROCESSOR_HPP

#include "../decoder/instruction_decoder.hpp"
#include "../alu/alu.hpp"
#include "data_memory.hpp"
#include "instruction_memory.hpp"
#include "link_register.hpp"
#include "program_counter.hpp"
#include "register.hpp"
#include "stack_pointer.hpp"
#include "status_flags.hpp"

class Processor{
    private:
    DataMemory dataMemory;
    InstructionMemory instructionMemory;
    LinkRegister linkRegister;
    ProgramCounter programCounter;
    Register generalPurposeRegisters;
    StackPointer stackPointer;
    StatusFlags statusFlags;
    bool halt{false};

    public:
    Processor();
    DataMemory& getDataMemory();
    InstructionMemory& getInstructionMemory();
    LinkRegister& getLinkRegister();
    ProgramCounter& getProgramCounter();
    Register& getRegister();
    StackPointer& getStackPointer();
    StatusFlags& getStatusFlags();
    void resetProcessor();
    void clearProcessor();
    bool executeInstruction(const DecodedInstruction& decoded);
    void singleStep();
    void run(uint32_t maxInstructions);
};

#endif // PROCESSOR_HPP