#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

class GameObject {
public:
    ITriangleSelector* collision;

    ISceneManager* smgr;

    static const int TREE = 0, GROUND = 1, STONE = 2, GRASS = 3, HILL = 4;
    int id;
    IMeshSceneNode* node;

    bool destroy = false;

    GameObject(ISceneManager* smgr, int id, IMeshSceneNode* node) {
        this->smgr = smgr;
        this->id = id;
        this->node = node;
    }
};

#endif
