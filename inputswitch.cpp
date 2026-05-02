#include "inputswitch.h"
#include "globalstate.h"
#include "util.h"

InputSwitch::InputSwitch() : Gate(), m_output_pin(new Pin) {}

InputSwitch::InputSwitch(float x, float y) : Gate(x, y, 80, 80), m_output_pin(new Pin) {}

InputSwitch::InputSwitch(float x, float y, bool initial_state) 
	: Gate(x, y, 80, 80), m_active(initial_state), m_output_pin(new Pin) {}

InputSwitch::~InputSwitch()
{
	if (m_output_pin) delete m_output_pin;
}

void InputSwitch::init()
{
	Gate::init();

	
	SETCOLOR(m_switch_brush.fill_color, 0.2f, 0.2f, 0.2f);
	SETCOLOR(m_switch_brush.outline_color, 0.0f, 0.0f, 0.0f);
	m_switch_brush.fill_opacity = 1.0f;
	m_switch_brush.outline_opacity = 1.0f;
	m_switch_brush.outline_width = 2.0f;

	
	m_light_brush.fill_opacity = 1.0f;
	m_light_brush.outline_opacity = 0.0f;

	
	m_output_pin->setCoords(getCoordX() + getWidth() * 0.5f, getCoordY());
	m_output_pin->init();
	m_output_pin->makeInputPin(false);
}

void InputSwitch::draw()
{
	if (isHighlighted()) {
		graphics::drawRect(getCoordX(), getCoordY(), getWidth()*0.7f, getHeight()*0.7f, m_highlight_brush);
	}

	if (isSelected()) {
		if (isHighlighted()) m_highlight_brush.fill_opacity = 0.15f;
		graphics::drawRect(getCoordX(), getCoordY(), getWidth() * 0.7f, getHeight() * 0.7f, m_highlight_brush);
	}

	
	graphics::drawRect(getCoordX(), getCoordY(), getWidth() * 0.7f, getHeight() * 0.7f, m_switch_brush);

	
	float indicator_radius = 20.0f;
	if (m_active) {
		// ON 
		SETCOLOR(m_light_brush.fill_color, 0.0f, 1.0f, 0.0f);
		m_light_brush.fill_opacity = 0.8f;
		
		
		SETCOLOR(m_light_brush.fill_color, 0.0f, 1.0f, 0.0f);
		m_light_brush.fill_opacity = 0.3f;
		graphics::drawDisk(getCoordX(), getCoordY(), indicator_radius + 8.0f, m_light_brush);
		
		
		m_light_brush.fill_opacity = 1.0f;
		graphics::drawDisk(getCoordX(), getCoordY(), indicator_radius, m_light_brush);
	}
	else {
		// OFF 
		SETCOLOR(m_light_brush.fill_color, 0.3f, 0.0f, 0.0f);
		m_light_brush.fill_opacity = 0.6f;
		graphics::drawDisk(getCoordX(), getCoordY(), indicator_radius, m_light_brush);
	}

	
	graphics::Brush text_brush;
	SETCOLOR(text_brush.fill_color, 1.0f, 1.0f, 1.0f);
	text_brush.fill_opacity = 1.0f;
	
	std::string label = m_active ? "1" : "0";
	graphics::drawText(getCoordX() - 10, getCoordY() + 10, 30, label, text_brush);


	m_output_pin->draw();
}

void InputSwitch::update(float dt)
{
	Gate::update(dt);

	
	if (contains(m_state->getInstance()->getLevel()->getMouseX(), m_state->getInstance()->getLevel()->getMouseY()) && m_state->getInstance()->getLevel()->getMouse()->button_right_pressed) {
		toggle();
		if (m_state->getInstance()->getLevel()->getMouse()->button_left_pressed) toggle();
	}

	m_output_pin->setCoords(getCoordX() + getWidth() * 0.7f * 0.5f + m_output_pin->getSize(), getCoordY());
	m_output_pin->update(dt);

	setOutput();
}

const std::vector<Pin*> InputSwitch::getAllPins() const
{
	std::vector<Pin*> all_pins;
	all_pins.push_back(m_output_pin);
	return all_pins;
}

