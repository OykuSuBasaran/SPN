#ifndef ANALYZER_H
#define ANALYZER_H

#include <vector>
#include <cstdint>
#include <map>

struct PathStep {
    uint16_t inputDiff;
    uint16_t outputDiff;
    double probability;
};

class Analyzer {
public:
    static void tracePath(uint16_t initialDiff,
        const std::vector<uint8_t>& sbox,
        const std::vector<uint8_t>& pbox,
        int rounds = 3);

private:
    //highest delta(y) for spesific delta(x) on ddt
    static uint8_t getBestSBoxTransition(uint8_t deltaX,
        const std::vector<uint8_t>& sbox,
        double& outProb);
};

#endif
