#ifndef COMPUTERPLAYER_H
#define COMPUTERPLAYER_H

class ComputerPlayer {
private:
    ISceneManager* smgr;

public:
    IAnimatedMeshSceneNode* node;

    bool remove = false;
    int health = 5;

    ComputerPlayer() {

    }

    ComputerPlayer(ISceneManager* smgr, IAnimatedMeshSceneNode* node) {
        this->smgr = smgr;
        this->node = node;
    }

    bool PlayerCollision(Player player) {
        if(player.camera->getPosition().X + 3 >= node->getPosition().X && player.camera->getPosition().X <= node->getPosition().X + 3
        && player.camera->getPosition().Y + 3 >= node->getPosition().Y && player.camera->getPosition().Y <= node->getPosition().Y + 3
        && player.camera->getPosition().Z + 3 >= node->getPosition().Z && player.camera->getPosition().Z <= node->getPosition().Z + 3) {
            return true;
        }
        return false;
    }

    bool ArrowBoltCollision(ArrowBolt arrowbolts) {
        if(arrowbolts.node->getPosition().X + 3 >= node->getPosition().X && arrowbolts.node->getPosition().X <= node->getPosition().X + 3
        && arrowbolts.node->getPosition().Y + 3 >= node->getPosition().Y && arrowbolts.node->getPosition().Y <= node->getPosition().Y + 3
        && arrowbolts.node->getPosition().Z + 3 >= node->getPosition().Z && arrowbolts.node->getPosition().Z <= node->getPosition().Z + 3) {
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
