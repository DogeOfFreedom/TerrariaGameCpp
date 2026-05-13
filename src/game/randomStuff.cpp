#include <random>
#include "randomStuff.h"
#include <algorithm>

float getRandomFloat(ranlux24_base &rng, float min, float max) {
	uniform_real_distribution<float> dist(min, max);
	return dist(rng);
}

int getRandomInt(ranlux24_base &rng, int min, int max) {
	uniform_int_distribution<int> dist(min, max);
	return dist(rng);
}

bool getRandomChance(ranlux24_base &rng, float chance) {
	float genChance = getRandomFloat(rng, 0.0, 1.0);
	return genChance <= chance;
}

int getRandomIntBigBias(ranlux24_base& rng, int lower, int upper) {
	uniform_real_distribution<float> dist1(lower, upper);
	uniform_real_distribution<float> dist2(lower, upper);
	return max(dist1(rng), dist2(rng));
}