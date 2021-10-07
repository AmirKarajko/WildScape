#ifndef HUD_H
#define HUD_H

#include <string>

class Hud {
private:
    IGUIEnvironment* guienv;

    ITexture* imageTexture;
    position2d<s32> position;

public:
    IGUIImage* image;

    Hud() {

    }

    Hud(IGUIEnvironment* guienv, ITexture* imageTexture, position2d<s32> position) {
        this->guienv = guienv;
        this->imageTexture = imageTexture;
        this->position = position;

        image = guienv->addImage(imageTexture, position, true, 0, -1, 0);
    }
};

#endif
