#include "level.h"
#include "util.h"
#include "globalstate.h"
#include "sidemenu.h"
#include "menubutton.h"
#include "andgate.h"
#include "orgate.h"
#include "notgate.h"
#include "xorgate.h"
#include "nandgate.h"
#include "norgate.h"
#include "xnorgate.h"
#include "inputswitch.h"
#include "outputled.h"
#include <typeinfo>
#include <algorithm>
#include <iostream>

Level::Level() : m_state(GlobalState::getInstance()) {}

Level::~Level()
{
	for (Gate* objects : m_level_objects)
		delete objects;
	for (Wire* wire : m_wires)
		delete wire;

	if (ms)
		delete ms;
	if (m_level_menu)
		delete m_level_menu;
}

void Level::init()
{
	SETCOLOR(m_background_brush.fill_color, 1, 1, 1);
	m_background_brush.fill_opacity = 1.0f;
	m_background_brush.outline_opacity = 0.0f;

	SETCOLOR(m_grid_brush.fill_color, 0.0f, 0.0f, 0.0f);
	m_grid_brush.fill_opacity = 1.0f;
	m_grid_brush.outline_opacity = 1.0f;

	ms = new graphics::MouseState;

	for (Gate* gate : m_level_objects)
		gate->init();

	m_level_menu = new SideMenu;
	m_level_menu->init();
}

void Level::draw()
{
	graphics::setWindowBackground(m_background_brush);

	for (int i = 0; i < m_rows; i++)
		for (int j = 0; j < m_columns; j++)
			graphics::drawDisk(j * canvas_width / m_columns, i * canvas_height / m_rows, 1.5f, m_grid_brush);

	for (Wire* wire : m_wires)
		wire->draw();

	for (Gate* gate : m_level_objects)
		gate->draw();

	if (is_creating_wire && current_wire)
	{
		current_wire->draw();
	}

	m_level_menu->draw();
}

void Level::update(float dt)
{
	graphics::getMouseState(*ms);

	mx = graphics::windowToCanvasX(ms->cur_pos_x);
	my = graphics::windowToCanvasY(ms->cur_pos_y);

	handleSelection();
	wireCreation();
	handleDeletion();
	
	for (Wire* wire : m_wires)
	{
		wire->update(dt);
	}

	m_level_menu->update(dt);

	for (Gate* gate : m_level_objects)
	{
		gate->update(dt);
	}

}

const Pin* Level::getSelectedPin() const
{
	for (Gate* gate : m_level_objects)
		for (Pin* pin : gate->getAllPins())
			if (pin->isSelected())
				return pin;

	return nullptr;
}

Pin* Level::getPinAtPosition(float x, float y) const
{
	for (Gate* gate : m_level_objects)
		for (Pin* pin : gate->getAllPins())
			if (pin->contains(x, y))
				return pin;

	return nullptr;
}

Gate* Level::getGateAtPosition(float x, float y) const
{
	Gate* topmost = nullptr;
	for (Gate* gate : m_level_objects)
		if (gate->contains(x, y))
			topmost = gate;

	return topmost;
}

Gate* Level::getGateOwningPin(const Pin* pin) const
{
	if (!pin) return nullptr;

	for (Gate* gate : m_level_objects)
	{
		const std::vector<Pin*> pins = gate->getAllPins();
		for (Pin* p : pins)
		{
			if (p == pin)
				return gate;
		}
	}
	return nullptr;
}

void Level::spawnGate(Gate* gate_template)
{
	Gate* new_gate = nullptr;

	if (dynamic_cast<InputSwitch*>(gate_template))
	{
		new_gate = new InputSwitch(getCenterX(), getCenterY());
	}
	else if (dynamic_cast<OutputLED*>(gate_template))
	{
		new_gate = new OutputLED(getCenterX(), getCenterY());
	}
	else if (dynamic_cast<AndGate*>(gate_template))
	{
		new_gate = new AndGate(getCenterX(), getCenterY());
	}
	else if (dynamic_cast<OrGate*>(gate_template))
	{
		new_gate = new OrGate(getCenterX(), getCenterY());
	}
	else if (dynamic_cast<NotGate*>(gate_template))
	{
		new_gate = new NotGate(getCenterX(), getCenterY());
	}
	else if (dynamic_cast<XorGate*>(gate_template))
	{
		new_gate = new XorGate(getCenterX(), getCenterY());
	}
	else if (dynamic_cast<NandGate*>(gate_template))
	{
		new_gate = new NandGate(getCenterX(), getCenterY());
	}
	else if (dynamic_cast<NorGate*>(gate_template))
	{
		new_gate = new NorGate(getCenterX(), getCenterY());
	}
	else if (dynamic_cast<XnorGate*>(gate_template))
	{
		new_gate = new XnorGate(getCenterX(), getCenterY());
	}

	if (new_gate)
	{
		new_gate->init();
		m_level_objects.push_back(new_gate);
	}
}

void Level::handleSelection() 
{
	if (ms->button_left_pressed)
	{
		if (m_level_menu->getButton()->isPressed())
		{
			Gate* clicked_template = m_level_menu->getGateTemplateAtPosition(mx, my);
			if (clicked_template)
			{
				spawnGate(clicked_template);
			}
		}
		else
		{
			for (Gate* gate : m_level_objects)
			{
				gate->setSelected(false);
			}

			Gate* clicked_gate = getGateAtPosition(mx, my);
			if (clicked_gate)
			{
				clicked_gate->setSelected(true);
			}
		}
	}
}

void Level::wireCreation()
{
	if (ms->button_right_pressed && !ms->button_left_down)
	{
		Pin* clicked_pin = getPinAtPosition(mx, my);

		if (!is_creating_wire && clicked_pin)
		{
			// start creating a wire
			is_creating_wire = true;
			starting_pin = clicked_pin;

			current_wire = new Wire();
			current_wire->setCoords1(starting_pin->getCoordX(), starting_pin->getCoordY());
			current_wire->setCoords2(mx, my);
			current_wire->init();
		}
		else if (is_creating_wire && clicked_pin && clicked_pin != starting_pin)
		{
			// trying to complete the wire
			bool valid_connection = false;
			Pin* output_pin = nullptr;
			Pin* input_pin = nullptr;

			if (starting_pin->isOutputPin() && clicked_pin->isInputPin())
			{
				output_pin = starting_pin;
				input_pin = clicked_pin;
				valid_connection = true;
			}
			else if (starting_pin->isInputPin() && clicked_pin->isOutputPin())
			{
				output_pin = clicked_pin;
				input_pin = starting_pin;
				valid_connection = true;
			}

			if (valid_connection)
			{
				Gate* gate1 = getGateOwningPin(output_pin);
				Gate* gate2 = getGateOwningPin(input_pin);

				if (gate1 == gate2)
				{
					// if same gate then cancel 
					delete current_wire;
					current_wire = nullptr;
					starting_pin = nullptr;
					is_creating_wire = false;
					return;
				}

				//no multiple wires to the same input pin
				if (input_pin->hasInputWire())
				{
					// input pin already has a wire - cancel connection
					delete current_wire;
					current_wire = nullptr;
					starting_pin = nullptr;
					is_creating_wire = false;
					return;
				}

				current_wire->setCoords1(output_pin->getCoordX(), output_pin->getCoordY());
				current_wire->setCoords2(input_pin->getCoordX(), input_pin->getCoordY());
				current_wire->addInputPin(output_pin);
				current_wire->addOutputPin(input_pin);

				output_pin->addOutputWire(current_wire);
				input_pin->addInputWire(current_wire);

				m_wires.push_back(current_wire);

				current_wire = nullptr;
				starting_pin = nullptr;
				is_creating_wire = false;
			}
			else
			{
				// invalid connection (output->output; input->input)
				delete current_wire;
				current_wire = nullptr;
				starting_pin = nullptr;
				is_creating_wire = false;
			}
		}
		else if (is_creating_wire && !clicked_pin)
		{
			// cancel wire if clicked on empty space
			delete current_wire;
			current_wire = nullptr;
			starting_pin = nullptr;
			is_creating_wire = false;
		}
	}

	// cancel wire with left click
	if (ms->button_left_pressed && is_creating_wire)
	{
		delete current_wire;
		current_wire = nullptr;
		starting_pin = nullptr;
		is_creating_wire = false;
	}

	// update wire visual during creation
	if (is_creating_wire && current_wire)
	{
		current_wire->setCoords2(mx, my);
	}
}

void Level::handleDeletion()
{
	static bool was_pressed = false;
	bool is_pressed = graphics::getKeyState(graphics::SCANCODE_DELETE) ||
		graphics::getKeyState(graphics::SCANCODE_BACKSPACE);

	if (is_pressed && !was_pressed) {
		was_pressed = true;

		// Find selected gate
		Gate* selected_gate = nullptr;
		for (int i = 0; i < m_level_objects.size(); i++) {
			if (m_level_objects[i]->isSelected()) {
				selected_gate = m_level_objects[i];
				break;
			}
		}

		if (selected_gate != nullptr) {
			// Get all wires from this gate's pins
			std::vector<Wire*> wires_to_remove;
			std::vector<Pin*> pins = selected_gate->getAllPins();
			for (Pin* pin : pins) {
				for (Wire* wire : pin->getAllWires())
					wires_to_remove.push_back(wire);
			}

			// Disconnect these wires from ALL pins (including other gates)
			for (Wire* wire : wires_to_remove) {
				for (Gate* gate : m_level_objects) {
					for (Pin* pin : gate->getAllPins()) {
						if (pin->getInputWire() == wire)
							pin->removeInputWire();
						pin->removeOutputWire(wire);
					}
				}
			}

			// Remove wires from m_wires and delete them
			for (Wire* wire : wires_to_remove) {
				for (auto it = m_wires.begin(); it != m_wires.end(); ++it) {
					if (*it == wire) {
						delete* it;
						m_wires.erase(it);
						break;
					}
				}
			}

			// Remove gate from m_level_objects and delete it
			for (int i = 0; i < m_level_objects.size(); i++) {
				if (m_level_objects[i] == selected_gate) {
					delete m_level_objects[i];
					m_level_objects.erase(m_level_objects.begin() + i);
					break;
				}
			}
		}
	}
	else if (!is_pressed) {
		was_pressed = false;
	}
}