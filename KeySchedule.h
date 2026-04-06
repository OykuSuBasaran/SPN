#ifndef KEY_SCHEDULE_H
#define KEY_SCHEDULE_H


#include<cstdint>
#include <vector>

class KeySchedule {

private:
	uint16_t masterKey;
	std::vector<uint16_t> roundKeyVector;
	int rounds;

public:
	KeySchedule(uint16_t masterKey, int rounds);

	void lfsr();
	uint16_t getRoundKey(int roundNum) const;
};
#endif // !KEY_SCHEDULE_H