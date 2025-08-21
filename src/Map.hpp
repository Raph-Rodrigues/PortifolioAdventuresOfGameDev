#ifndef MAP_HPP
#define MAP_HPP

#include <raylib.h>
#include <string>
#include <vector>
#include <unordered_map>
#include "nlohmann/json.hpp"

using json = nlohmann::json;

class Map {
public:
    explicit Map(const std::string& jsonPath, const std::string& tilesetPath);
    ~Map();

    void Draw() const;
    //bool IsCollidable(int tileX, int tileY) const;
    int GetTileSize() const { return tileWidth; }
    Vector2 GetWorldSize() const;
    Rectangle GetWorldBounds() const;

private:
    void LoadFromJson(const std::string& jsonPath);
    void LoadTileset(const std::string& path);

    int width = 0;
    int height = 0;
    int tileWidth = 0;
    int tileHeight = 0;
    bool globalCollidable = false; // Propriedade global do mapa

    Texture2D tileset;
    std::vector<std::vector<int>> collisionLayer; // Camada de colisão
    std::vector<std::vector<int>> backgroundLayer; // Camada de fundo
};

#endif //MAP_HPP