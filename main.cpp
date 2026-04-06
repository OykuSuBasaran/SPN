#include <iostream>
#include <vector>
#include <iomanip>
#include <bitset>
#include "KeySchedule.h"
#include "SPN.h"
#include "Components.h"
#include "Analyzer.h"

int main() {

    // Block Cipher 1 S-Box
    std::vector<uint8_t> sbox1 = {
        0x1, 0x9, 0x6, 0xD, 0x7, 0x3, 0x5, 0xF,
        0x2, 0xC, 0xE, 0xA, 0x4, 0xB, 0x8, 0x0
    };

    // Block Cipher 2 & 3 S-Box (z^-1 mod 17)
    std::vector<uint8_t> sbox2 = {
        0x0, 0x1, 0x9, 0x6, 0xD, 0x7, 0x3, 0x5,
        0xF, 0x2, 0xC, 0xE, 0xA, 0x4, 0xB, 0x8
    };

    // Block Cipher 1 & 2 Permütasyon (P-Box)
    std::vector<uint8_t> pbox1 = {
        0, 4, 8, 12, 1, 5, 9, 13, 2, 6, 10, 14, 3, 7, 11, 15
    };

    std::vector<uint8_t> pbox_default = {
        0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15
    };

    //Analysis (DDT)

    std::cout << "BLOCK CIPHER 1 S-BOX ANALYZE" << std::endl;
    Components::calculateDDT(sbox1);

    std::cout << "\nBLOCK CIPHER 2/3 S-BOX ANALYZE" << std::endl;
    Components::calculateDDT(sbox2);

    //Probability Expressions

    //highest posibility road for bc1(0x00E0 inpt diff)
    std::cout << "\nPROBABILITY EXPRESSION FOR BLOCK CIPHER 1" << std::endl;
    Analyzer::tracePath(0x00E0, sbox1, pbox1, 3);

    //for bc2 (same road, farklý S-Box)
    std::cout << "\nPROBABILITY EXPRESSION FOR BLOCK CIPHER 2" << std::endl;
    Analyzer::tracePath(0x00E0, sbox2, pbox1, 3);

    //for bc3 (no permutaiton)
    std::cout << "\nPROBABILITY EXPRESSION FOR BLOCK CIPHER 3" << std::endl;
    Analyzer::tracePath(0x0040, sbox2, pbox_default, 3);

    //Encryption Test (forbc1) ---

    uint16_t masterKey = 0x1234;
    uint16_t plainText = 0xABCD;

    KeySchedule ks(masterKey, 5);
    ks.lfsr();

    SPN cipher(sbox1, pbox1, 4);
    uint16_t cipherText = cipher.encrypt(plainText, ks);

    std::cout << "\nSPN Encryption Test (BC1)" << std::endl;
    std::cout << "Master Key: 0x" << std::hex << std::uppercase << masterKey << std::endl;
    std::cout << "Plaintext : 0x" << plainText << " (" << std::bitset<16>(plainText) << ")" << std::endl;
    std::cout << "Ciphertext: 0x" << cipherText << " (" << std::bitset<16>(cipherText) << ")" << std::endl;

    return 0;
}