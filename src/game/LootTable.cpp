#include "LootTable.h"
#include "randomStuff.h"
#include <random>

void LootTable::addChanceItem(uint16_t type, int weight) {
	chanceItemDrops.push_back(ChanceItem{ type, weight });
	totalWeight += weight;
}

void LootTable::addConfirmedItem(uint16_t type) {
	confirmedItemDrops.push_back(Item{ type });
}

Item LootTable::getSingleDrop(ranlux24_base rng) {
	float roll = getRandomFloat(rng, 0, totalWeight);
	float min, max = 0;
	for (auto& item : chanceItemDrops) {
		min = max;
		max += item.weight;
		if (roll >= min && roll < max) {
			return Item{ item.type };
		}
	}
}

vector<Item> LootTable::generateDrops(ranlux24_base rng, int numberOfChanceDrops) {
	vector<Item> drops;

	// confirmed drops
	for (auto& item : confirmedItemDrops) {
		drops.push_back(item);
	}

	// chance drops
	for (int i = 0; i <= numberOfChanceDrops; i++) {
		drops.push_back(getSingleDrop(rng));
	}

	return drops;
}