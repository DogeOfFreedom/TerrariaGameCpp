#include <random>

using namespace std;

// Return a float [min, max)
float getRandomFloat(ranlux24_base &rng, float min, float max);

// Return a int [min, max)
int getRandomInt(ranlux24_base &rng, int min, int max);

bool getRandomChance(ranlux24_base& rng, float chance);

int getRandomIntBigBias(ranlux24_base& rng, int min, int max);