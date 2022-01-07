#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

class GameObject
{
private:
    IVideoDriver* driver;

    vector3df position;
    vector3df rotation;

    stringw meshPath;
    stringw texturePath;

    IMesh* mesh;

    void loadModel(int id)
    {
        switch(id)
        {
        case TREE:
            meshPath = "Models/Tree/tree.obj";
            texturePath = "Models/Tree/tree.jpg";
            break;
        case GROUND:
            meshPath = "Models/Ground/ground.obj";
            texturePath = "Models/Ground/ground.jpg";
            break;
        case STONE:
            meshPath = "Models/Stone/stone.obj";
            texturePath = "Models/Stone/stone.png";
            break;
        case GRASS:
            meshPath = "Models/Grass/grass.obj";
            texturePath = "Models/Grass/grass.png";
            break;
        case HILL:
            meshPath = "Models/Hill/hill.obj";
            texturePath = "Models/Hill/hill.jpg";
            break;
        default:
            break;
        }
        mesh = smgr->getMesh(meshPath);
        node = smgr->addMeshSceneNode(mesh);
        if (node)
        {
            node->setMaterialFlag(EMF_LIGHTING, false);
            node->setMaterialTexture(0, this->driver->getTexture(texturePath));
            node->setPosition(position);
            node->setRotation(rotation);
        }
    }
public:
    ITriangleSelector* collision;

    ISceneManager* smgr;

    static const int TREE = 0, GROUND = 1, STONE = 2, GRASS = 3, HILL = 4;
    int id;
    IMeshSceneNode* node;

    bool remove = false;
    int health = 1;

    GameObject(ISceneManager* smgr, IVideoDriver* driver, int id, vector3df position, vector3df rotation)
    {
        this->smgr = smgr;
        this->driver = driver;
        this->id = id;
        this->position = position;
        this->rotation = rotation;

        loadModel(id);
    }

    bool PlayerCollision(Player player)
    {
        if(player.camera->getPosition().X + 4 >= node->getPosition().X && player.camera->getPosition().X <= node->getPosition().X + 4
        && player.camera->getPosition().Y + 4 >= node->getPosition().Y && player.camera->getPosition().Y <= node->getPosition().Y + 4
        && player.camera->getPosition().Z + 4 >= node->getPosition().Z && player.camera->getPosition().Z <= node->getPosition().Z + 4)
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
