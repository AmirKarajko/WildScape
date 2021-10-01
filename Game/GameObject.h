#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

class GameObject {
public:
    ITriangleSelector* collision;

    ISceneManager* smgr;

    static const int TREE = 0, GROUND = 1, STONE = 2, GRASS = 3, HILL = 4;
    int id;
    IMeshSceneNode* node;

    bool remove = false;
    int health = 1;

    GameObject(ISceneManager* smgr, int id, IMeshSceneNode* node) {
        this->smgr = smgr;
        this->id = id;
        this->node = node;
    }

    bool PlayerCollision(Player player) {
        if(player.camera->getPosition().X + 4 >= node->getPosition().X && player.camera->getPosition().X <= node->getPosition().X + 4
        && player.camera->getPosition().Y + 4 >= node->getPosition().Y && player.camera->getPosition().Y <= node->getPosition().Y + 4
        && player.camera->getPosition().Z + 4 >= node->getPosition().Z && player.camera->getPosition().Z <= node->getPosition().Z + 4) {
            return true;
        }
        return false;
    }

    void update() {
        if(health <= 0) {
            remove = true;
        }
    }
};

#endif
