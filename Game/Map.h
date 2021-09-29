#ifndef MAP_H
#define MAP_H

#include <vector>
#include "GameObject.h"

#include <time.h>

class Map {
private:
    IVideoDriver* driver;

    ICameraSceneNode* getCamera() {
		return this->camera;
	}

	IMetaTriangleSelector* world;

    ISceneManager* smgr;

    IMesh* tree;
    IMesh* ground;
    IMesh* stone;
    IMesh* grass;
    IMesh* hill;

    int id;

    vector<GameObject> objects;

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

        camera = smgr->addCameraSceneNodeFPS(0, 100.0f, 0.01f, -1, keyMap, 10, false, 0.6f);
        camera->setPosition(vector3df(0, 10, 5));
		camera->setNearValue(1.0f);
		camera->setFarValue(40.0f);
    }

    void load(int id) {
        world = smgr->createMetaTriangleSelector();

        setupCamera();

        tree = smgr->getMesh("Models/Tree/tree.obj");
        ground = smgr->getMesh("Models/Ground/ground.obj");
        stone = smgr->getMesh("Models/Stone/stone.obj");
        grass = smgr->getMesh("Models/Grass/grass.obj");
        hill = smgr->getMesh("Models/Hill/hill.obj");

        axe = smgr->getMesh("Models/Axe/axe.md2");
        longbow = smgr->getMesh("Models/Longbow/longbow.md2");
        longbow_arrow = smgr->getMesh("Models/Longbow/longbow_arrow.obj");

        switch(id) {
        case 0:
            for(int x = 0; x < 40; x++) {
                for(int y = 0; y < 40; y++) {
                    objects.push_back(GameObject(GameObject::GRASS, vector3df(0 + (x * 2), 0, 0 + (y * 2)), vector3df(0, rand() % 360, 0)));
                }
            }

            for(int x = 0; x < 20; x++) {
                for(int y = 0; y < 20; y++) {
                    objects.push_back(GameObject(GameObject::TREE, vector3df(0 + (x * 10), 0, 0 + (y * 10)), vector3df(0, rand() % 360, 0)));
                }
            }
            for(int x = 0; x < 20; x++) {
                for(int y = 0; y < 20; y++) {
                    objects.push_back(GameObject(GameObject::GROUND, vector3df(0 + (x * 10), 0, 0 + (y * 10)), vector3df(0, 0, 0)));
                }
            }
            for(int x = 0; x < 18; x++) {
                for(int y = 0; y < 18; y++) {
                    objects.push_back(GameObject(GameObject::STONE, vector3df(5 + (x * 10), 0, 5 + (y * 10)), vector3df(0, 0, 0)));
                }
            }
            objects.push_back(GameObject(GameObject::HILL, vector3df(-35, 0, 15), vector3df(0, 0, 0)));
            objects.push_back(GameObject(GameObject::HILL, vector3df(-35, 0, 75), vector3df(0, 0, 0)));
            break;
        case 1:
            for(int x = 0; x < 20; x++) {
                for(int y = 0; y < 20; y++) {
                    objects.push_back(GameObject(GameObject::GROUND, vector3df(0 + (x * 10), 0, 0 + (y * 10)), vector3df(0, 0, 0)));
                }
            }
            break;
        default:
            break;
        }

        for(int i = 0; i < objects.size(); i++) {
            switch(objects[i].id) {
            case GameObject::TREE:
                objects[i].node = smgr->addMeshSceneNode(tree);
                break;
            case GameObject::GROUND:
                objects[i].node = smgr->addMeshSceneNode(ground);
                break;
            case GameObject::STONE:
                objects[i].node = smgr->addMeshSceneNode(stone);
                break;
            case GameObject::GRASS:
                objects[i].node = smgr->addMeshSceneNode(grass);
                break;
            case GameObject::HILL:
                objects[i].node = smgr->addMeshSceneNode(hill);
                break;
            default:
                break;
            }

            if(objects[i].node) {
                objects[i].node->setMaterialFlag(EMF_LIGHTING, false);
                objects[i].node->setPosition(objects[i].position);
                objects[i].node->setRotation(objects[i].rotation);

                if(objects[i].id != GameObject::GRASS)
                    world->addTriangleSelector(smgr->createOctreeTriangleSelector(objects[i].node->getMesh(), objects[i].node));
            }
        }

        cameraCollision = smgr->createCollisionResponseAnimator(world, camera, vector3df(0.5f, 2, 0.5f), vector3df(0, -5.0f, 0));
        camera->addAnimator(cameraCollision);
        cameraCollision->drop();

        weaponNode.push_back(smgr->addAnimatedMeshSceneNode(axe, camera, -1));
        if (weaponNode[0]) {
            weaponNode[0]->setMaterialFlag(EMF_LIGHTING, false);
            weaponNode[0]->setPosition(core::vector3df(0.25, -0.6, 0.6));
            weaponNode[0]->setRotation(core::vector3df(0, -180, 0));
            weaponNode[0]->setAnimationSpeed(200);
            weaponNode[0]->setFrameLoop(0, 0);
            weaponNode[0]->setMaterialTexture(0, driver->getTexture("Models/Axe/axe.png"));
            weaponNode[0]->setVisible(true);
        }

        weaponNode.push_back(smgr->addAnimatedMeshSceneNode(longbow, camera, -1));
        if (weaponNode[1]) {
            weaponNode[1]->setMaterialFlag(EMF_LIGHTING, false);
            weaponNode[1]->setPosition(core::vector3df(0.25, -0.3, 0.75));
            weaponNode[1]->setRotation(core::vector3df(0, -180, 0));
            weaponNode[1]->setAnimationSpeed(200);
            weaponNode[1]->setFrameLoop(0, 0);
            weaponNode[1]->setLoopMode(false);
            weaponNode[1]->setMaterialTexture(0, driver->getTexture("Models/Longbow/longbow.png"));
            weaponNode[1]->setVisible(false);
        }
    }

public:
    ICameraSceneNode* camera;
    ISceneNodeAnimatorCollisionResponse* cameraCollision;

    vector<IAnimatedMeshSceneNode*> weaponNode;
    vector<IMeshSceneNode*> arrowNode;

    IAnimatedMesh* axe;
    IAnimatedMesh* longbow;
    IMesh* longbow_arrow;

    int weaponId = 0;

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
