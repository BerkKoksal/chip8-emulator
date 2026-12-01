#include "Chip8.h"
#include <fstream>
#include <stdexcept>
#include <ctime>
#include <cstdlib>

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

uint8_t Chip8::getRegisterValue(const uint8_t registerIndex) const{
    //Check if valid value
    if(registerIndex > 0xF){
        throw std::out_of_range("Invalid Index Number");
    }
    return V[registerIndex];
}

void Chip8::executeInstruction(const uint16_t opcode){
    
    //The first nibble 
    switch(opcode >> 12){
        case 0x0:{
            switch(opcode & 0xFFF){
                case 0x0E0:{
                    display.clearDisplay();
                    break;
                }
                case 0x0EE:{
                    if(SP == 0){
                        throw std::runtime_error("Tried to return from non-existing subroutine");
                    }
                    else{
                        SP -= 1;
                        PC = stack[SP];
                    }
                    break;
                }
                default:{
                    throw std::runtime_error("Unknown 0 instruction");
                }
            }
            break;
        }
        case 0x1:{
            const uint16_t address = opcode & 0xFFF;
            PC = address;
            break;
        }
            case 0x2:{
                const uint16_t address = opcode & 0xFFF;
                if (SP <= 15){
                    stack[SP] = PC;
                    SP += 1;
                    PC = address;
                }
                else{
                    throw std::runtime_error("Exceeded maximum subroutine layers (16)");
                }
                break;
            }
        case 0x3:{
            const uint8_t registerIndex = (opcode >> 8) & 0xF;
            const uint8_t value = opcode & 0xFF;
            if(V[registerIndex] == value){
                PC += 2;
            }
            break;
        }
        case 0x4:{
            const uint8_t registerIndex = (opcode >> 8) & 0xF;
            const uint8_t value = opcode & 0xFF;
            if(V[registerIndex] != value){
                PC += 2;
            }
            break;
        }
        case 0x5:{
            if ((opcode & 0xF) != 0x0){
                throw std::runtime_error("Unknown 5XY0 instruction");
            }
            const uint8_t registerIndexX = (opcode >> 8) & 0xF;
            const uint8_t registerIndexY = (opcode >> 4) & 0xF;
            if(V[registerIndexX] == V[registerIndexY]){
                PC += 2;
            }
            break;
        }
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
        case 0x8:{
            const uint8_t registerIndexX = (opcode >> 8) & 0xF;
            const uint8_t registerIndexY = (opcode >> 4) & 0xF;

            switch((opcode & 0xF)){
                case 0x0:{
                    V[registerIndexX] = V[registerIndexY];
                    break;
                }
                case 0x1:{
                    V[registerIndexX] = V[registerIndexX] | V[registerIndexY];
                    break;
                }
                case 0x2:{
                    V[registerIndexX] = V[registerIndexX] & V[registerIndexY];
                    break;
                }
                case 0x3:{
                    V[registerIndexX] = V[registerIndexX] ^ V[registerIndexY];
                    break;
                }
                case 0x4:{
                    uint16_t sum = V[registerIndexX] + V[registerIndexY];
                    const bool carry = sum >> 8;
                    
                    V[registerIndexX] = sum & 0xFF;
                    if(carry){
                        V[0xF] = 0x1;
                    }
                    else{
                        V[0xF] = 0x0;
                    }
                    break;
                }
                case 0x5:{
                    uint16_t difference = V[registerIndexX] - V[registerIndexY];
                    const bool notBorrow = V[registerIndexX] >= V[registerIndexY];

                    V[registerIndexX] = (difference & 0xFF);

                    if(notBorrow){
                        V[0xF]= 0x1;
                    }
                    else{
                        V[0xF] = 0x0;
                    }
                    break;
                }
                case 0x6:{
                    const uint8_t xValue = V[registerIndexX];
                    V[registerIndexX] = xValue >> 1;
                    
                    if((xValue & 0x1) == 1){
                        V[0xF] = 0x1;
                    }
                    else{
                        V[0xF] = 0x0;
                    }
                    break;
                }
                case 0x7:{
                    const uint8_t yValue = V[registerIndexY];
                    const uint8_t xValue = V[registerIndexX];

                    V[registerIndexX] = (yValue - xValue);
                    if(yValue >= xValue){
                        V[0xF]= 0x1;
                    }
                    else{
                        V[0xF] = 0x0;
                    }
                    break;
                }
                case 0xE:{
                    const uint8_t xValue = V[registerIndexX];
                    V[registerIndexX] = xValue << 1;
                    if( (xValue >> 7) == 1){
                        V[0xF] = 0x1;
                    }
                    else{
                        V[0xF] = 0x0;
                    }
                    break;
                }
                default:{
                    throw std::runtime_error("Unknown 8XYN instruction");
                }
            }
            break;
        }
        case 0x9:{
            if ((opcode & 0xF) != 0x0){
                throw std::runtime_error("Unknown 9XY0 instruction");
            }

            const uint8_t registerIndexX = (opcode >> 8) & 0xF;
            const uint8_t registerIndexY = (opcode >> 4) & 0xF;
            if(V[registerIndexX] != V[registerIndexY]){
                PC += 2;
            }
            break;
        }
        case 0xA:{
            const uint16_t address = opcode & 0xFFF;
            VI = address;
            break;
        }
        case 0xB:{
            uint16_t value = opcode & 0xFFF;
            uint16_t counter = value + V[0];
            PC = counter;
            break;
        }
        case 0xC:{
            const uint8_t registerIndex = (opcode >> 8) & 0xF;
            const uint8_t value = (opcode & 0xFF);
            int randomNum = std::rand() % 256;
            V[registerIndex] = randomNum & value;
            break;
            }
        case 0xD:{
            const uint8_t registerIndexX = (opcode >> 8) & 0xF;
            const uint8_t registerIndexY = (opcode >> 4) & 0xF;
            const uint8_t numOfBytes = opcode & 0xF;

            uint8_t col = V[registerIndexX] % Display::WIDTH;
            bool hasCollision = false;
            if(VI + numOfBytes > 0x1000){
                    throw std::out_of_range("Invalid memory for sprite");
            }
            for(std::size_t i = 0; i < numOfBytes; i++){
                uint8_t row = (V[registerIndexY] + i) % Display::HEIGHT;
                uint8_t data = memory[VI + i];
                hasCollision = display.setBytePixel(data, row, col) || hasCollision;
            }
            V[0xF] = hasCollision;

            break;
        }
        case 0xE: 
            break;
        case 0xF:
            break;
        default:
            throw std::runtime_error("Unknown CHIP-8 opcode");
    }
}