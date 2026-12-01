#pragma once
#include <bitset>
#include <cstdint>
#include <cstddef>

class Display{
    public:
        static constexpr std::size_t WIDTH = 64;
        static constexpr std::size_t HEIGHT = 32;
        void setPixel(uint8_t row, uint8_t col, bool value);
        bool setBytePixel(uint8_t data, uint8_t row, uint8_t col);
        void clearDisplay();

    private: 
        std::bitset<WIDTH * HEIGHT> display{};
};