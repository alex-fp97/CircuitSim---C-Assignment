#pragma once
#include "sgg/graphics.h"
#include "pin.h"
#include "globalstate.h"
#include "levelobject.h"
#include <vector>

class Gate : public LevelObject{

	float m_width = 0;
	float m_height = 0;

protected:

	graphics::Brush m_gate_brush;

public:
	Gate();
	Gate(float x, float y, float w, float h);

	void init() { LevelObject::init(); }
	virtual void draw();
	virtual void update(float dt);

	virtual void setInput() = 0;
	virtual void setOutput() = 0;

	const float getWidth() const { return m_width; }
	const float getHeight() const { return m_height; }

	virtual const bool getInput() const = 0;
	virtual const bool getOutput() const = 0;

	virtual const std::vector<Pin*> getAllPins() const = 0;

	const bool contains(float x, float y) const override;
};