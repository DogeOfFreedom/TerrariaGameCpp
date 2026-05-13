#include "gameMap.h"
#include "worldGenerator.h"
#include "randomStuff.h"
#include <unordered_map>
#include <tuple>
#include <cmath>
#include <iostream>

using namespace std;

struct layer {
	int initialY;         // Layer starting Y
	int currY;            // Current layer Y
	int maxUpDeviation;   // Max Layer can deviate upward
	int maxDownDeviation; // Max Layer can deviate downward
	float changeChance;     // Chance to fluctuate in the next column
};

void generateWorld(GameMap& gameMap, int seed) {
	unordered_map<string, layer> layers;
	layers["dirt"] = layer{50, 50, 10, 30, 0.3};
	layers["stone"] = layer{75, 75, 15, 20, 0.3};
	ranlux24_base rng(random_device{}());

	for (int x = 0; x < gameMap.w; x++) {
		volatile auto& dirtLayer = layers.at("dirt");
		volatile auto& stoneLayer = layers.at("stone");
		for (int y = 0; y < gameMap.h; y++) {
			// place block
			if (y < layers["dirt"].currY) {
				gameMap.getBlockSafe(x, y)->type = Block::air;
			}
			else if (y >= layers["dirt"].currY && y < layers["stone"].currY) {
				gameMap.getBlockSafe(x, y)->type = Block::dirt;
			}
			else {
				gameMap.getBlockSafe(x, y)->type = Block::stone;
			}
		}

		// Vary layer heights
		for (auto& [layerName, layerInfo] : layers) {
			bool layerLevelChanges = getRandomChance(rng, layerInfo.changeChance);
			if (layerLevelChanges) {
				int deviation = abs(layerInfo.initialY - layerInfo.currY);

				string direction = getRandomChance(rng, 0.5) == true ? "up" : "down"; // 50-50 chance to go up or down
				if (direction == "up") {
					if (deviation + 1 > layerInfo.maxUpDeviation) { // can't go up anymore
						layerInfo.currY += 1; // go down instead
					}
					else {
						layerInfo.currY -= 1;
					}
				}
				else {
					if (deviation + 1 > layerInfo.maxDownDeviation) { // can't go down anymore
						layerInfo.currY -= 1; // go up instead
					}
					else {
						layerInfo.currY += 1;
					}
				}
			}
		}
	}
}
