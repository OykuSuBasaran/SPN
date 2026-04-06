#include <iostream>
#include <cstdint>
#include <numeric>
#include "KeySchedule.h"

KeySchedule::KeySchedule(uint16_t mk, int rounds) {
	masterKey = mk;
	this->rounds = rounds;
	roundKeyVector.clear();
}

void KeySchedule::lfsr() {
    uint16_t currentKey = masterKey;
    roundKeyVector.clear();

    for (int i = 0; i < rounds; i++) { //Total 5 round keys
        //Eq 2: Shift right (j = j + 1)
        uint16_t nextKey = currentKey >> 1;

        //Eq 1: XOR's
        uint16_t bit0 = (currentKey >> 0) & 1;
        uint16_t bit2 = (currentKey >> 2) & 1;
        uint16_t bit4 = (currentKey >> 4) & 1;
        uint16_t bit5 = (currentKey >> 5) & 1;

        uint16_t newBit15 = bit0 ^ bit2 ^ bit4 ^ bit5;
        nextKey |= (newBit15 << 15);

        roundKeyVector.push_back(nextKey); //Adding K(i+1)
        currentKey = nextKey;//Update
    }
}

uint16_t KeySchedule::getRoundKey(int idx) const {
    return roundKeyVector[idx];
}

