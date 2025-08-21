#ifndef PLAYER_HPP
#define PLAYER_HPP

#include <raylib.h>

#include "Map.hpp"

class Player {
private:
    //bool CheckCollision(const Map& map, Vector2 newPos) const;

    Vector2 position;
    float speed = 100.0f;
    Color color = RED;
    float size;
    int screenWidth, screenHeight;
    Rectangle worldBounds = {0};

public:
    Player(Vector2 position, int screenWidth, int screenHeight);
    void Update(const Map& map);
    void Draw() const;
    void SetWorldBounds(Rectangle bounds);

    Vector2 GetPosition() const {return position;}
};
#endif //PLAYER_HPP
