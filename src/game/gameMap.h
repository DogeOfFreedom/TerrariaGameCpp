#pragma once
#include <vector>
#include "block.h"

struct GameMap {
	// Map dimensions
	int w = 0;
	int h = 0;

	std::vector<Block> mapData;

	void create(int w, int h);

	Block &getBlockUnsafe(int x, int y);

	Block *getBlockSafe(int x, int y);
};