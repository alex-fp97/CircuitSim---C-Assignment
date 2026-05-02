#include "outputled.h"
#include "globalstate.h"
#include "util.h"
#include <cmath>

OutputLED::OutputLED() : Gate(), m_input_pin(new Pin) {}

OutputLED::OutputLED(float x, float y) : Gate(x, y, 80, 80), m_input_pin(new Pin) {}

OutputLED::~OutputLED()
{
	if (m_input_pin) delete m_input_pin;
}

void OutputLED::init()
{
	Gate::init();

	// LED body brush (dark gray circle background)
	SETCOLOR(m_led_brush.fill_color, 0.15f, 0.15f, 0.15f);
	SETCOLOR(m_led_brush.outline_color, 0.0f, 0.0f, 0.0f);
	m_led_brush.fill_opacity = 1.0f;
	m_led_brush.outline_opacity = 1.0f;
	m_led_brush.outline_width = 3.0f;

	// Glow effect brush
	m_glow_brush.outline_opacity = 0.0f;

	// Initialize input pin (centered on left side)
	m_input_pin->setCoords(getCoordX() - getWidth() * 0.5f, getCoordY());
	m_input_pin->init();
	m_input_pin->makeInputPin(true);
}

void OutputLED::draw()
{
	// Draw base appearance (highlight when hovered/selected)
	if (isHighlighted()) {
		graphics::drawDisk(getCoordX(), getCoordY(), getWidth() * 0.4f, m_highlight_brush);
	}

	if (isSelected()) {
		if (isHighlighted()) m_highlight_brush.fill_opacity = 0.15f;
		graphics::drawDisk(getCoordX(), getCoordY(), getWidth() * 0.4f, m_highlight_brush);
	}

	// Draw LED body (dark circle)
	graphics::drawDisk(getCoordX(), getCoordY(), getWidth() * 0.4f, m_led_brush);

	// Draw LED state with visual effects
	if (m_input) {
		// ON state - bright red glowing LED with pulsing effect
		float pulse = 0.85f + 0.15f * sin(pulse_phase);
		
		// Outer glow layers (gradient effect)
		SETCOLOR(m_glow_brush.fill_color, 1.0f, 0.0f, 0.0f);
		m_glow_brush.fill_opacity = 0.15f * pulse;
		graphics::drawDisk(getCoordX(), getCoordY(), 35.0f, m_glow_brush);
		
		m_glow_brush.fill_opacity = 0.3f * pulse;
		graphics::drawDisk(getCoordX(), getCoordY(), 28.0f, m_glow_brush);
		
		// Inner bright LED
		SETCOLOR(m_glow_brush.fill_color, 1.0f, 0.2f, 0.0f);
		m_glow_brush.fill_opacity = pulse;
		graphics::drawDisk(getCoordX(), getCoordY(), 22.0f, m_glow_brush);
		
		// Highlight spot (makes it look glossy)
		SETCOLOR(m_glow_brush.fill_color, 1.0f, 0.8f, 0.6f);
		m_glow_brush.fill_opacity = 0.8f * pulse;
		graphics::drawDisk(getCoordX() - 5, getCoordY() - 5, 8.0f, m_glow_brush);
	}
	else {
		// OFF state - very dark LED
		SETCOLOR(m_glow_brush.fill_color, 0.2f, 0.0f, 0.0f);
		m_glow_brush.fill_opacity = 0.5f;
		graphics::drawDisk(getCoordX(), getCoordY(), 22.0f, m_glow_brush);
	}

	// Draw label "LED"
	graphics::Brush text_brush;
	SETCOLOR(text_brush.fill_color, 0.7f, 0.7f, 0.7f);
	text_brush.fill_opacity = 1.0f;
	graphics::drawText(getCoordX() - 20, getCoordY() + 45, 14, "LED", text_brush);

	// Draw input pin
	m_input_pin->draw();
}

void OutputLED::update(float dt)
{
	Gate::update(dt);

	setInput();

	// Update pulsing animation when LED is ON
	if (m_input) {
		pulse_phase += dt * 0.005f;  // Slow pulsing effect
	}

	// Update input pin position
	m_input_pin->setCoords(getCoordX() - getWidth() * 0.4f - m_input_pin->getSize(), getCoordY());
	m_input_pin->update(dt);
}

const std::vector<Pin*> OutputLED::getAllPins() const
{
	std::vector<Pin*> all_pins;
	all_pins.push_back(m_input_pin);
	return all_pins;
}

