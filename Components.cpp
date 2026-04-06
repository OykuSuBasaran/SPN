#include "Components.h"
#include <iostream>
#include <iomanip>

uint16_t Components::substitution(uint16_t u, const std::vector<uint8_t>& givenS) {
    uint16_t result = 0;

    for (int i = 0; i < 4; i++) {
        //isolate 4 bit segment
        //for i=0, 0-3bits. for i=1 için 4-7bits...
        uint8_t part = (u >> (i * 4)) & 0xF;

        //this 4bit goes through s-box table
        uint8_t substitutedNibble = givenS[part];

        //replace its actual place
        result |= (static_cast<uint16_t>(substitutedNibble) << (i * 4));
    }
    return result;
}

uint16_t Components::permutation(uint16_t v, const std::vector<uint8_t>& givenP) {
    uint16_t result = 0;

    for (int i = 0; i < 16; i++) {
        //input's ith bit
        uint16_t bit = (v >> i) & 1;

        //if bit is 1, replace to new position (givenP[i])
        //assumed indexes on the table goes from 0 to 15
        if (bit) {
            result |= (1 << givenP[i]);
        }
    }
    return result;
}

void Components::calculateDDT(const std::vector<uint8_t>& sbox) {
    //for 4 bit s-box, 16x16 table
    int ddt[16][16] = { 0 };

    //scanning all possible x_1 and x_2's
    for (int x1 = 0; x1 < 16; x1++) {
        for (int x2 = 0; x2 < 16; x2++) {
            //input difference(xor)
            int deltaX = x1 ^ x2;

            //s-box outputs (xor)
            int deltaY = sbox[x1] ^ sbox[x2];

            //increase the cell on table
            ddt[deltaX][deltaY]++;
        }
    }

    //write to console
    std::cout << "\n--- Difference Distribution Table (DDT) ---" << std::endl;
    std::cout << " dX\\dY |";
    for (int i = 0; i < 16; i++) std::cout << std::setw(3) << std::hex << i;
    std::cout << "\n-------|" << std::string(16 * 3, '-') << std::endl;

    for (int i = 0; i < 16; i++) {
        std::cout << "   " << std::hex << i << "   |";
        for (int j = 0; j < 16; j++) {
            if (ddt[i][j] == 0) std::cout << "  ."; //turning zero's into dot to read easily
            else std::cout << std::setw(3) << std::dec << ddt[i][j];
        }
        std::cout << std::endl;
    }
}