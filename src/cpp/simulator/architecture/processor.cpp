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