#ifndef SPRITE_H
#define SPRITE_H

#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"
#include <string>



class Sprite {
public:
    Sprite();
    Sprite(std::string file);
    Sprite(std::string file, int frameCountW, int frameCountH);
    ~Sprite();

    void Open(std::string file);
    void SetClip(int x, int y, int w, int h);
    void Render(int x, int y);
    void Render(int x, int y, int w, int h);
    void SetFrame(int frame);
    void SetFrameCount(int frameCountW = 1, int frameCountH = 1);

    int GetWidth() const;
    int GetHeight() const;
    bool IsOpen() const;
    float angle = 0;
    int flip = 0;
    bool cameraFollower;

private:
    SDL_Texture* texture;
    int width;
    int height;
    SDL_Rect clipRect;
    int frameCountW;
    int frameCountH;
};

#endif