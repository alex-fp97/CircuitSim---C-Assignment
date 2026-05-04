#pragma once
#include "gate.h"
#include "sgg/graphics.h"
#include "pin.h"

class NandGate : public Gate {

	bool m_input = false;
	bool m_output = false;

	Pin* m_input_pin1 = nullptr;
	Pin* m_input_pin2 = nullptr;
	Pin* m_output_pin = nullptr;

public:
	NandGate();
	NandGate(float x, float y);
	~NandGate();

	void init() override;
	void draw() override;
	void update(float dt) override;

	void setInput() override 
	{
		if (m_input_pin1->getInputWire() == nullptr && m_input_pin2->getInputWire() == nullptr)
			m_input = false;
		else
			m_input = m_input_pin1->getOutput() && m_input_pin2->getOutput(); 
	}
	void setOutput() override { m_output = !m_input; m_output_pin->setInput(m_output); }

	const bool getInput() const override { return m_input; }
	const bool getOutput() const override { return m_output; }

	const std::vector<Pin*> getAllPins() const override;
};

