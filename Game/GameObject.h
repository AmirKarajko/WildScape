#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

class GameObject {
public:
    static const int TREE = 0, GROUND = 1, STONE = 2, GRASS = 3, HILL = 4;
    int id;
    vector3df position;
    vector3df rotation;
    IMeshSceneNode* node;

    GameObject(int id, vector3df position, vector3df rotation) {
        this->id = id;
        this->position = position;
        this->rotation = rotation;
    }
};

#endif
