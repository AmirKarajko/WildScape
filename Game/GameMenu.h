#ifndef GAMESCREEN_H
#define GAMESCREEN_H

#include<irrlicht.h>

using namespace irr;
using namespace core;
using namespace scene;
using namespace video;
using namespace io;
using namespace gui;

class GameMenu {
private:
    IVideoDriver* driver;

    IGUIWindow* window;

public:
    static const int PLAY = 0, PAUSE = 1, EXIT = 2;
    int screen_id = PLAY;

    bool playButton = false;
    bool exitButton = false;

    GameMenu() {

    }

    GameMenu(IrrlichtDevice* device, IVideoDriver* driver) {
        this->driver = driver;

        IGUIEnvironment* guienv = device->getGUIEnvironment();

        this->window = guienv->addWindow(rect<s32>(350 + 100, 250 + 100, 350 + 220, 250 + 200), false, L"WildScape");
        this->window->setVisible(false);

        guienv->addButton(rect<s32>(10, 30, 110, 55), this->window, 500, L"Play");
        guienv->addButton(rect<s32>(10, 65, 110, 90), this->window, 501, L"Exit");

        this->window->getCloseButton()->setVisible(false);
    }

    bool isOpen() {
        return this->window->isVisible();
    }

    void open() {
        if(this->window) {
            this->window->setVisible(true);
        }
    }

    void close() {
        if(this->window) {
            this->window->setVisible(false);
        }
    }

    void toggleOpen() {
        if(!this->window) {
            return;
        }

        if(this->window->isVisible()) {
            close();
        }
        else {
            open();
        }
    }
};

#endif
