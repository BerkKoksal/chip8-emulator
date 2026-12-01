#include "Chip8.h"
#include <cassert>
#include <iostream>

int main(){
    Chip8 chip8;

    chip8.executeInstruction(0x6C12);
    assert(chip8.getRegisterValue(0xC) == 0x12);
    std::cout << "Instruction 6XNN: PASSED\n";

    
}