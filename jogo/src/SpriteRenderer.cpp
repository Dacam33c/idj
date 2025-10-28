#include "SpriteRenderer.h"
#include <iostream>
#include <string>
#include "Game.h"

SpriteRenderer::SpriteRenderer(GameObject& associated)
    : Component(associated), sprite() {
}

SpriteRenderer::SpriteRenderer(GameObject& associated, 
                                 const std::string& file, 
                                 int frameCountW, 
                                 int frameCountH)
    : Component(associated) {
        sprite.Open(file);
        sprite.SetFrameCount(frameCountW, frameCountH);
}

void SpriteRenderer::SetFrameCount(int frameCountW, int frameCountH) {
    sprite.SetFrameCount(frameCountW, frameCountH);
}

void SpriteRenderer::Open(const std::string& file) {
    sprite.Open(file);
}

void SpriteRenderer::SetFrame(int frame) {
    sprite.SetFrame(frame);
}

void SpriteRenderer::Update(float dt) {
}

void SpriteRenderer::Render() {
    if (sprite.IsOpen()) {

        associated.box.h = sprite.GetHeight();
        associated.box.w = sprite.GetWidth();

        sprite.Render((associated.box.x), (associated.box.y),
                      (associated.box.w), (associated.box.h));
    } else {
        std::cout << "Sprite Renderer Render error";
    }
}

void SpriteRenderer::SetFollow() {
    sprite.cameraFollower = true;
}

void SpriteRenderer::setAngle(float angle){
    std::cout << "Angle in sprite renderer: " << angle << "\n";
    sprite.angle = angle;
    std::cout << "Angle in sprite renderer: " << angle << "\n";


}

void SpriteRenderer::setFlip(int flip){
    sprite.flip = flip;
}