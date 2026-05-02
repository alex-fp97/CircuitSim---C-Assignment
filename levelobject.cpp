#include "levelobject.h"
#include "globalstate.h"
#include "util.h"

LevelObject::LevelObject() : m_id(next_id++), m_state(GlobalState::getInstance()) {}

LevelObject::LevelObject(float x, float y) : m_id(next_id++), m_pos_x(x), m_pos_y(y), m_state(GlobalState::getInstance()) {}

LevelObject::~LevelObject() {}

void LevelObject::init()
{
    SETCOLOR(m_highlight_brush.fill_color, 0.0f, 0.0f, 0.5f);
    SETCOLOR(m_highlight_brush.outline_color, 0.0f, 0.0f, 0.5f);
    m_highlight_brush.fill_opacity = 0.3f;
    m_highlight_brush.outline_opacity = 0.8f;
}

void LevelObject::draw() {}

//update logic common for all level objects
void LevelObject::update(float dt)
{
    //mouse position from level 
    setMouseXY(m_state->getInstance()->getLevel()->getMouseX(), m_state->getInstance()->getLevel()->getMouseY());

    //highlighting 
    setHighlighted(contains(getMouseX(), getMouseY()));

   
}

int LevelObject::next_id = 1;