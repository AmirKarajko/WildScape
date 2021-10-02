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

    IGUIEnvironment* guienv;

    IGUIButton* playGUIButton;
    IGUIButton* continueGUIButton;
    IGUIButton* exitGUIButton;
public:
    static const int MENU = 0, NEWGAME = 1, GAME = 2, PAUSE = 3, EXIT = 4;
    int screen_id = MENU;

    bool update = false;

    GameMenu() {

    }

    GameMenu(IrrlichtDevice* device, IVideoDriver* driver) {
        this->driver = driver;

        guienv = device->getGUIEnvironment();

        update = true;
        updateButtons(screen_id);
    }

    void deleteButtons() {
        if(playGUIButton)
            playGUIButton->remove();
        if(continueGUIButton)
            continueGUIButton->remove();
        if(exitGUIButton)
            exitGUIButton->remove();
        if(this->window)
            this->window->remove();
    }

    void updateButtons(int screen_id) {
        if(update) {
            switch(screen_id) {
            case MENU:
                deleteButtons();

                this->window = guienv->addWindow(rect<s32>(350 + 100, 250 + 100, 350 + 220, 250 + 200), false, L"WildScape");
                this->window->setVisible(true);
                this->window->getCloseButton()->setVisible(false);

                playGUIButton = guienv->addButton(rect<s32>(10, 30, 110, 55), this->window, 500, L"New Game");
                exitGUIButton = guienv->addButton(rect<s32>(10, 65, 110, 90), this->window, 502, L"Exit");
                break;
            case NEWGAME:
                deleteButtons();

                this->window = guienv->addWindow(rect<s32>(350 + 100, 250 + 100, 350 + 220, 250 + 250), false, L"WildScape");
                this->window->setVisible(false);
                this->window->getCloseButton()->setVisible(false);

                playGUIButton = guienv->addButton(rect<s32>(10, 30, 110, 55), this->window, 500, L"New Game");
                continueGUIButton = guienv->addButton(rect<s32>(10, 65, 110, 90), this->window, 501, L"Continue");
                exitGUIButton = guienv->addButton(rect<s32>(10, 100, 110, 125), this->window, 502, L"Exit");
                break;
            case GAME:
                toggleOpen();
                break;
            case PAUSE:
                toggleOpen();
                break;
            case EXIT:
                break;
            default:
                break;
            }
            update = false;
        }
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
