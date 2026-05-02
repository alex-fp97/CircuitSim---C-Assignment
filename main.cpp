#include "sgg/graphics.h"
#include "globalstate.h"
#include "level.h"

void init() { GlobalState::getInstance()->init(); }
void draw() { GlobalState::getInstance()->draw(); }
void update(float dt) { GlobalState::getInstance()->update(dt); }

int main() {

	graphics::createWindow(1600, 900, "CPP_ASSIGNMENT");

	init();
	
	graphics::setCanvasSize(GlobalState::getInstance()->getLevel()->getCanvasWidth(), GlobalState::getInstance()->getLevel()->getCanvasHeight());
	graphics::setCanvasScaleMode(graphics::CANVAS_SCALE_STRETCH);

	
	graphics::preloadBitmaps(GlobalState::getInstance()->getAssetDir());
	graphics::setFont(GlobalState::getInstance()->getFullAssetPath("arcadeclassic.ttf"));

	graphics::setDrawFunction(draw);
	graphics::setUpdateFunction(update);
	
	graphics::startMessageLoop();

	return 0;
}