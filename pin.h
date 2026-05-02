#pragma once
#include "sgg/graphics.h"
#include "levelobject.h"
#include "wire.h"

class Pin : public LevelObject {

	graphics::Brush m_pin_brush;

	float m_size = 4.0f;

	float mx = 0;
	float my = 0;

	bool m_input = false;
	bool m_output = false;

	class Wire* input_wire = nullptr;
	std::vector<Wire*> m_output_wires;

	bool is_input_pin = false;
	bool is_output_pin = !is_input_pin;

public:
	Pin();
	Pin(float x, float y);
	~Pin();

	void init() override;
	void draw() override;
	void update(float dt) override;

	void setOutput() { m_output = m_input; }
	void setOutput(bool value);
	void setInput(bool in) { m_input = in; }
	void setInput();
	void makeInputPin(bool s) { is_input_pin = s; is_output_pin = !s; }
	void addInputWire(Wire* wire) { input_wire = wire; }
	void addOutputWire(Wire* wire) { m_output_wires.push_back(wire); }

	bool hasInputWire() const { return input_wire != nullptr; }
	bool hasOutputWire() const { return m_output_wires.empty(); }

	Wire* getInputWire() const { return input_wire; }
	const std::vector<Wire*> getOutputWire() const { return m_output_wires; }

	void removeInputWire() { input_wire = nullptr; }
	
	void removeOutputWire(Wire* wire) {
		for (auto it = m_output_wires.begin(); it != m_output_wires.end(); ++it) {
			if (*it == wire) {
				m_output_wires.erase(it);
				return;
			}
		}
	}

	const bool isInputPin() const { return is_input_pin; }
	const bool isOutputPin() const { return is_output_pin; }
	const bool getOutput() const { return m_output; }
	const bool getInput() const { return m_input; }
	const float getSize() const { return m_size; }

	const bool contains(float x, float y) const override;

	std::vector<Wire*> getAllWires();
};