#include "chanceItem.h"
#include <vector>
#include <random>

using namespace std;

struct LootTable {
	vector<ChanceItem> chanceItemDrops;
	vector<Item> confirmedItemDrops;
	int totalWeight = 0;

	void addChanceItem(uint16_t type, int weight);

	void addConfirmedItem(uint16_t type);

	// Item chances must be calculated before this is called
	Item getSingleDrop(ranlux24_base rng);
	vector<Item> generateDrops(ranlux24_base rng, int numberOfChanceDrops);
};