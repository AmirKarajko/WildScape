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

	virtual vector3df MoveOnItsRotation(IMeshSceneNode* node)
	{
		if (node)
		{
			matrix4 mat = node->getRelativeTransformation();
			vector3df in(mat[8],mat[9],mat[10]);
			in.normalize();
			return in;
		} else return vector3df(0,0,0);
	}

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

        if(eventReceiver->isKeyDown(KEY_KEY_1)) {
            map.weaponNode[0]->setVisible(true);
            map.weaponNode[1]->setVisible(false);
            map.weaponId = 0;
        }
        if(eventReceiver->isKeyDown(KEY_KEY_2)) {
            map.weaponNode[0]->setVisible(false);
            map.weaponNode[1]->setVisible(true);
            map.weaponId = 1;
        }

        if(eventReceiver->MouseState.leftButtonDown) {
            if(gameScreen->id == GameScreen::PLAY)
                if(!actionButtonPressed) {
                    switch(map.weaponId) {
                    case 0:
                        if(map.weaponNode[0]->isVisible())
                            map.weaponNode[0]->setFrameLoop(0, 200);
                        break;
                    case 1:
                        if(map.weaponNode[1]->isVisible()) {
                            map.arrowNode.push_back(smgr->addMeshSceneNode(map.longbow_arrow, 0, -1, vector3df(map.camera->getPosition().X, map.camera->getPosition().Y - 0.2, map.camera->getPosition().Z), map.camera->getRotation()));
                            map.weaponNode[1]->setFrameLoop(0, 200);
                        }
                        break;
                    default:
                        break;
                    }
                    actionButtonPressed = true;
                }
        }
        else {
            map.weaponNode[0]->setFrameLoop(0, 0);
            map.weaponNode[1]->setFrameLoop(0, 0);
            actionButtonPressed = false;
        }

        for(int i = 0; i < map.arrowNode.size(); i++) {
            if(map.arrowNode[i]) {
                map.arrowNode[i]->setPosition(map.arrowNode[i]->getPosition() + MoveOnItsRotation(map.arrowNode[i]) * 0.2);
            }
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
