#pragma once
#ifndef GAMECONTEXT_H
#define GAMECONTEXT_H

#include <irrlicht.h>
#include "GameEventReceiver.h"
#include "GameMenu.h"
#include "Map.h"
#include "Hud.h"

using namespace std;

using namespace irr;
using namespace core;
using namespace scene;
using namespace video;
using namespace io;
using namespace gui;

class GameContext {
private:
	u32 then = 0;

	IVideoDriver* driver;
	IrrlichtDevice* device;
	ISceneManager* smgr;

	GameEventReceiver* eventReceiver;

	GameMenu* gameMenu;

	Map map;

public:
    IGUIEnvironment* guienv;

    IGUIFont* font;

    vector<Hud> gameHud;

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

		this->gameMenu = new GameMenu(device, driver);

		eventReceiver = new GameEventReceiver(this->gameMenu);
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
	}

	void clearGame() {
	    for(int i = 0; i < gameHud.size(); i++)
            gameHud[i].image->remove();
        gameHud.clear();

        smgr->clear();
        smgr->getMeshCache()->clear();
        smgr->getVideoDriver()->removeAllTextures();

        map.computerplayers.clear();
        map.objects.clear();
        map.weapons.clear();
        map.arrowbolts.clear();
	}

	void update() {
		const u32 now = device->getTimer()->getTime();
		const f32 frameDeltaTime = (f32)(now - then) / 1000.f;
		then = now;

        if(gameMenu->update) {
            gameMenu->updateButtons(gameMenu->screen_id);
            switch(gameMenu->screen_id) {
            case GameMenu::NEWGAME:
                device->getCursorControl()->setVisible(false);

                clearGame();

                map = Map(this->smgr, this->driver, 0);
                map.player.camera->setInputReceiverEnabled(true);

                gameMenu->screen_id = GameMenu::GAME;
                break;
            case GameMenu::GAME:
                device->getCursorControl()->setVisible(false);
                map.player.camera->setInputReceiverEnabled(true);
                break;
            case GameMenu::PAUSE:
                device->getCursorControl()->setVisible(true);
                if(map.player.camera != NULL)
                    map.player.camera->setInputReceiverEnabled(false);
                break;
            case GameMenu::MENU:
                clearGame();
                break;
            case GameMenu::EXIT:
                device->closeDevice();
                break;
            default:
                break;
            }
		}
		else {
		    if(gameMenu->screen_id == GameMenu::GAME || gameMenu->screen_id == GameMenu::PAUSE) {
                // Show/Hide Menu
                if(eventReceiver->isKeyDown(KEY_ESCAPE)) {
                    if(!escapeButtonPressed) {
                        gameMenu->update = true;
                        switch(gameMenu->screen_id) {
                        case GameMenu::PAUSE:
                            gameMenu->screen_id = GameMenu::GAME;
                            break;
                        case GameMenu::GAME:
                            gameMenu->screen_id = GameMenu::PAUSE;
                            break;
                        default:
                            break;
                        }
                        escapeButtonPressed = true;
                    }
                }
                else {
                    escapeButtonPressed = false;
                }
		    }

            if(gameMenu->screen_id == GameMenu::GAME) {
                // Switch Weapon
                if(eventReceiver->isKeyDown(KEY_KEY_1)) {
                    map.weapons[0].node->setVisible(false);
                    map.weapons[1].node->setVisible(false);
                    map.weaponId = 0;

                    for(int i = 0; i < gameHud.size(); i++)
                        gameHud[i].image->remove();
                    gameHud.clear();
                }

                if(eventReceiver->isKeyDown(KEY_KEY_2)) {
                    map.weapons[0].node->setVisible(true);
                    map.weapons[1].node->setVisible(false);
                    map.weaponId = 1;

                    for(int i = 0; i < gameHud.size(); i++)
                        gameHud[i].image->remove();
                    gameHud.clear();

                    gameHud.push_back(Hud(guienv, driver->getTexture("Models/Hud/axe.png"), position2d<s32>(25, 480)));
                }
                if(eventReceiver->isKeyDown(KEY_KEY_3)) {
                    map.weapons[0].node->setVisible(false);
                    map.weapons[1].node->setVisible(true);
                    map.weaponId = 2;

                    for(int i = 0; i < gameHud.size(); i++)
                        gameHud[i].image->remove();
                    gameHud.clear();

                    gameHud.push_back(Hud(guienv, driver->getTexture("Models/Hud/longbow.png"), position2d<s32>(25, 480)));
                }

                // Action on Left Click
                if(eventReceiver->MouseState.leftButtonDown) {
                    if(!actionButtonPressed) {
                        switch(map.weaponId) {
                        case 1:
                            if(map.weapons[0].node->isVisible()) {
                                map.weapons[0].node->setFrameLoop(0, 200);
                                for(int i = 0; i < map.objects.size(); i++) {
                                    if(map.objects[i].id == GameObject::TREE) {
                                        if(map.objects[i].PlayerCollision(map.player)) {
                                            map.objects[i].health = 0;
                                        }
                                    }
                                }
                                for(int j = 0; j < map.computerplayers.size(); j++) {
                                    if(map.computerplayers[j].PlayerCollision(map.player)) {
                                        map.computerplayers[j].health--;
                                    }
                                }
                            }
                            break;
                        case 2:
                            if(map.weapons[1].node->isVisible()) {
                                map.arrowbolts.push_back(ArrowBolt(this->smgr, smgr->addMeshSceneNode(map.longbow_arrowbolt, 0, -1, vector3df(map.player.camera->getPosition().X, map.player.camera->getPosition().Y - 0.2, map.player.camera->getPosition().Z), map.player.camera->getRotation()), map.world));
                                map.arrowbolts[map.arrowbolts.size() - 1].node->setMaterialFlag(EMF_LIGHTING, false);
                                map.arrowbolts[map.arrowbolts.size() - 1].node->setMaterialTexture(0, driver->getTexture("Models/Axe/axe.png"));

                                map.weapons[1].node->setFrameLoop(0, 200);
                            }
                            break;
                        default:
                            break;
                        }
                        actionButtonPressed = true;
                    }
                }
                else {
                    map.weapons[0].node->setFrameLoop(0, 0);
                    map.weapons[1].node->setFrameLoop(0, 0);
                    actionButtonPressed = false;
                }

                // Update Arrow Bolts
                for(int i = 0; i < map.arrowbolts.size(); i++) {
                    if(map.arrowbolts[i].node) {
                        if(!map.arrowbolts[i].remove) {
                            map.arrowbolts[i].update();

                            for(int j = 0; j < map.computerplayers.size(); j++) {
                                if(map.computerplayers[j].ArrowBoltCollision(map.arrowbolts[i])) {
                                    map.computerplayers[j].health--;
                                    map.arrowbolts[i].remove = true;
                                }
                            }
                        }
                        else {
                            if(map.arrowbolts[i].removeCounter < 150) {
                                map.arrowbolts[i].removeCounter++;
                            }
                            else {
                                map.arrowbolts[i].node->remove();
                                map.arrowbolts.erase(map.arrowbolts.begin() + i);
                            }
                        }
                    }
                }

                // Update Objects
                for(int i = 0; i < map.objects.size(); i++) {
                    if(map.objects[i].remove) {
                        map.world->removeTriangleSelector(map.objects[i].collision);
                        map.objects[i].node->remove();
                        map.objects.erase(map.objects.begin() + i);
                    }
                    else {
                        map.objects[i].update();
                    }
                }

                // Update Computer Players
                for(int i = 0; i < map.computerplayers.size(); i++) {
                    if(map.computerplayers[i].remove) {
                        map.computerplayers[i].node->remove();
                        map.computerplayers.erase(map.computerplayers.begin() + i);
                    }
                    else {
                        map.computerplayers[i].update();
                    }
                }

                // Jump
                if(eventReceiver->isKeyDown(KEY_SPACE)) {
                    if(!jumpButtonPressed) {
                        if(!map.player.cameraCollision->isFalling())
                            if(map.player.cameraCollision->collisionOccurred()) {
                                map.player.cameraCollision->jump((0.75f));
                            }
                        jumpButtonPressed = true;
                    }
                }
                else {
                    jumpButtonPressed = false;
                }
            }
		}
	}
};

#endif
