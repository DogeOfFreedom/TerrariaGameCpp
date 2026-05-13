#include "gameMap.h"
#include <asserts.h>
#include "hashpair.h"

void GameMap::create(int w, int h) {
	*this = {}; // reset the struct
	mapData.resize(w * h); // resize array to new map size

	this->w = w;
	this->h = h;

	int i = 0;
	for (auto& e : mapData) { 
		e = {}; // Clear all blocks in the map
		
		// Get block co-ordinates
		int x = i % w;
		int y = (i - x) / w;
		e.variant = hash_pair(x, y) % 4;  // Set block variant (0-3)
		i++;
	} 
}

Block &GameMap::getBlockUnsafe(int x, int y) {
	permaAssertCommentDevelopement(mapData.size() == w * h, "Map data not initialized");

	permaAssertCommentDevelopement(x >= 0 && x <= w && y >= 0 && y <= h, "getBlockUnsafe out of bounds error");

	return mapData[x + y * w];
}

Block *GameMap::getBlockSafe(int x, int y) {
	permaAssertCommentDevelopement(mapData.size() == w * h, "Map data not initialized");

	if (x < 0 || x > w || y < 0 || y > h) { return nullptr; }

	return &mapData[x + y * w];
}