#ifndef TILESET_H
#define TILESET_H

#define INCLUDE_SDL_IMAGE
#define INCLUDE_SDL_MIXER
#include "SDL_include.h"

#include <string>
#include "Sprite.h"

class TileSet{
    public:
        TileSet(int tileWidth, int tileHeight,std::string file);

        void RenderTile(unsigned index, float x, float y);

        int GetTileWidth();
        int GetTileHeight();

    private:
        Sprite tileSet;
        int tileWidth;
        int tileHeight;
        int tileCount;
};

#endif