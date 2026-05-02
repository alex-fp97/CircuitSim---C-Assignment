#pragma once
#include "gate.h"
#include "sgg/graphics.h"
#include "pin.h"

class InputSwitch : public Gate
{

	bool m_active = false;

	Pin *m_output_pin = nullptr;

	graphics::Brush m_switch_brush;
	graphics::Brush m_light_brush;

	float flash_timer = 0.0f;

public:
	InputSwitch();
	InputSwitch(float x, float y);
	InputSwitch(float x, float y, bool initial_state);
	~InputSwitch();

	void init() override;
	void draw() override;
	void update(float dt) override;

	void toggle() { m_active = !m_active; }
	void setState(bool state) { m_active = state; }

	void setInput() override {}
	void setOutput() override { m_output_pin->setInput(m_active); }

	const bool getInput() const override { return m_active; }
	const bool getOutput() const override { return m_active; }

	const std::vector<Pin *> getAllPins() const override;
};
