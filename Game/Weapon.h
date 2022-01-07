#ifndef WEAPON_H
#define WEAPON_H

class Weapon
{
private:
    IVideoDriver* driver;

    ICameraSceneNode* camera;

    vector3df position;
    vector3df rotation;

    stringw meshPath;
    stringw texturePath;

    IAnimatedMesh* mesh;

    int id;

    void loadModel(int id)
    {
        switch(id)
        {
        case 0:
            meshPath = "Models/Axe/axe.md2";
            texturePath = "Models/Axe/axe.png";
            position = vector3df(0.25, -0.6, 0.6);
            rotation = vector3df(0, -180, 0);
            break;
        case 1:
            meshPath = "Models/Longbow/longbow.md2";
            texturePath = "Models/Longbow/longbow.png";
            position = vector3df(0.25, -0.3, 0.75);
            rotation = vector3df(0, -180, 0);
            break;
        default:
            break;
        }
        mesh = smgr->getMesh(meshPath);
        node = smgr->addAnimatedMeshSceneNode(mesh, camera, -1);
        if (node)
        {
            node->setMaterialFlag(EMF_LIGHTING, false);
            node->setMaterialTexture(0, this->driver->getTexture(texturePath));
            node->setPosition(position);
            node->setRotation(rotation);
            node->setAnimationSpeed(200);
            node->setFrameLoop(0, 0);
            node->setVisible(false);
        }
    }
public:
    ISceneManager* smgr;

    IAnimatedMeshSceneNode* node;

    Weapon(ISceneManager* smgr, IVideoDriver* driver, int id, ICameraSceneNode* camera)
    {
        this->smgr = smgr;
        this->driver = driver;
        this->id = id;
        this->camera = camera;

        loadModel(id);
    }
};

#endif
