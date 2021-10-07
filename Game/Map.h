#ifndef MAP_H
#define MAP_H

using namespace std;

using namespace irr;
using namespace core;
using namespace scene;
using namespace video;
using namespace io;
using namespace gui;

#include <vector>
#include "ArrowBolt.h"
#include "Weapon.h"
#include "Player.h"
#include "ComputerPlayer.h"
#include "GameObject.h"

#include <time.h>

class Map {
private:
    IVideoDriver* driver;

    ICameraSceneNode* getCamera() {
		return this->player.camera;
	}

    ISceneManager* smgr;

    IMesh* tree;
    IMesh* ground;
    IMesh* stone;
    IMesh* grass;
    IMesh* hill;

    IAnimatedMesh* horse;

    int id;

    void setupCamera() {
        SKeyMap keyMap[10];
        keyMap[0].Action = EKA_MOVE_FORWARD;
        keyMap[0].KeyCode = KEY_UP;
        keyMap[1].Action = EKA_MOVE_FORWARD;
        keyMap[1].KeyCode = KEY_KEY_W;

        keyMap[2].Action = EKA_MOVE_BACKWARD;
        keyMap[2].KeyCode = KEY_DOWN;
        keyMap[3].Action = EKA_MOVE_BACKWARD;
        keyMap[3].KeyCode = KEY_KEY_S;

        keyMap[4].Action = EKA_STRAFE_LEFT;
        keyMap[4].KeyCode = KEY_LEFT;
        keyMap[5].Action = EKA_STRAFE_LEFT;
        keyMap[5].KeyCode = KEY_KEY_A;

        keyMap[6].Action = EKA_STRAFE_RIGHT;
        keyMap[6].KeyCode = KEY_RIGHT;
        keyMap[7].Action = EKA_STRAFE_RIGHT;
        keyMap[7].KeyCode = KEY_KEY_D;

        //keyMap[8].Action = EKA_JUMP_UP;
        //keyMap[8].KeyCode = KEY_SPACE;

        //keyMap[9].Action = EKA_CROUCH;
        //keyMap[9].KeyCode = KEY_KEY_C;

        player = Player(this->smgr, smgr->addCameraSceneNodeFPS(0, 100.0f, 0.01f, -1, keyMap, 10, false, 0.6f));
        player.camera->setPosition(vector3df(0, 10, 5));
		player.camera->setNearValue(1.0f);
		player.camera->setFarValue(40.0f);
    }

    void load(int id) {
        ISceneNode* skybox = smgr->addSkyBoxSceneNode(
            driver->getTexture("Skybox/irrlicht2_up.jpg"),
            driver->getTexture("Skybox/irrlicht2_dn.jpg"),
            driver->getTexture("Skybox/irrlicht2_lf.jpg"),
            driver->getTexture("Skybox/irrlicht2_rt.jpg"),
            driver->getTexture("Skybox/irrlicht2_ft.jpg"),
            driver->getTexture("Skybox/irrlicht2_bk.jpg")
        );

        world = smgr->createMetaTriangleSelector();

        setupCamera();

        // Objects
        tree = smgr->getMesh("Models/Tree/tree.obj");
        ground = smgr->getMesh("Models/Ground/ground.obj");
        stone = smgr->getMesh("Models/Stone/stone.obj");
        grass = smgr->getMesh("Models/Grass/grass.obj");
        hill = smgr->getMesh("Models/Hill/hill.obj");

        // Computer Players
        horse = smgr->getMesh("Models/Horse/horse.md2");

        // Weapons
        axe = smgr->getMesh("Models/Axe/axe.md2");
        longbow = smgr->getMesh("Models/Longbow/longbow.md2");
        longbow_arrowbolt = smgr->getMesh("Models/Longbow/longbow_arrow.obj");

        switch(id) {
        case 0:
            for(int x = 0; x < 40; x++) {
                for(int y = 0; y < 40; y++) {
                    objects.push_back(GameObject(this->smgr, GameObject::GRASS, smgr->addMeshSceneNode(grass, 0, -1, vector3df(0 + (x * 2), 0, 0 + (y * 2)), vector3df(0, rand() % 360, 0))));
                }
            }

            for(int x = 0; x < 20; x++) {
                for(int y = 0; y < 20; y++) {
                    objects.push_back(GameObject(this->smgr, GameObject::TREE, smgr->addMeshSceneNode(tree, 0, -1, vector3df(0 + (x * 10), 0, 0 + (y * 10)), vector3df(0, rand() % 360, 0))));
                }
            }
            for(int x = 0; x < 20; x++) {
                for(int y = 0; y < 20; y++) {
                    objects.push_back(GameObject(this->smgr, GameObject::GROUND, smgr->addMeshSceneNode(ground, 0, -1, vector3df(0 + (x * 10), 0, 0 + (y * 10)), vector3df(0, 0, 0))));
                }
            }
            for(int x = 0; x < 18; x++) {
                for(int y = 0; y < 18; y++) {
                    objects.push_back(GameObject(this->smgr, GameObject::STONE, smgr->addMeshSceneNode(stone, 0, -1, vector3df(5 + (x * 10), 0, 5 + (y * 10)), vector3df(0, 0, 0))));
                }
            }
            objects.push_back(GameObject(this->smgr, GameObject::HILL, smgr->addMeshSceneNode(hill, 0, -1, vector3df(-35, 0, 15), vector3df(0, 0, 0))));
            objects.push_back(GameObject(this->smgr, GameObject::HILL, smgr->addMeshSceneNode(hill, 0, -1, vector3df(-35, 0, 75), vector3df(0, 0, 0))));

            for(int x = 0; x < 5; x++) {
                computerplayers.push_back(ComputerPlayer(this->smgr, smgr->addAnimatedMeshSceneNode(horse, 0, -1, vector3df(0, 0, 5 + (x * 10)), vector3df(0, rand() % 360, 0))));
                computerplayers[x].node->setMaterialFlag(EMF_LIGHTING, false);
                computerplayers[x].node->setMaterialTexture(0, driver->getTexture("Models/Horse/horse.png"));
            }

            break;
        case 1:
            for(int x = 0; x < 2; x++) {
                for(int y = 0; y < 2; y++) {
                    objects.push_back(GameObject(this->smgr, GameObject::GROUND, smgr->addMeshSceneNode(ground, 0, -1, vector3df(0 + (x * 10), 0, 0 + (y * 10)), vector3df(0, 0, 0))));
                }
            }
            objects.push_back(GameObject(this->smgr, GameObject::TREE, smgr->addMeshSceneNode(tree, 0, -1, vector3df(0, 0, 0), vector3df(0, 0, 0))));
            break;
        default:
            break;
        }

        for(int i = 0; i < objects.size(); i++) {
            if(objects[i].node) {
                objects[i].node->setMaterialFlag(EMF_LIGHTING, false);
                if(objects[i].id != GameObject::GRASS) {
                    objects[i].collision = smgr->createTriangleSelector(objects[i].node->getMesh(), objects[i].node);
                    world->addTriangleSelector(objects[i].collision);
                }
            }
        }

        player.addCollision(this->smgr, this->world);

        // Axe
        weapons.push_back(Weapon(this->smgr, smgr->addAnimatedMeshSceneNode(axe, player.camera, -1)));
        weapons[0].node->setMaterialFlag(EMF_LIGHTING, false);
        weapons[0].node->setPosition(core::vector3df(0.25, -0.6, 0.6));
        weapons[0].node->setRotation(core::vector3df(0, -180, 0));
        weapons[0].node->setAnimationSpeed(200);
        weapons[0].node->setFrameLoop(0, 0);
        weapons[0].node->setMaterialTexture(0, driver->getTexture("Models/Axe/axe.png"));
        weapons[0].node->setVisible(false);

        // Longbow
        weapons.push_back(Weapon(this->smgr, smgr->addAnimatedMeshSceneNode(longbow, player.camera, -1)));
        weapons[1].node->setMaterialFlag(EMF_LIGHTING, false);
        weapons[1].node->setPosition(core::vector3df(0.25, -0.3, 0.75));
        weapons[1].node->setRotation(core::vector3df(0, -180, 0));
        weapons[1].node->setAnimationSpeed(200);
        weapons[1].node->setFrameLoop(0, 0);
        weapons[1].node->setLoopMode(false);
        weapons[1].node->setMaterialTexture(0, driver->getTexture("Models/Longbow/longbow.png"));
        weapons[1].node->setVisible(false);
    }

public:
    IMetaTriangleSelector* world;

    vector<GameObject> objects;

    vector<ComputerPlayer> computerplayers;

    vector<Weapon> weapons;
    vector<ArrowBolt> arrowbolts;

    IAnimatedMesh* axe;
    IAnimatedMesh* longbow;
    IMesh* longbow_arrowbolt;

    int weaponId = 0;

    Player player;

    Map() {

    }

    Map(ISceneManager* smgr, IVideoDriver* driver, int id) {
        this->driver = driver;
        this->smgr = smgr;
        this->id = id;

        load(id);
    }
};

#endif
