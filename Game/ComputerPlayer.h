#ifndef COMPUTERPLAYER_H
#define COMPUTERPLAYER_H

class ComputerPlayer
{
private:
    ISceneManager* smgr;
    IVideoDriver* driver;

    vector3df position;
    vector3df rotation;

    stringw meshPath;
    stringw texturePath;

    IAnimatedMesh* mesh;

    void loadModel()
    {
        meshPath = "Models/Horse/horse.md2";
        texturePath = "Models/Horse/horse.png";
        mesh = smgr->getMesh(meshPath);
        node = smgr->addAnimatedMeshSceneNode(mesh);
        if (node)
        {
            node->setMaterialFlag(EMF_LIGHTING, false);
            node->setMaterialTexture(0, this->driver->getTexture(texturePath));
            node->setPosition(position);
            node->setRotation(rotation);
        }
    }
public:
    IAnimatedMeshSceneNode* node;

    bool remove = false;
    int health = 5;

    ComputerPlayer() { }

    ComputerPlayer(ISceneManager* smgr, IVideoDriver* driver, vector3df position, vector3df rotation)
    {
        this->smgr = smgr;
        this->driver = driver;
        this->position = position;
        this->rotation = rotation;

        loadModel();
    }

    bool PlayerCollision(Player player)
    {
        if(player.camera->getPosition().X + 3 >= node->getPosition().X && player.camera->getPosition().X <= node->getPosition().X + 3
        && player.camera->getPosition().Y + 3 >= node->getPosition().Y && player.camera->getPosition().Y <= node->getPosition().Y + 3
        && player.camera->getPosition().Z + 3 >= node->getPosition().Z && player.camera->getPosition().Z <= node->getPosition().Z + 3)
        {
            return true;
        }
        return false;
    }

    bool ArrowBoltCollision(ArrowBolt arrowbolts)
    {
        if(arrowbolts.node->getPosition().X + 3 >= node->getPosition().X && arrowbolts.node->getPosition().X <= node->getPosition().X + 3
        && arrowbolts.node->getPosition().Y + 3 >= node->getPosition().Y && arrowbolts.node->getPosition().Y <= node->getPosition().Y + 3
        && arrowbolts.node->getPosition().Z + 3 >= node->getPosition().Z && arrowbolts.node->getPosition().Z <= node->getPosition().Z + 3)
        {
            return true;
        }
        return false;
    }

    void update()
    {
        if(health <= 0)
        {
            remove = true;
        }
    }
};

#endif
