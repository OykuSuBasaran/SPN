#include "SPN.h"

SPN::SPN(std::vector<uint8_t> s, std::vector<uint8_t> p, int r)
    : sbox(s), pbox(p), rounds(r) {}

uint16_t SPN::encrypt(uint16_t plainText, const KeySchedule& ks) {
    uint16_t state = plainText;

    //initial subkey K1 mixing
    state ^= ks.getRoundKey(0); //xor w/ k1

    //Round 1, 2 ve 3 (S-Box -> Permute -> Key Mixing)
    for (int i = 1; i <= 3; i++) {
        // S-Box layer (S11-S14, S21-S24, S31-S34)
        state = Components::substitution(state, sbox);

        //permutation layer
        state = Components::permutation(state, pbox);

        //key mixing (K2, K3, K4)
        state ^= ks.getRoundKey(i);
    }

    //Round 4 (S-Box -> Final Key Mixing)
    //there is no permutaiton in this round.
    state = Components::substitution(state, sbox); // S41-S44

    //Final subkey K5 mixing
    state ^= ks.getRoundKey(4); //xor w/k5

    return state;
}