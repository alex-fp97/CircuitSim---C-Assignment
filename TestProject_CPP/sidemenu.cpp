#include "sidemenu.h"
#include "globalstate.h"
#include "util.h"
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

SideMenu::SideMenu() 
	: m_state(GlobalState::getInstance()), m_pos_x(0), m_pos_y(0){}

SideMenu::~SideMenu() { 
	for (auto menu_object : m_menu_objects) delete menu_object; 

	if (m_menu_button) delete m_menu_button;
}

void SideMenu::init()
{
	SETCOLOR(m_panel_brush.fill_color, 0.8f, 0.8f, 0.8f);
	SETCOLOR(m_panel_brush.outline_color, 1.0f, 1.0f, 1.0f);
	m_panel_brush.fill_opacity = 1.0f;
	m_panel_brush.outline_opacity = 1.0f;

	m_menu_button = new MenuButton;
	m_menu_button->init();

	
	float start_y = 80.0f;
	float spacing = 95.0f;
	float menu_center_x = getCenterX();

	
	m_menu_objects.push_back(new InputSwitch(menu_center_x, start_y + spacing * 0));
	m_menu_objects.push_back(new OutputLED(menu_center_x, start_y + spacing * 1));
	
	
	m_menu_objects.push_back(new AndGate(menu_center_x, start_y + spacing * 2));
	m_menu_objects.push_back(new OrGate(menu_center_x, start_y + spacing * 3));
	m_menu_objects.push_back(new NotGate(menu_center_x, start_y + spacing * 4));
	m_menu_objects.push_back(new XorGate(menu_center_x, start_y + spacing * 5));
	m_menu_objects.push_back(new NandGate(menu_center_x, start_y + spacing * 6));
	m_menu_objects.push_back(new NorGate(menu_center_x, start_y + spacing * 7));
	m_menu_objects.push_back(new XnorGate(menu_center_x, start_y + spacing * 8));

	for (auto gate : m_menu_objects) {
		gate->init();
	}
}

void SideMenu::draw()
{
	graphics::drawRect(getCenterX(), getCenterY(), m_size_x, m_size_y, m_panel_brush);
	
	
	for (auto gate : m_menu_objects) {
		gate->draw();
	}

	m_menu_button->draw();
}

void SideMenu::update(float dt) 
{
	m_menu_button->update(dt);
	setCoordX(m_size_x * m_menu_button->isPressed());

	// Update gate positions to follow menu
	float start_y = 80.0f;
	float spacing = 95.0f;
	float menu_center_x = getCenterX();

	for (size_t i = 0; i < m_menu_objects.size(); i++) {
		m_menu_objects[i]->setCoords(menu_center_x, start_y + spacing * i);
		m_menu_objects[i]->update(dt);
	}
}

Gate* SideMenu::getGateTemplateAtPosition(float x, float y) const
{
	for (Gate* gate : m_menu_objects) {
		if (gate->contains(x, y)) {
			return gate;
		}
	}
	return nullptr;
}