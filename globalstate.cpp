#include "globalstate.h"
#include "util.h"

GlobalState::~GlobalState()
{
    if (m_current_level) delete m_current_level;
}

void GlobalState::init()
{
    m_current_level = new Level;
    m_current_level->init();
}

void GlobalState::draw()
{
    m_current_level->draw();
}

void GlobalState::update(float dt)
{
    if (dt > 500) return;

    m_current_level->update(dt);
}

GlobalState* GlobalState::getInstance()
{
    if (m_unique_instance == nullptr)
        m_unique_instance = new GlobalState();

    return m_unique_instance;
}

GlobalState* GlobalState::m_unique_instance = nullptr;

std::string GlobalState::getAssetDir() { return m_asset_path; }
std::string GlobalState::getFullAssetPath(const std::string& asset) { return m_asset_path + asset; }
