#include<irrlicht.h>

using namespace irr;
using namespace core;
using namespace video;
#if defined(_MSC_VER)
#pragma comment(lib, "Irrlicht.lib")
#endif

#include "Game/GameContext.h";

int main() {
    IrrlichtDevice* device = createDevice(EDT_OPENGL, dimension2d<u32>(1024, 768), 16, false, true, false, 0);
    if (!device)
        return 1;

    IVideoDriver* driver = device->getVideoDriver();

    device->getCursorControl()->setVisible(false);

    GameContext context;
    context.setDevice(device);
    context.setDriver(driver);
    context.load();

    while (device->run()) {
        context.update();

        driver->beginScene(true, true, SColor(255, 128, 128, 128));

        context.getSceneManager()->drawAll();

        context.guienv->drawAll();

        if(context.font)
            context.font->draw(L"WildScape", rect<s32>(30, 20, 200, 60), SColor(255, 255, 255, 255));

        driver->endScene();
    }

    device->drop();

    return 0;
}
