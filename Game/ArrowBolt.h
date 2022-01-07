#ifndef ARROWBOLT_H
#define ARROWBOLT_H

class ArrowBolt
{
private:
    IVideoDriver* driver;

    vector3df position;
    vector3df rotation;

    stringw meshPath;
    stringw texturePath;

    IMesh* mesh;

    void loadModel()
    {
        meshPath = "Models/Longbow/longbow_arrow.obj";
        texturePath = "Models/Longbow/longbow.png";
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
    ISceneManager* smgr;

    IMeshSceneNode* node;
    ISceneNodeAnimatorCollisionResponse* collision;
    IMetaTriangleSelector* world;

    bool remove = false;

    int removeCounter = 0;
    int counterDistance = 0;

    virtual vector3df MoveOnItsRotation(IMeshSceneNode* node)
    {
		if(node)
        {
			matrix4 mat = node->getRelativeTransformation();
			vector3df in(mat[8], mat[9], mat[10]);
			in.normalize();
			return in;
		} else return vector3df(0, 0, 0);
	}

    ArrowBolt(ISceneManager* smgr, IVideoDriver* driver, vector3df position, vector3df rotation, IMetaTriangleSelector* world)
    {
        this->smgr = smgr;
        this->driver = driver;
        this->position = position;
        this->rotation = rotation;
        this->world = world;

        loadModel();

        collision = smgr->createCollisionResponseAnimator(world, node, vector3df(0.1f, 0.1f, 0.1f), vector3df(0, 0, 0));
        node->addAnimator(collision);
        collision->drop();
    }

    void update()
    {
        if(counterDistance < 500)
        {
            counterDistance++;
        }
        else
        {
            remove = true;
        }
        if(!collision->collisionOccurred())
            node->setPosition(node->getPosition() + MoveOnItsRotation(node) * 0.2);
        else
            remove = true;
    }
};

#endif
