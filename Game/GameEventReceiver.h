#pragma once
#ifndef MYEVENTRECEIVER_H
#define MYEVENTRECEIVER_H

#include <irrlicht.h>

#include "GameScreen.h"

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

		/*if (event.EventType == EET_KEY_INPUT_EVENT
			&& event.KeyInput.Key == KEY_F10
			&& !event.KeyInput.PressedDown) {
			gameScreen->toggleOpen();
		}*/

		if (event.EventType == EET_GUI_EVENT) {
			if (event.GUIEvent.EventType == EGET_BUTTON_CLICKED) {
				s32 id = event.GUIEvent.Caller->getID();
				switch (id) {
				case 500:
				    gameScreen->playButton = true;
					return true;
				case 501:
				    gameScreen->exitButton = true;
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

	GameEventReceiver(GameScreen* gameScreen) {
		this->gameScreen = gameScreen;

		for (u32 i = 0; i < KEY_KEY_CODES_COUNT; i++) {
			KeyIsDown[i] = false;
		}
	}

private:
	GameScreen* gameScreen;
	bool KeyIsDown[KEY_KEY_CODES_COUNT];
};

#endif
