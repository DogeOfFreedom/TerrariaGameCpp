#pragma once
#include <raylib.h>

struct AssetManager {
	Texture2D dirt = {};
	Texture2D textures = {};
	Texture2D wallTextures = {};
	Texture2D frame = {};
	Texture2D treeTextures = {};

	void loadAll();
};