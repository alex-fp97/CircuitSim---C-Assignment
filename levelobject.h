#pragma once
#include "sgg/graphics.h"

class LevelObject {

	int m_id = 0;

	static int next_id;

	bool highlighted = false;
	bool selected = false;

	float m_pos_x = 0;
	float m_pos_y = 0;
	float mx = 0;
	float my = 0;

protected:

	graphics::Brush m_highlight_brush;
	class GlobalState* m_state;

public:
	LevelObject();
	LevelObject(float x, float y);
	~LevelObject();

	virtual void init();
	virtual void draw();
	virtual void update(float dt);

	void setCoordX(float x) { m_pos_x = x; }
	void setCoordY(float y) { m_pos_y = y; }
	void setMouseXY(float x, float y) { mx = x; my = y; }
	void setCoords(float x, float y) { m_pos_x = x; m_pos_y = y; }

	const float getCoordX() const { return m_pos_x; }
	const float getCoordY() const { return m_pos_y; }
	const float getMouseX() const { return mx; }
	const float getMouseY() const { return my; }
	const int getId() const { return m_id; }

	virtual const bool contains(float x, float y) const = 0;

	const bool isSelected() const { return selected; }
	const bool isHighlighted() const { return highlighted; }

	void setSelected(bool s) { selected = s; }
	void setHighlighted(bool h) { highlighted = h; }
};