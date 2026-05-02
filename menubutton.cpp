#include "menubutton.h"
#include "util.h"
#include "globalstate.h"
#include "sidemenu.h"

MenuButton::MenuButton() : m_state(GlobalState::getInstance()), m_pos_x(0), m_pos_y(0) {}

void MenuButton::init() 
{
	SETCOLOR(m_button_brush.fill_color, 0.5f, 0.5f, 0.5f);
	m_button_brush.fill_opacity = 1.0f;
	m_button_brush.outline_opacity = 0.0f;

	SETCOLOR(m_button_lines_br.outline_color, 1.0f, 1.0f, 1.0f);
	m_button_lines_br.fill_opacity = 1.0f;
	m_button_lines_br.outline_opacity = 1.0f;
}

void MenuButton::draw()
{
	graphics::drawRect(getCenterX(), getCenterY(), m_button_size, m_button_size, m_button_brush);
	graphics::drawLine(getCenterX() - m_button_size * 0.25f, getCenterY() - m_button_size * 0.25f, getCenterX() + m_button_size * 0.25f, getCenterY() - m_button_size * 0.25f, m_button_lines_br);
	graphics::drawLine(getCenterX() - m_button_size * 0.25f, getCenterY(), getCenterX() + m_button_size * 0.25f, getCenterY(), m_button_lines_br);
	graphics::drawLine(getCenterX() - m_button_size * 0.25f, getCenterY() + m_button_size * 0.25f, getCenterX() + m_button_size * 0.25f, getCenterY() + m_button_size * 0.25f, m_button_lines_br);
}

void MenuButton::update(float dt)
{
	setMouseXY(m_state->getInstance()->getLevel()->getMouseX(), m_state->getInstance()->getLevel()->getMouseY());

	if(contains(getMouseX(), getMouseY()) && m_state->getInstance()->getLevel()->getMouse()->button_left_pressed)
		setPressed(!isPressed());

	setCoords(m_state->getInstance()->getLevel()->getMenu()->getSizeX() * isPressed(), m_pos_y);
}

const bool MenuButton::contains(float x, float y) const
{
	return x >= m_pos_x &&
		x <= m_pos_x + m_button_size &&
		y >= m_pos_y &&
		y <= m_pos_y + m_button_size;
}