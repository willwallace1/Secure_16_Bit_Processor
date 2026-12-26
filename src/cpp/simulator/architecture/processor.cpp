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
void Processor::executeInstruction(const DecodedInstruction& decoded){
    switch(decoded.op) {
        case Opcode::ADD : 
        case Opcode::SUB :
        case Opcode::AND :
        case Opcode::OR :
        case Opcode::XOR : {
            ALU result = executeALU(decoded.op, getRegister().readRegister(decoded.rs1), getRegister().readRegister(decoded.rs2));

            getRegister().writeRegister(decoded.rd, result.result);
            getStatusFlags().setStatusFlags(result.flags);
            break;
        }
        case Opcode::INC : {
            ALU result = executeALU(Opcode::INC, getRegister().readRegister(decoded.rd), 0);

            getRegister().writeRegister(decoded.rd, result.result);
            getStatusFlags().setStatusFlags(result.flags);
            break;
        }
        case Opcode::DEC : {
            ALU result = executeALU(Opcode::DEC, getRegister().readRegister(decoded.rd), 0);

            getRegister().writeRegister(decoded.rd, result.result);
            getStatusFlags().setStatusFlags(result.flags);
            break;
        }
        case Opcode::NOT : {
            ALU result = executeALU(Opcode::NOT, getRegister().readRegister(decoded.rs1), 0);

            getRegister().writeRegister(decoded.rd, result.result);
            getStatusFlags().setStatusFlags(result.flags);
            break;
        }
        case Opcode::MOV : {
            getRegister().writeRegister(decoded.rd, getRegister().readRegister(decoded.rs1));
            break;
        }
        case Opcode::LDW : {
            getRegister().writeRegister(decoded.rd, getDataMemory().readWord(getRegister().readRegister(decoded.rs1)));
            break;
        }
        case Opcode::STW : {
            getDataMemory().writeWord(getRegister().readRegister(decoded.rs2), (getRegister().readRegister(decoded.rs1)))  ;
            break;
        }
        case Opcode::LDB : {
            getRegister().writeRegister(decoded.rd, getDataMemory().readByte(static_cast<uint8_t>(getRegister().readRegister(decoded.rs1))));
            break;
        }
        case Opcode::STB : {
            getDataMemory().writeByte(getRegister().readRegister(decoded.rs2), (static_cast<uint8_t>(getRegister().readRegister(decoded.rs1))));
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
            break;
        }
        default : {
            throw std::invalid_argument("Opcode from the instruction code does not exist in the ISA");
        }
    }
}