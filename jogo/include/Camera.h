#ifndef CAMERA_H
#define CAMERA_H

#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"
#include "GameObject.h"
#include "Vec2.h"

class Camera{
    public:
        static void Follow(GameObject *newFocus);
        static void Unfollow();
        static void Update(float dt);

        static Vec2 pos;
        static Vec2 speed;
        static GameObject *focus;
};




#endif