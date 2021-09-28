#pragma once
#ifndef GAMECONTEXT_H
#define GAMECONTEXT_H

#include <irrlicht.h>
#include "GameEventReceiver.h"
#include "GameScreen.h"

using namespace std;

using namespace irr;
using namespace core;
using namespace scene;
using namespace video;
using namespace io;
using namespace gui;

#include "Map.h"

class GameContext {
private:
	u32 then = 0;

	IVideoDriver* driver;
	IrrlichtDevice* device;
	ISceneManager* smgr;

	GameEventReceiver* eventReceiver;

	GameScreen* gameScreen;

	Map map;

public:
    IGUIEnvironment* guienv;

    IGUIFont* font;

	IVideoDriver* getDriver() {
		return this->driver;
	}

	void setDriver(IVideoDriver* driver) {
		this->driver = driver;
	}

	IrrlichtDevice* getDevice() {
		return device;
	}

	void setDevice(IrrlichtDevice* device) {
		this->device = device;
		then = device->getTimer()->getTime();

		this->gameScreen = new GameScreen(device, driver);

		eventReceiver = new GameEventReceiver(this->gameScreen);
		device->setEventReceiver(eventReceiver);
		smgr = device->getSceneManager();

		guienv = device->getGUIEnvironment();

		device->setWindowCaption(L"WildScape");
	}

	ISceneManager* getSceneManager() {
		return this->smgr;
	}

	void load() {
	    font = device->getGUIEnvironment()->getFont("Font/font.xml");

		ILightSceneNode* light = smgr->addLightSceneNode(
			0,
			vector3df(0, 10, 0),
			SColorf(0.5f, 0.5f, 0.5f, 0.0),
			800.0f
		);

        ISceneNode* skybox = smgr->addSkyBoxSceneNode(
            driver->getTexture("Skybox/irrlicht2_up.jpg"),
            driver->getTexture("Skybox/irrlicht2_dn.jpg"),
            driver->getTexture("Skybox/irrlicht2_lf.jpg"),
            driver->getTexture("Skybox/irrlicht2_rt.jpg"),
            driver->getTexture("Skybox/irrlicht2_ft.jpg"),
            driver->getTexture("Skybox/irrlicht2_bk.jpg")
        );

		map = Map(this->smgr, this->driver, 0);
	}

	bool escapeButtonPressed = false;
	bool jumpButtonPressed = false;
	bool actionButtonPressed = false;

	void update() {
		const u32 now = device->getTimer()->getTime();
		const f32 frameDeltaTime = (f32)(now - then) / 1000.f;
		then = now;

		if(eventReceiver->isKeyDown(KEY_ESCAPE)) {
            if(!escapeButtonPressed) {
                if(gameScreen->id == GameScreen::PLAY) {
                    game(GameScreen::PAUSE);
                }
                else {
                    game(GameScreen::PLAY);
                }
                escapeButtonPressed = true;
            }
		}
		else {
            escapeButtonPressed = false;
        }

        if(eventReceiver->isKeyDown(KEY_SPACE)) {
            if(!jumpButtonPressed) {
                if(!map.cameraCollision->isFalling())
                    if(map.cameraCollision->collisionOccurred()) {
                        map.cameraCollision->jump((0.75f));
                    }
                jumpButtonPressed = true;
            }
        }
        else {
            jumpButtonPressed = false;
        }

        if(eventReceiver->MouseState.leftButtonDown) {
            if(gameScreen->id == GameScreen::PLAY)
                if(!actionButtonPressed) {
                    map.axeNode->setFrameLoop(0, 200);
                    actionButtonPressed = true;
                }
        }
        else {
            map.axeNode->setFrameLoop(0, 0);
            actionButtonPressed = false;
        }

        if(gameScreen->playButton) {
            game(GameScreen::PLAY);
            gameScreen->close();
            gameScreen->playButton = false;
        }
        if(gameScreen->exitButton) {
            device->closeDevice();
            gameScreen->exitButton = false;
        }
	}

	void game(int screen) {
	    gameScreen->id = screen;
        switch(screen) {
        case GameScreen::PLAY:
            device->getCursorControl()->setVisible(false);
            map.camera->setInputReceiverEnabled(true);
            gameScreen->close();
            break;
        case GameScreen::PAUSE:
            map.camera->setInputReceiverEnabled(false);
            device->getCursorControl()->setVisible(true);
            gameScreen->open();
            break;
        case GameScreen::EXIT:
            break;
        default:
            break;
        }
	}
};

#endif
