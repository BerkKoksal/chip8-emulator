#include "Chip8.h"
#include <fstream>
#include <stdexcept>

bool Chip8::loadIntoMem(const std::string &fileName){
    //open file
    std::ifstream fileToLoad;
    fileToLoad.open(fileName, std::ios::in | std::ios::binary);
    //check if file was opened
    if (!fileToLoad.is_open()) {
        return false;
    }
    //check size of file
    fileToLoad.seekg(0, std::ios::end);
    std::streampos fileSize = fileToLoad.tellg();
    fileToLoad.seekg(0, std::ios::beg);

    if (fileSize == std::streampos{-1}){
        return false; // Check if tellg failed
    }
    if(fileSize > std::streampos{3584}){ //3584 because programs in CHIP-8 start at 0x200
        return false;
    }
    //get mem adress
    uint8_t* ptr = &memory[0x200];

    char* buf = reinterpret_cast<char*>(ptr);

    //write into mem
    fileToLoad.read(buf,static_cast<std::streamsize>(fileSize));

    if (!fileToLoad){
        return false;
    }

    return true;
}

uint16_t Chip8::fetchNextInstruction(){
    
    if(PC + 1 > 0xFFF){
        throw std::out_of_range("Invalid memory address");
    }
    uint16_t instruction = (memory[PC] << 8) | memory[PC + 1];
    
    //Send PC to next instruction
    PC +=2;

    return instruction;
}

void Chip8::executeInstruction(const uint16_t opcode){
    
    //The first nibble 
    switch(opcode >> 12){
        case 0x0:
            break;
        case 0x1:{
            const uint16_t address = opcode & 0xFFF;
            PC = address;
            break;
        }
        case 0x2:
            break;
        case 0x3:{
            const uint8_t registerIndex = (opcode >> 8) & 0xF;
            const uint8_t value = opcode & 0xFF;
            if(V[registerIndex] == value){
                PC += 2;
            }
            break;
        }
        case 0x4:
            break;
        case 0x5:
            break;
        case 0x6:{
            const uint8_t registerIndex = (opcode >> 8) & 0xF;
            const uint8_t value = opcode & 0xFF;
            V[registerIndex] = value;
            break;
        }
        case 0x7:{
            const uint8_t registerIndex = (opcode >> 8) & 0xF;
            const uint8_t value = opcode & 0xFF;
            V[registerIndex] += value;
            break;
        }
        case 0x8:
            break;
        case 0x9:
            break;
        case 0xA:{
            const uint16_t address = opcode & 0xFFF;
            VI = address;
            break;
        }
        case 0xB:
            break;
        case 0xC:
            break;
        case 0xD:
            break;
        case 0xE: 
            break;
        case 0xF:
            break;
        default:
            throw std::runtime_error("Unknown CHIP-8 opcode");
    }
}