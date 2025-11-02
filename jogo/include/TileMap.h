#ifndef TILEMAP_H
#define TILEMAP_H

#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"
#include <string>
#include <vector>
#include <memory>
#include "Component.h"
#include "GameObject.h"
#include "TileSet.h"

class TileMap : public Component {
public:
    TileMap(GameObject& associated, const std::string& file, TileSet* tileSet);

    void Load(const std::string& file);
    void SetTileSet(TileSet* tileSet);
    int& At(int x, int y, int z);

    void Render() override;
    void RenderLayer(int layer);
    void Update(float dt) override;

    int GetWidth();
    int GetHeight();
    int GetDepth();

    void NotifyCollision(GameObject& other) override;

private:
    std::vector<int> tileMatrix;
    std::unique_ptr<TileSet> tileSet;

    int mapWidth;
    int mapHeight;
    int mapDepth;
};

#endif