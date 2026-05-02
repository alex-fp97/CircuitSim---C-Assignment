#pragma once
#include "sgg/graphics.h"

class MenuButton {

	class GlobalState* m_state = nullptr;

	graphics::Brush m_button_brush;
	graphics::Brush m_button_lines_br;

	float m_pos_x = 0;
	float m_pos_y = 0;
	
	float mx = 0;
	float my = 0;

	float m_button_size = 25.0f;

	bool pressed = false;

public:
	MenuButton();

	void init();
	void draw();
	void update(float dt);

	void setPressed(bool p) { pressed = p; }
	void setMouseXY(float x, float y) { mx = x; my = y; }
	void setCoords(float x, float y) { m_pos_x = x; m_pos_y = y; }

	const bool isPressed() const { return pressed; }
	const float getCenterX() const { return m_pos_x + m_button_size / 2.0f; }
	const float getCenterY() const { return m_pos_y + m_button_size / 2.0f; }
	const float getMouseX() const { return mx; }
	const float getMouseY() const { return my; }

	const bool contains(float x, float y) const;

};