#ifndef SPN_H
#define SPN_H

#include "KeySchedule.h"
#include "Components.h"
#include <vector>
#include <cstdint>

class SPN {
private:
    std::vector<uint8_t> sbox;
    std::vector<uint8_t> pbox;
    int rounds;

public:
    //Constructor
    SPN(std::vector<uint8_t> s, std::vector<uint8_t> p, int r = 4);

    //Encryption func
    uint16_t encrypt(uint16_t plainText, const KeySchedule& ks);
};

#endif