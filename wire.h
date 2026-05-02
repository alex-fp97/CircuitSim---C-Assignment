#pragma once
#include "levelobject.h"
#include "sgg/graphics.h"
#include "pin.h"

class Wire {

	graphics::Brush m_wire_brush;

	class GlobalState* m_state;

	int m_id = 0;
	static int next_id;

	float m_pos_x1 = 0;
	float m_pos_y1 = 0;
	float m_pos_x2 = 0;
	float m_pos_y2 = 0;

	bool m_input = false;
	bool m_output = false;

	class Pin* m_input_pin = nullptr;
	class Pin* m_output_pin = nullptr;

public:
	Wire();
	Wire(float x1, float y1, float x2, float y2);
	~Wire();

	void init();
	void draw();
	void update(float dt);

	void addInputPin(Pin* pin);
	void addOutputPin(Pin* pin);
	void setCoordX1(float x) { m_pos_x1 = x; }
	void setCoordY1(float y) { m_pos_y1 = y; }
	void setCoordX2(float x) { m_pos_x2 = x; }
	void setCoordY2(float y) { m_pos_y2 = y; }
	void setCoords1(float x, float y) { m_pos_x1 = x; m_pos_y1 = y; }
	void setCoords2(float x, float y) { m_pos_x2 = x; m_pos_y2 = y; }
	void setInput(bool in) { m_input = in; }
	void setInput();
	void setOutput() { m_output = m_input; }

	const float getCoordX1() const { return m_pos_x1; }
	const float getCoordY1() const { return m_pos_y1; }
	const float getCoordX2() const { return m_pos_x2; }
	const float getCoordY2() const { return m_pos_y2; }
	const bool getInput() const { return m_input; }
	const bool getOutput() const { return m_output; }
	const std::vector<Pin*> getAllPins()
	{
		std::vector<Pin*> allPins;
		allPins.push_back(m_input_pin);
		allPins.push_back(m_output_pin);

		return allPins;
	}
};