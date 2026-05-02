#pragma once
#include <vector>
#include "level.h"
#include "sgg/graphics.h"

class GlobalState {

	std::string m_asset_path = "assets\\";

	static GlobalState* m_unique_instance;

	class Level* m_current_level = 0;

public:
	GlobalState() {}
	~GlobalState();

	void init();
	void draw();
	void update(float dt);

	static GlobalState* getInstance();

	Level* getLevel() { return m_current_level; }

	std::string getAssetDir();
	std::string getFullAssetPath(const std::string& asset);
};