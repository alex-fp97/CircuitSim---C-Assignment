#include "pin.h"
#include "util.h"
#include "globalstate.h"
#include <iostream>

Pin::Pin() : LevelObject(){}
Pin::Pin(float x, float y) : LevelObject(x, y) {}

Pin::~Pin()
{
}

void Pin::init()
{
	LevelObject::init();

	SETCOLOR(m_pin_brush.outline_color, 0, 0, 0);
	m_pin_brush.fill_opacity = 0.0f;
	m_pin_brush.outline_opacity = 1.0f;

	if (input_wire) input_wire->init();
	for (Wire* wire : m_output_wires)
		wire->init();
}

void Pin::draw() 
{
	LevelObject::draw();

	if (isHighlighted()) graphics::drawDisk(getCoordX(), getCoordY(), m_size, m_highlight_brush);

	//creating extra highlight when selected
	if (isSelected()) {
		graphics::drawDisk(getCoordX(), getCoordY(), m_size, m_highlight_brush);
	}

	//creating highlight when gate is active
	if (getOutput()) {
		SETCOLOR(m_highlight_brush.fill_color, 1.0f, 1.0f, 0.0f);
		m_highlight_brush.fill_opacity = 0.2f;
		graphics::drawDisk(getCoordX(), getCoordY(), m_size, m_highlight_brush);
	}
	graphics::drawDisk(getCoordX(), getCoordY(), m_size, m_pin_brush);

}

void Pin::update(float dt) 
{
	LevelObject::update(dt);

	if (input_wire) 
		setInput();
	setOutput();
}

const bool Pin::contains(float x, float y) const
{
	float dx = x - getCoordX();
	float dy = y - getCoordY();
	float distance = sqrtf(dx * dx + dy * dy);

	return distance < m_size;
}

std::vector<Wire*> Pin::getAllWires()
{
	std::vector<Wire*> all_wires;

	if (input_wire)
		all_wires.push_back(input_wire);
	
	for (Wire* wire : m_output_wires)
		all_wires.push_back(wire);

	return all_wires;
}

void Pin::setOutput(bool out) {
	m_output = m_input;
	for (Wire* output_wire : m_output_wires)
		output_wire->setInput(m_output);
}
void Pin::setInput(){ m_input = input_wire->getOutput(); }