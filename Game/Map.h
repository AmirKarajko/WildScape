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

    IAnimatedMesh* horse;

    int id;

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

        player = Player(this->smgr);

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
                    objects.push_back(GameObject(this->smgr, this->driver, GameObject::GRASS, vector3df(0 + (x * 2), 0, 0 + (y * 2)), vector3df(0, rand() % 360, 0)));
                }
            }

            for(int x = 0; x < 20; x++) {
                for(int y = 0; y < 20; y++) {
                    objects.push_back(GameObject(this->smgr, this->driver, GameObject::TREE, vector3df(0 + (x * 10), 0, 0 + (y * 10)), vector3df(0, rand() % 360, 0)));
                }
            }
            for(int x = 0; x < 20; x++) {
                for(int y = 0; y < 20; y++) {
                    objects.push_back(GameObject(this->smgr, this->driver, GameObject::GROUND, vector3df(0 + (x * 10), 0, 0 + (y * 10)), vector3df(0, 0, 0)));
                }
            }
            for(int x = 0; x < 18; x++) {
                for(int y = 0; y < 18; y++) {
                    objects.push_back(GameObject(this->smgr, this->driver, GameObject::STONE, vector3df(5 + (x * 10), 0, 5 + (y * 10)), vector3df(0, 0, 0)));
                }
            }
            objects.push_back(GameObject(this->smgr, this->driver, GameObject::HILL, vector3df(-35, 0, 15), vector3df(0, 0, 0)));
            objects.push_back(GameObject(this->smgr, this->driver, GameObject::HILL, vector3df(-35, 0, 75), vector3df(0, 0, 0)));

            for(int x = 0; x < 5; x++) {
                computerplayers.push_back(ComputerPlayer(this->smgr, this->driver, vector3df(0, 0, 5 + (x * 10)), vector3df(0, rand() % 360, 0)));
            }
            break;
        case 1:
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

        weapons.push_back(Weapon(this->smgr, this->driver, 0, player.camera));
        weapons.push_back(Weapon(this->smgr, this->driver, 1, player.camera));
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
