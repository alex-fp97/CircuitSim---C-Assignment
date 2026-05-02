#pragma once
#include <vector>
#include "sgg/graphics.h"
#include "gate.h"
#include "wire.h"


class Level {

	graphics::Brush m_background_brush;
	graphics::Brush m_grid_brush;
	graphics::Brush m_text_brush;

	class GlobalState* m_state;

	class SideMenu* m_level_menu = nullptr;

	std::vector<class Gate*> m_level_objects;
	std::vector<class Wire*> m_wires;

	graphics::MouseState* ms = nullptr;

	Pin* starting_pin = nullptr;
	Wire* current_wire = nullptr;
	bool is_creating_wire = false;

	const std::string m_id;

	float canvas_width = 1600.0f;
	float canvas_height = 900.0f;

	int m_columns = (int)canvas_width / 32;
	int m_rows = (int)canvas_height / 32;

	float center_x = canvas_width / 2.0f;
	float center_y = canvas_height / 2.0f;

	float mx = 0;
	float my = 0;

public:
	Level();
	~Level();

	void init();
	void draw();
	void update(float dt);

	const float getCanvasWidth() const { return canvas_width; }
	const float getCanvasHeight() const { return canvas_height; }
	const float getCenterX() const { return center_x; }
	const float getCenterY() const { return center_y; }
	const float getMouseX() const { return mx; }
	const float getMouseY() const { return my; }

	const Pin* getSelectedPin() const;
	Pin* getPinAtPosition(float x, float y) const;
	Gate* getGateAtPosition(float x, float y) const;
	Gate* getGateOwningPin(const Pin* pin) const;  

	void spawnGate(Gate* gate_template);

	void wireCreation();
	void handleDeletion(); 
	void handleSelection();

	graphics::MouseState* getMouse() const { return ms; }

	class SideMenu* getMenu() { return m_level_menu; }

	std::string getId() { return m_id; }

	const std::vector<Gate*>& getLevelObjects() const { return m_level_objects; }
};