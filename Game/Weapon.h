#ifndef WEAPON_H
#define WEAPON_H

class Weapon {
public:
    ISceneManager* smgr;

    IAnimatedMeshSceneNode* node;

    Weapon(ISceneManager* smgr, IAnimatedMeshSceneNode* node) {
        this->smgr = smgr;
        this->node = node;
    }
};

#endif
