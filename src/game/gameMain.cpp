#include "gameMain.h"
#include <raylib.h>
#include <imgui.h>
#include <rlImGui.h>
#include "../../include/imGuiTheme.h"
#include <iostream>
#include <fstream>
#include <asserts.h>
#include <AssetManager.h>
#include <gameMap.h>
#include <helpers.h>
#include <raymath.h>
#include <random>
#include "randomStuff.h"
#include "worldGenerator.h"

using namespace std;

struct GameData {
	GameMap gameMap;
	Camera2D camera;
	int currentBlockType = Block::dirt;
} gameData;

AssetManager assetManager;

bool initGame() {
	
	// create map and place some blocks
	gameData.gameMap.create(700, 500);

	generateWorld(gameData.gameMap);

	// tmp: set whole world to be sand
	//for (auto& b : gameData.gameMap.mapData) { b.type = Block::sand; }

	// setup camera
	gameData.camera.target = { 0, 0 };
	gameData.camera.rotation = 0.0f;
	gameData.camera.zoom = 1.0f;

	// Load in textures
	assetManager.loadAll();

	return true;
};

bool updateGame() {
	
	float deltaTime = GetFrameTime();
	if (deltaTime > 1.0f / 5) { deltaTime = 1.0f / 5; }

	// Screen dimensions
	gameData.camera.offset = {GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f};

	ClearBackground({ 128, 94, 191, 255});

	BeginMode2D(gameData.camera); // use camera

	// Camera controls
	static float CAMERA_SPEED = 7.0f;
	if (IsKeyDown(KEY_LEFT)) { gameData.camera.target.x -= CAMERA_SPEED * deltaTime; }
	if (IsKeyDown(KEY_RIGHT)) { gameData.camera.target.x += CAMERA_SPEED * deltaTime; }
	if (IsKeyDown(KEY_UP)) { gameData.camera.target.y -= CAMERA_SPEED * deltaTime; }
	if (IsKeyDown(KEY_DOWN)) { gameData.camera.target.y += CAMERA_SPEED * deltaTime; }

#pragma region simpleBlockSelector
	// simple block selector using 0-9 keys
	if (IsKeyPressed(KEY_ZERO)) { gameData.currentBlockType = Block::woodLog; }
	if (IsKeyPressed(KEY_ONE)) { gameData.currentBlockType = Block::leaves; }
	if (IsKeyPressed(KEY_TWO)) { gameData.currentBlockType = Block::sand; }
	if (IsKeyPressed(KEY_THREE)) { gameData.currentBlockType = Block::sandRuby; }
	if (IsKeyPressed(KEY_FOUR)) { gameData.currentBlockType = Block::sandStone; }
	if (IsKeyPressed(KEY_FIVE)) { gameData.currentBlockType = Block::woodPlank; }
	if (IsKeyPressed(KEY_SIX)) { gameData.currentBlockType = Block::stoneBricks; }
	if (IsKeyPressed(KEY_SEVEN)) { gameData.currentBlockType = Block::clay; }
	if (IsKeyPressed(KEY_EIGHT)) { gameData.currentBlockType = Block::woodLog; }
	if (IsKeyPressed(KEY_NINE)) { gameData.currentBlockType = Block::table; }
#pragma endregion

	// get cursor position
	Vector2 worldPos = GetScreenToWorld2D(GetMousePosition(), gameData.camera);
	int blockX = (int)floor(worldPos.x);
	int blockY = (int)floor(worldPos.y);

	// break / place block on click
	if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) { // break
		auto block = gameData.gameMap.getBlockSafe(blockX, blockY);
		if (block) {
			*block = {};
		}
	}
	if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) { // place
		auto block = gameData.gameMap.getBlockSafe(blockX, blockY);
		if (block) {
			//block->type = Block::dirt;
			block->type = gameData.currentBlockType;
		}
	}

	// Only render what is visible in the window
	Vector2 topLeft = GetScreenToWorld2D({ 0, 0 }, gameData.camera);
	Vector2 bottomRight = GetScreenToWorld2D({ (float)GetScreenWidth(), (float)GetScreenHeight()}, gameData.camera);

	int minX = (int)floorf(topLeft.x - 1);
	int maxX = (int)ceilf(bottomRight.x + 1);
	int minY = (int)floorf(topLeft.y - 1);
	int maxY = (int)ceilf(bottomRight.y + 1);

	int screenStartX = Clamp(minX, 0, gameData.gameMap.w - 1);
	int screenEndX = Clamp(maxX, 0, gameData.gameMap.w - 1);

	int screenStartY = Clamp(minY, 0, gameData.gameMap.h - 1);
	int screenEndY = Clamp(maxY, 0, gameData.gameMap.h - 1);

	int textureSize = 32; // Each block is 32px x 32px
	
	
	
	for (int y = screenStartY; y <= screenEndY; y++) {
		for (int x = screenStartX; x <= screenEndX; x++) {
			auto &block = gameData.gameMap.getBlockUnsafe(x, y);

			if (block.type != Block::air) {
				// compute position for rendering
				Rectangle textureUV;
				textureUV.width = textureSize; 
				textureUV.height = textureSize;
				textureUV.x = textureSize * block.type;
				textureUV.y = 0;
				float size = 1; // Each block should be 1px big to simplify calculations

				if (block.type == Block::woodLog) {			
					auto aboveBlock = gameData.gameMap.getBlockSafe(x, y - 1);
					auto belowBlock = gameData.gameMap.getBlockSafe(x, y + 1);
					auto leftBlock = gameData.gameMap.getBlockSafe(x - 1, y);
					auto rightBlock = gameData.gameMap.getBlockSafe(x + 1, y);

					auto aboveBlockType = aboveBlock == nullptr ? Block::air : aboveBlock->type;
					auto belowBlockType = belowBlock == nullptr ? Block::air : belowBlock->type;
					auto leftBlockType = leftBlock == nullptr ? Block::air : leftBlock->type;
					auto rightBlockType = aboveBlock == nullptr ? Block::air : rightBlock->type;

					Rectangle textureLocation;
					if (aboveBlockType == Block::leaves) { // 3 sides have leaves
						textureLocation = getTextureAtlas(5, block.variant, textureSize, textureSize);
					}
					else { // Don't have leaves on 3 sides
						if (leftBlockType == Block::leaves && rightBlockType == Block::leaves) { // 2 sides have leaves
							textureLocation = getTextureAtlas(1, block.variant, textureSize, textureSize);
						}
						else if (leftBlockType == Block::leaves) { // left side leaves
							textureLocation = getTextureAtlas(3, block.variant, textureSize, textureSize);
						}
						else if (rightBlockType == Block::leaves) { // right side leaves
							textureLocation = getTextureAtlas(2, block.variant, textureSize, textureSize);
						}
						else { // no leaves
							if (aboveBlockType == Block::air) { // Top of tree
								textureLocation = belowBlockType == Block::air || belowBlockType == Block::woodLog 
									? getTextureAtlas(6, block.variant, textureSize, textureSize) 
									: getTextureAtlas(7, block.variant, textureSize, textureSize);
							}
							else { // Not Top
								textureLocation = belowBlockType == Block::air || belowBlockType == Block::woodLog
									? getTextureAtlas(0, block.variant, textureSize, textureSize) 
									: getTextureAtlas(4, block.variant, textureSize, textureSize);
							}
						}
					}

					DrawTexturePro(
						assetManager.treeTextures,
						textureLocation,
						{ (float)x, (float)y, size, size },
						{ 0, 0 },
						0.0f,
						WHITE
					);
				}
				else {
					DrawTexturePro(
						assetManager.textures,
						getTextureAtlas(block.type, block.variant, textureSize, textureSize), // Get the relevant part of the texture atlas for the block
						{ (float)x, (float)y, size, size },
						{ 0, 0 },
						0.0f,
						WHITE
					);
				}
				
			}
		}
	}

	// draw frame ontop of selected block
	DrawTexturePro(assetManager.frame,
	{ 0, 0, (float)assetManager.frame.width, (float)assetManager.frame.height },
	{ (float)blockX, (float)blockY, 1, 1},
	{0, 0},
	0.0f,
	WHITE
	);

	EndMode2D();

	ImGui::Begin("Game Controls");
	ImGui::SliderFloat("Camera Zoom", &gameData.camera.zoom, 1, 150);
	ImGui::SliderFloat("Camera Speed", &CAMERA_SPEED, 5, 30);
	ImGui::End();


	DrawFPS(10, 10);
	return true;
};

void closeGame() {
	ofstream f(RESOURCES_PATH "log.txt");
	f << "Close game";
	f.close();
}
