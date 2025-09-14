#include "TileSet.h"
#include <iostream>


TileSet::TileSet(int tileWidth, int tileHeight,std::string file)
    : tileSet(file), tileWidth(tileWidth), tileHeight(tileHeight) {
    
    if(!tileSet.IsOpen()) {
        std::cout << "erro tileset open";
        tileCount = 0;
        return;
    }
    int w = tileSet.GetWidth();
    int h = tileSet.GetHeight();


    tileCount = (w / tileWidth) * (h / tileHeight);


}

void TileSet::RenderTile(unsigned index, float x, float y) {
    if (index >= tileCount) {
        std::cout << "erro tileset render";
        return;
    }

    int tilesPerRow = tileSet.GetWidth() / tileWidth;
    int tileX = (index % tilesPerRow) * tileWidth;
    int tileY = (index / tilesPerRow) * tileHeight;

    tileSet.SetClip(tileX, tileY, tileWidth, tileHeight);
    
    tileSet.Render(static_cast<int>(x), static_cast<int>(y));
}

int TileSet::GetTileWidth() {
    return tileWidth;
}

int TileSet::GetTileHeight() {
    return tileHeight;
}