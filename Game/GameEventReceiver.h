#pragma once
#ifndef MYEVENTRECEIVER_H
#define MYEVENTRECEIVER_H

#include <irrlicht.h>

#include "GameMenu.h"

using namespace irr;
using namespace core;

class GameEventReceiver : public IEventReceiver {
public:
    struct SMouseState {
        position2di Position;
        bool leftButtonDown;

        SMouseState() : leftButtonDown(false) { }
    } MouseState;

	virtual bool OnEvent(const SEvent& event) {
		if (event.EventType == EET_KEY_INPUT_EVENT) {
			KeyIsDown[event.KeyInput.Key] = event.KeyInput.PressedDown;
		}

		if (event.EventType == EET_GUI_EVENT) {
			if (event.GUIEvent.EventType == EGET_BUTTON_CLICKED) {
				s32 id = event.GUIEvent.Caller->getID();
				switch (id) {
				case 500:
				    gameMenu->update = true;
				    gameMenu->screen_id = GameMenu::NEWGAME;
					return true;
                case 501:
				    gameMenu->update = true;
				    gameMenu->screen_id = GameMenu::GAME;
					return true;
				case 502:
				    gameMenu->update = true;
				    switch(gameMenu->screen_id) {
                    case GameMenu::PAUSE:
                        gameMenu->screen_id = GameMenu::MENU;
                        break;
                    case GameMenu::MENU:
                        gameMenu->screen_id = GameMenu::EXIT;
                        break;
				    }
					return true;
				default:
					break;
				}
			}
		}

		if(event.EventType == EET_MOUSE_INPUT_EVENT) {
            switch(event.MouseInput.Event) {
            case EMIE_LMOUSE_PRESSED_DOWN:
                MouseState.leftButtonDown = true;
                break;
            case EMIE_LMOUSE_LEFT_UP:
                MouseState.leftButtonDown = false;
                break;
            case EMIE_MOUSE_MOVED:
                MouseState.Position.X = event.MouseInput.X;
                MouseState.Position.Y = event.MouseInput.Y;
                break;
            default:
                break;
            }
		}

		return false;
	}

	const SMouseState & GetMouseState(void) const {
        return MouseState;
	}

	virtual bool isKeyDown(EKEY_CODE keyCode) const {
		return KeyIsDown[keyCode];
	}

	GameEventReceiver(GameMenu* gameMenu) {
		this->gameMenu = gameMenu;

		for (u32 i = 0; i < KEY_KEY_CODES_COUNT; i++) {
			KeyIsDown[i] = false;
		}
	}

private:
	GameMenu* gameMenu;
	bool KeyIsDown[KEY_KEY_CODES_COUNT];
};

#endif
