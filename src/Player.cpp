#include "Player.hpp"
#include <iostream>
#include "raymath.h"

Player::Player(Vector2 startPosition, int width, int height) : position(startPosition),
               screenWidth(width), screenHeight(height) {
    size = 16.0f;
}

void Player::Update(const Map& map) {
    Vector2 direction = {0, 0};
    bool hasInput = false;

    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) {
        direction.x += 1;
        hasInput = true;
    }
    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) {
        direction.x -= 1;
        hasInput = true;
    }
    if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) {
        direction.y += 1;
        hasInput = true;
    }
    if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)) {
        direction.y -= 1;
        hasInput = true;
    }

    // DEBUG: Log apenas quando há input para não spammar
    static int debugCounter = 0;
    if (hasInput && debugCounter++ % 60 == 0) {
        std::cout << "Player Input: direction(" << direction.x << "," << direction.y
                  << ") pos(" << position.x << "," << position.y << ")" << std::endl;
    }

    if (Vector2Length(direction) > 0) {
        direction = Vector2Normalize(direction);
        Vector2 newPos = {
            position.x + direction.x * speed * GetFrameTime(),
            position.y + direction.y * speed * GetFrameTime()
        };

        // DEBUG: Log da tentativa de movimento
        if (hasInput && debugCounter % 60 == 0) {
            std::cout << "Tentando mover para: (" << newPos.x << "," << newPos.y << ")" << std::endl;
        }

        newPos.x = Clamp(newPos.x, 0, worldBounds.width - size);
        newPos.y = Clamp(newPos.y, 0, worldBounds.height - size);

        Vector2 oldPos = position;
        position = newPos;

        // DEBUG: Log apenas se realmente se moveu
        if (hasInput && debugCounter % 60 == 0) {
            std::cout << "Player moveu de (" << oldPos.x << "," << oldPos.y
                      << ") para (" << position.x << "," << position.y << ")" << std::endl;
            std::cout << "World bounds: " << worldBounds.width << "x" << worldBounds.height << std::endl;
        }

        // Verifica colisão primeiro
        //bool hasCollision = CheckCollision(map, newPos);

        /*
        if (!hasCollision) {
            // Aplica limites do mundo
            newPos.x = Clamp(newPos.x, 0, worldBounds.width - size);
            newPos.y = Clamp(newPos.y, 0, worldBounds.height - size);

            Vector2 oldPos = position;
            position = newPos;

            // DEBUG: Log apenas se realmente se moveu
            if (hasInput && debugCounter % 60 == 0) {
                std::cout << "Player moveu de (" << oldPos.x << "," << oldPos.y
                          << ") para (" << position.x << "," << position.y << ")" << std::endl;
                std::cout << "World bounds: " << worldBounds.width << "x" << worldBounds.height << std::endl;
            }
        } else {
            if (hasInput && debugCounter % 60 == 0) {
                std::cout << "Movimento bloqueado por colisão!" << std::endl;
            }
        }
        */
    }
}

/*
bool Player::CheckCollision(const Map &map, Vector2 newPos) const {
    int tileSize = map.GetTileSize();
    if (tileSize <= 0) return false;

    // Verifica todos os tiles sob o player
    int startX = static_cast<int>(newPos.x) / tileSize;
    int endX = static_cast<int>(newPos.x + size) / tileSize;
    int startY = static_cast<int>(newPos.y) / tileSize;
    int endY = static_cast<int>(newPos.y + size) / tileSize;

    for (int y = startY; y <= endY; y++) {
        for (int x = startX; x <= endX; x++) {
            if (map.IsCollidable(x, y)) {
                return true;
            }
        }
    }
    return false;
}
*/

void Player::SetWorldBounds(Rectangle bounds) {
    worldBounds = bounds;
}


void Player::Draw() const {
    DrawRectangleV(position, {size, size}, color);
    DrawRectangleLinesEx({position.x, position.y, size, size}, 2, WHITE);
}