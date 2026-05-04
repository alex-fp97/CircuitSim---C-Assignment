#pragma once
#include "gate.h"
#include "sgg/graphics.h"
#include "pin.h"

// Output LED indicator that displays the result
// Acts as a signal sink (only input, no output)
class OutputLED : public Gate {

	bool m_input = false;
	
	Pin* m_input_pin = nullptr;

	graphics::Brush m_led_brush;
	graphics::Brush m_glow_brush;

	float pulse_phase = 0.0f;  // For pulsing animation

public:
	OutputLED();
	OutputLED(float x, float y);
	~OutputLED();

	void init() override;
	void draw() override;
	void update(float dt) override;

	// Output LED has input but no output
	void setInput() override {
		if (m_input_pin->getInputWire() == nullptr)
			m_input = false;
		else
			m_input = m_input_pin->getOutput();
	}
	void setOutput() override {}

	const bool getInput() const override { return m_input; }
	const bool getOutput() const override { return false; }  // LEDs don't output

	const std::vector<Pin*> getAllPins() const override;
};

