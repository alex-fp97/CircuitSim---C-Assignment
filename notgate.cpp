#include "notgate.h"
#include "globalstate.h"
#include "util.h"

NotGate::NotGate() : Gate(), m_input_pin(new Pin), m_output_pin(new Pin) {}

NotGate::NotGate(float x, float y) : Gate(x, y, 100, 50), m_input_pin(new Pin), m_output_pin(new Pin) {}

NotGate::~NotGate()
{
	if (m_input_pin) delete m_input_pin;
	if (m_output_pin) delete m_output_pin;
}

void NotGate::init()
{
	Gate::init();

	//initializing brushes
	m_gate_brush.outline_opacity = 0.0f;
	m_gate_brush.fill_opacity = 1.0f;
	m_gate_brush.texture = m_state->getFullAssetPath("notgate.png");

	//initializing input pin (centered on left side)
	m_input_pin->setCoords(getCoordX() - getWidth()*0.5f, getCoordY());
	m_input_pin->init();
	m_input_pin->makeInputPin(true);

	//initializing output pin (centered on right side)
	m_output_pin->setCoords(getCoordX() + getWidth() * 0.5f, getCoordY());
	m_output_pin->init();
	m_output_pin->makeInputPin(false);
}

void NotGate::draw()
{
	Gate::draw();

	m_input_pin->draw();
	m_output_pin->draw();
}

void NotGate::update(float dt)
{
	Gate::update(dt);

	setInput();
	setOutput();

	m_input_pin->setCoords(getCoordX() - getWidth() * 0.5f - m_input_pin->getSize(), getCoordY());
	m_output_pin->setCoords(getCoordX() + getWidth() * 0.5f + m_output_pin->getSize(), getCoordY());

	m_input_pin->update(dt);
	m_output_pin->update(dt);
}

const std::vector<Pin*> NotGate::getAllPins() const
{
	std::vector<Pin*> all_pins;

	all_pins.push_back(m_input_pin);
	all_pins.push_back(m_output_pin);

	return all_pins;
}

