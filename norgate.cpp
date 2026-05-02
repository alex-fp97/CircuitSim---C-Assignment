#include "norgate.h"
#include "globalstate.h"
#include "util.h"

NorGate::NorGate() : Gate(), m_input_pin1(new Pin), m_input_pin2(new Pin), m_output_pin(new Pin) {}

NorGate::NorGate(float x, float y) : Gate(x, y, 100, 50), m_input_pin1(new Pin), m_input_pin2(new Pin), m_output_pin(new Pin) {}

NorGate::~NorGate()
{
	if (m_input_pin1)
		delete m_input_pin1;
	if (m_input_pin2)
		delete m_input_pin2;
	if (m_output_pin)
		delete m_output_pin;
}

void NorGate::init()
{
	Gate::init();

	m_gate_brush.outline_opacity = 0.0f;
	m_gate_brush.fill_opacity = 1.0f;
	m_gate_brush.texture = m_state->getFullAssetPath("norgate.png");

	m_input_pin1->setCoords(getCoordX() - getWidth() * 0.5f, getCoordY() - getHeight() * 0.25f);
	m_input_pin2->setCoords(getCoordX() - getWidth() * 0.5f, getCoordY() + getHeight() * 0.25f);
	m_input_pin1->init();
	m_input_pin2->init();
	m_input_pin1->makeInputPin(true);
	m_input_pin2->makeInputPin(true);

	m_output_pin->setCoords(getCoordX() + getWidth() * 0.5f, getCoordY());
	m_output_pin->init();
	m_output_pin->makeInputPin(false);
}

void NorGate::draw()
{
	Gate::draw();

	m_input_pin1->draw();
	m_input_pin2->draw();
	m_output_pin->draw();
}

void NorGate::update(float dt)
{
	Gate::update(dt);

	setInput();
	setOutput();

	m_input_pin1->setCoords(getCoordX() - getWidth() * 0.5f - m_input_pin1->getSize(), getCoordY() - getHeight() * 0.25f);
	m_input_pin2->setCoords(getCoordX() - getWidth() * 0.5f - m_input_pin2->getSize(), getCoordY() + getHeight() * 0.25f);
	m_output_pin->setCoords(getCoordX() + getWidth() * 0.5f + m_output_pin->getSize(), getCoordY());

	m_input_pin1->update(dt);
	m_input_pin2->update(dt);
	m_output_pin->update(dt);
}

const std::vector<Pin *> NorGate::getAllPins() const
{
	std::vector<Pin *> all_pins;

	all_pins.push_back(m_input_pin1);
	all_pins.push_back(m_input_pin2);
	all_pins.push_back(m_output_pin);

	return all_pins;
}
