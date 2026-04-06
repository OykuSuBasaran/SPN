#include "Analyzer.h"
#include "Components.h"
#include <iostream>
#include <iomanip>
#include <cmath>

uint8_t Analyzer::getBestSBoxTransition(uint8_t deltaX, const std::vector<uint8_t>& sbox, double& outProb) {
    if (deltaX == 0) { outProb = 1.0; return 0; }

    int maxCount = 0;
    uint8_t bestDeltaY = 0;

    //scan DDt logic
    for (uint8_t deltaY = 0; deltaY < 16; deltaY++) {
        int count = 0;
        for (int x1 = 0; x1 < 16; x1++) {
            int x2 = x1 ^ deltaX;
            if ((sbox[x1] ^ sbox[x2]) == deltaY) count++;
        }
        if (count > maxCount) {
            maxCount = count;
            bestDeltaY = deltaY;
        }
    }
    outProb = maxCount / 16.0;
    return bestDeltaY;
}

void Analyzer::tracePath(uint16_t initialDiff, const std::vector<uint8_t>& sbox, const std::vector<uint8_t>& pbox, int rounds) {
    uint16_t currentDiff = initialDiff;
    double totalProbability = 1.0;

    std::cout << "\n--- Differential Characteristic Path ---" << std::endl;
    std::cout << "Initial Input Difference (Delta P): 0x" << std::hex << initialDiff << std::endl;

    for (int r = 1; r <= rounds; r++) {
        uint16_t afterSBox = 0;
        double roundProb = 1.0;

        //check 4-segments
        for (int i = 0; i < 4; i++) {
            uint8_t segmentDiff = (currentDiff >> (i * 4)) & 0xF;
            if (segmentDiff != 0) {
                double prob;
                uint8_t bestY = getBestSBoxTransition(segmentDiff, sbox, prob);
                afterSBox |= (bestY << (i * 4));
                roundProb *= prob;
            }
        }

        //to permutation layer
        uint16_t afterPBox = Components::permutation(afterSBox, pbox);

        std::cout << "Round " << std::dec << r << ": "
            << "In: 0x" << std::hex << currentDiff
            << " -> S-Box Out: 0x" << afterSBox
            << " -> P-Box Out: 0x" << afterPBox
            << " | Prob: " << std::fixed << std::setprecision(4) << roundProb << std::endl;

        currentDiff = afterPBox;
        totalProbability *= roundProb;
    }

    std::cout << "---------------------------------------" << std::endl;
    std::cout << "Total Path Probability (P_char): " << std::scientific << totalProbability << std::endl;
}