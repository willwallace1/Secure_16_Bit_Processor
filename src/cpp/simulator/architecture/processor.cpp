#include "processor.hpp"

Processor::Processor() {
}
DataMemory& Processor::getDataMemory() {
    return dataMemory;
}
InstructionMemory& Processor::getInstructionMemory(){
    return instructionMemory;
}
LinkRegister& Processor::getLinkRegister(){
    return linkRegister;
}
ProgramCounter& Processor::getProgramCounter(){
    return programCounter;
}
Register& Processor::getRegister(){
    return generalPurposeRegisters;
}
StackPointer& Processor::getStackPointer(){
    return stackPointer;
}
StatusFlags& Processor::getStatusFlags(){
    return statusFlags;
}
void Processor::resetProcessor() {
    generalPurposeRegisters.resetRegisters();
    programCounter.resetPC();
    statusFlags.resetFlags();
    stackPointer.resetStackPtr();
    linkRegister.resetLinkReg();
}
void Processor::clearProcessor() {
    instructionMemory.resetMemory();
    dataMemory.resetMemory();
}
bool Processor::executeInstruction(const DecodedInstruction& decoded){
    halt = false;
    switch(decoded.op) {

//==========================================================
//
//
// R-Type Instructions
//
//
//==========================================================

        case Opcode::ADD : 
        case Opcode::SUB :
        case Opcode::AND :
        case Opcode::OR :
        case Opcode::XOR : {
            ALU result = executeALU(decoded.op, getRegister().readRegister(decoded.rs1), getRegister().readRegister(decoded.rs2));

            getRegister().writeRegister(decoded.rd, result.result);
            getStatusFlags().setStatusFlags(result.flags);
            return false;
            break;
        }
        case Opcode::INC : {
            ALU result = executeALU(Opcode::INC, getRegister().readRegister(decoded.rd), 0);

            getRegister().writeRegister(decoded.rd, result.result);
            getStatusFlags().setStatusFlags(result.flags);
            return false;
            break;
        }
        case Opcode::DEC : {
            ALU result = executeALU(Opcode::DEC, getRegister().readRegister(decoded.rd), 0);

            getRegister().writeRegister(decoded.rd, result.result);
            getStatusFlags().setStatusFlags(result.flags);
            return false;
            break;
        }
        case Opcode::NOT : {
            ALU result = executeALU(Opcode::NOT, getRegister().readRegister(decoded.rs1), 0);

            getRegister().writeRegister(decoded.rd, result.result);
            getStatusFlags().setStatusFlags(result.flags);
            return false;
            break;
        }
        case Opcode::MOV : {
            getRegister().writeRegister(decoded.rd, getRegister().readRegister(decoded.rs1));
            return false;
            break;
        }
        case Opcode::LDW : {
            getRegister().writeRegister(decoded.rd, getDataMemory().readWord(getRegister().readRegister(decoded.rs1)));
            return false;
            break;
        }
        case Opcode::STW : {
            getDataMemory().writeWord(getRegister().readRegister(decoded.rs2), (getRegister().readRegister(decoded.rs1)));
            return false;
            break;
        }
        case Opcode::LDB : {
            getRegister().writeRegister(decoded.rd, getDataMemory().readByte(getRegister().readRegister(decoded.rs1)));
            return false;
            break;
        }
        case Opcode::STB : {
            getDataMemory().writeByte(getRegister().readRegister(decoded.rs2), (static_cast<uint8_t>(getRegister().readRegister(decoded.rs1))));
            return false;
            break;
        }
        case Opcode::PUSH : {
            if (getStackPointer().readStackPtr() > 1022) {
                throw std::overflow_error("Stack overflow");
            }
            else {
                getDataMemory().writeWord((getStackPointer().readStackPtr()), (getRegister().readRegister(decoded.rs1)));
                getStackPointer().incStackPtr();
            }
            return false;
            break;
        }
        case Opcode::POP : {
            if (getStackPointer().readStackPtr() < 2) {
                throw std::underflow_error("Stack underflow");
            }
            else {
                getRegister().writeRegister(decoded.rd, (getDataMemory().readWord((getStackPointer().readStackPtr() - 2))));
                getStackPointer().decStackPtr();
            }
            return false;
            break;
        }

//==========================================================
//
//
// I-Type Instructions
//
//
//==========================================================

        case Opcode::ADDI :
        case Opcode::SUBI :
        case Opcode::ANDI : 
        case Opcode::ORI : 
        case Opcode::SHL : 
        case Opcode::SHR : {
            ALU result = executeALU(decoded.op, getRegister().readRegister(decoded.rs1), decoded.immediate);

            getRegister().writeRegister(decoded.rd, result.result);
            getStatusFlags().setStatusFlags(result.flags);
            return false;
            break;
        }
        case Opcode::LDI : {
            getRegister().writeRegister(decoded.rd, decoded.immediate);
            return false;
            break;
        }

//==========================================================
//
//
// J-Type Instructions
//
//
//==========================================================

        case Opcode::JMP : {
            getProgramCounter().setPC(decoded.jump_address);
            return true;
            break;
        }
        case Opcode::BEQ : {
            if (getStatusFlags().readFlag('Z') == 1) {
                getProgramCounter().setPC(decoded.jump_address);
                return true;
            }
            return false;
        }
        case Opcode::BNE : {
            if (getStatusFlags().readFlag('Z') == 0) {
                getProgramCounter().setPC(decoded.jump_address);
                return true;
            }
            return false;
        }
        case Opcode::BLT : {
            if (getStatusFlags().readFlag('N') != getStatusFlags().readFlag('O')) {
                getProgramCounter().setPC(decoded.jump_address);
                return true;
            }
            return false;
        }
        case Opcode::BGT : {
            if ((getStatusFlags().readFlag('N') == getStatusFlags().readFlag('O')) && getStatusFlags().readFlag('Z') == 0) {
                getProgramCounter().setPC(decoded.jump_address);
                return true;
            }
            return false;
        }

//==========================================================
//
//
// N-Type Instructions
//
//
//==========================================================

        case Opcode::HALT : {
            halt = true;
            return false;
            break;
        }
        case Opcode::NOP : {
            return false;
            break;
        }
        default : {
            throw std::invalid_argument("Opcode from the instruction code does not exist in the ISA");
            return false;
        }
    }
}
void Processor::singleStep() {
    if(halt) {
        return;
    }
    else {
        uint32_t coded_instruction = getInstructionMemory().readInstruction(getProgramCounter().readPC());
        DecodedInstruction instruction = decode(coded_instruction);

        bool pc_update = executeInstruction(instruction);

        if (pc_update == false && halt == false) {
            getProgramCounter().incPC();
        }
    }
}
void Processor::run(uint32_t max_instructions) {
    int num_instructions{0};
    while (halt == false && num_instructions < max_instructions) {
        singleStep();
        num_instructions++;
    }
}