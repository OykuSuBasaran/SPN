#ifndef COMPONENTS_H
#define COMPONENTS_H

#include <cstdint>
#include <vector>

class Components {

public:
	//4 bit oriented, modular
	static uint16_t substitution(uint16_t u, const std::vector<uint8_t>& givenS);

	//4 bit oriented, modular
	static uint16_t permutation(uint16_t v, const std::vector<uint8_t>& givenP);

	//S-box differential DT
	static void calculateDDT(const std::vector<uint8_t>& sbox);
};
#endif // !