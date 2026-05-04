#pragma once
#include "sgg/graphics.h"
#include "gate.h"
#include "globalstate.h"


class SideMenu {

	class GlobalState* m_state;
	
	graphics::Brush m_button_brush;
	graphics::Brush m_button_lines_br;
	graphics::Brush m_panel_brush;

	float m_pos_x = 0;
	float m_pos_y = 0;
	
	float m_size_x = 200.0f;
	float m_size_y = m_state->getLevel()->getCanvasHeight() * 2.0f;

	float center_x = m_pos_x - m_size_x / 2.0f;
	float center_y = m_pos_y + m_state->getLevel()->getCanvasHeight() / 2.0f;

	class MenuButton* m_menu_button = nullptr;

	std::vector<Gate*> m_menu_objects;

public:
	SideMenu();
	~SideMenu();

	MenuButton* getButton() { return m_menu_button; }

	const float getCoordX() const { return m_pos_x; }
	const float getCenterX() const { return m_pos_x - m_size_x * 0.5f; }
	const float getCenterY() const { return m_pos_y + m_state->getLevel()->getCanvasHeight() / 2.0f; }
	const float getSizeX() const { return m_size_x; }
	
	void setCoordX(float x) { m_pos_x = x; }

	Gate* getGateTemplateAtPosition(float x, float y) const;
	const std::vector<Gate*>& getMenuObjects() const { return m_menu_objects; }

	void init();
	void draw();
	void update(float dt);
};