#include "TileMap.h"
#include <fstream>
#include <iostream>
#include <string>

TileMap::TileMap(GameObject& associated,const std::string& file, TileSet* tileSet)
    : Component(associated), tileSet(tileSet) 
    {
        mapWidth = 0;
        mapHeight = 0;
        mapDepth = 0;
        TileMap::Load(file);
}

void TileMap::Load(const std::string& file) {
    std::ifstream infile(file);
    if (!infile.is_open()) {
        std::cout << "erro tilemap load";
        return;
    }

    std::string x;
    std::getline(infile,x,',');
    mapWidth = std::stoi(x);
    std::getline(infile,x,',');
    mapHeight = std::stoi(x);
    std::getline(infile,x,',');
    mapDepth = std::stoi(x);

    tileMatrix.resize(mapWidth * mapHeight * mapDepth);

    for (int z = 0; z < mapDepth; ++z) {
        for (int y = 0; y < mapHeight; ++y) {
            for (int x = 0; x < mapWidth; ++x) {
                std::string value;
                std::getline(infile,value,',');
                tileMatrix[x + y * mapWidth + z * mapWidth * mapHeight] = std::stoi(value);
            }
        }
    }

    infile.close();
}

void TileMap::SetTileSet(TileSet* tileSet) {
    this->tileSet.reset(tileSet);
}
int& TileMap::At(int x, int y, int z) {
    return tileMatrix[x + y * mapWidth + z * mapWidth * mapHeight];
}

void TileMap::Render() {
    for (int z = 0; z < mapDepth; ++z) {
        RenderLayer(z);
    }
}

void TileMap::RenderLayer(int layer) {
    if (!tileSet) {
        std::cout << "erro tilemap renderlayer";
        return;
    }
    float posX;
    float posY;
    int tileIndex;
    for (int y = 0; y < mapHeight; ++y) {
        for (int x = 0; x < mapWidth; ++x) {
            tileIndex = At(x, y, layer);
            if (tileIndex >= 0) {
                posX = associated.box.x + x * tileSet->GetTileWidth();
                posY = associated.box.y + y * tileSet->GetTileHeight();
                tileSet->RenderTile(tileIndex, posX, posY);
            }
        }
    }
}


int TileMap::GetWidth() {
    return mapWidth;
}

int TileMap::GetHeight() {
    return mapHeight;
}

int TileMap::GetDepth() {
    return mapDepth;
}

void TileMap::Update(float dt) {
    return;
}

void TileMap::NotifyCollision(GameObject& other) {
    // Implement collision response if needed
}