#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

class GameObject {
public:
    static const int TREE = 0, GROUND = 1, STONE = 2, GRASS = 3, HILL = 4;
    int id;
    IMeshSceneNode* node;

    GameObject(int id, IMeshSceneNode* node) {
        this->id = id;
        this->node = node;
    }
};

#endif
