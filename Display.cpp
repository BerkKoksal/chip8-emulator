#include "Display.h"


void Display::clearDisplay(){
    display.reset();
}


void Display::setPixel(uint8_t row, uint8_t col, bool value){
    if (row >= HEIGHT||col >= WIDTH){
        throw std::out_of_range("Invalid row or column");
    }
    uint16_t index = row * WIDTH + col;
    display[index] = value;
}

bool Display::setBytePixel(uint8_t data, uint8_t row, uint8_t col){
    if (row >= HEIGHT||col >= WIDTH){
        throw std::out_of_range("Invalid row or column");
    }
    bool hasCollision = false;
    for(std::size_t i = 0; i < 8; i++){
        int colWithOffset = (col + i) % WIDTH;
        uint16_t index = row * WIDTH + colWithOffset;
        hasCollision = hasCollision || (display[index] && ((data >>  7 - i) & 0x1));
        bool value = ((data >>  7 - i) & 0x1) ^ display[index];
        setPixel(row, colWithOffset, value);
    }   
    return hasCollision;
}