#include "gate.h"
#include "util.h"

Gate::Gate() : LevelObject(), m_width(0), m_height(0) {}

Gate::Gate(float x, float y, float w, float h) : LevelObject(x, y), m_width(w), m_height(h) {}

void Gate::draw()
{

	if (isHighlighted()) graphics::drawRect(getCoordX(), getCoordY(), getWidth(), getHeight(), m_highlight_brush);


	if (isSelected()) {
		if (isHighlighted()) m_highlight_brush.fill_opacity = 0.15f;
		graphics::drawRect(getCoordX(), getCoordY(), getWidth(), getHeight(), m_highlight_brush);
	}


	if (getInput()) {
		SETCOLOR(m_highlight_brush.fill_color, 1.0f, 1.0f, 0.0f);
		m_highlight_brush.fill_opacity = 0.4f;
		graphics::drawRect(getCoordX(), getCoordY(), getWidth(), getHeight(), m_highlight_brush);
	}

	graphics::drawRect(getCoordX(), getCoordY(), getWidth(), getHeight(), m_gate_brush);
}


void Gate::update(float dt)
{
	// Call parent update (sets mouse position and highlighting)
	LevelObject::update(dt);

	// Move gate if it's selected and mouse button is down
	if (isSelected() && m_state->getInstance()->getLevel()->getMouse()->button_left_down)
		setCoords(getMouseX(), getMouseY());
}

const bool Gate::contains(float x, float y) const
{
	float half_w = m_width * 0.5f;
	float half_h = m_height * 0.5f;

	return x >= getCoordX() - half_w &&
		x <= getCoordX() + half_w &&
		y >= getCoordY() - half_h &&
		y <= getCoordY() + half_h;
}