#include "helpers.h"

Rectangle getTextureAtlas(int blockType, int variant, int cellSizePixelsX, int cellSizePixelsY) {
	return Rectangle{ (float)blockType * cellSizePixelsX, (float)variant * cellSizePixelsX, (float)cellSizePixelsX, (float)cellSizePixelsY };
}

