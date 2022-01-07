#ifndef PLAYER_H
#define PLAYER_H

bool escapeButtonPressed = false;
bool jumpButtonPressed = false;
bool actionButtonPressed = false;

class Player
{
private:
    ISceneManager* smgr;

    void load()
    {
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
public:
    ICameraSceneNode* camera;
    ISceneNodeAnimatorCollisionResponse* cameraCollision;

    Player() { }

    Player(ISceneManager* smgr)
    {
        this->smgr = smgr;

        load();
    }

    void addCollision(ISceneManager* smgr, IMetaTriangleSelector* world)
    {
        cameraCollision = smgr->createCollisionResponseAnimator(world, camera, vector3df(0.5f, 2, 0.5f), vector3df(0, -5.0f, 0));
        camera->addAnimator(cameraCollision);
        cameraCollision->drop();
    }
};

#endif
