#ifndef SPRITERENDERER_H
#define SPRITERENDERER_H
#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"
#include "Sprite.h"
#include <string>
#include "Component.h"

class SpriteRenderer : public Component {
public:
    SpriteRenderer(GameObject& associated);
    SpriteRenderer(GameObject& associated, 
                   const std::string& file, 
                   int frameCountW = 1, 
                   int frameCountH = 1);

    void Open(const std::string& file);
    void SetFrameCount(int frameCountW, int frameCountH);
    void Update(float dt) override;
    void Render() override;
    void SetFrame(int frame);
    void SetFollow();
    bool getFollow();

    void setAngle(float angle);
    void setFlip(int flip);

    void NotifyCollision(GameObject& other) override;


private:
    Sprite sprite; 
};

#endif