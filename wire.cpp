#include "wire.h"
#include "util.h"
#include "globalstate.h"

Wire::Wire() : m_state(GlobalState::getInstance()), m_id(next_id++) {}

Wire::Wire(float x1, float y1, float x2, float y2)
	: m_pos_x1(x1), m_pos_y1(y1), m_pos_x2(x2), m_pos_y2(y2), m_state(GlobalState::getInstance()), m_id(next_id++) {}

Wire::~Wire()
{
}

void Wire::init()
{
	SETCOLOR(m_wire_brush.outline_color, 0.0f, 0.0f, 0.0f);
	m_wire_brush.outline_opacity = 1.0f;

	if (m_input_pin) setCoords1(m_input_pin->getCoordX(), m_input_pin->getCoordY());
	if (m_output_pin) setCoords2(m_output_pin->getCoordX(), m_output_pin->getCoordY());
}

void Wire::draw()
{
	if (getOutput()) {
		SETCOLOR(m_wire_brush.outline_color, 1.0f, 1.0f, 0.0f);  //yellow when active
		m_wire_brush.outline_opacity = 0.5f;
	}
	else {
		SETCOLOR(m_wire_brush.outline_color, 0.0f, 0.0f, 0.0f);  //black when inactive
	}
	graphics::drawLine(getCoordX1(), getCoordY1(), getCoordX2(), getCoordY2(), m_wire_brush);
}

void Wire::update(float dt)
{
	setInput();
	setOutput();

	//updating end points to follow pins when they move
	if(m_input_pin)
		setCoords1(m_input_pin->getCoordX(), m_input_pin->getCoordY());
	if(m_output_pin)
		setCoords2(m_output_pin->getCoordX(), m_output_pin->getCoordY());
}

void Wire::addInputPin(Pin* pin) { m_input_pin = pin; }

void Wire::addOutputPin(Pin* pin){ m_output_pin = pin; }

void Wire::setInput() {
	if (m_input_pin)
		m_input = m_input_pin->getOutput();
}

int Wire::next_id = 1;