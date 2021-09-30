#ifndef PLAYER_H
#define PLAYER_H

bool escapeButtonPressed = false;
bool jumpButtonPressed = false;
bool actionButtonPressed = false;

class Player {
private:
    ISceneManager* smgr;
public:
    ICameraSceneNode* camera;
    ISceneNodeAnimatorCollisionResponse* cameraCollision;

    Player() {

    }

    Player(ISceneManager* smgr, ICameraSceneNode* camera) {
        this->smgr = smgr;
        this->camera = camera;
    }

    void addCollision(ISceneManager* smgr, IMetaTriangleSelector* world) {
        cameraCollision = smgr->createCollisionResponseAnimator(world, camera, vector3df(0.5f, 2, 0.5f), vector3df(0, -5.0f, 0));
        camera->addAnimator(cameraCollision);
        cameraCollision->drop();
    }
};

#endif
