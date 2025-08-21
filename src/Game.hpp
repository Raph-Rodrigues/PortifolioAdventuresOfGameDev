#ifndef GAME_HPP
#define GAME_HPP

#include <raylib.h>
#include <string>
#include <memory>
#include "Player.hpp"
#include "Map.hpp"
#include "CameraController.hpp"

class Game {
public:
    Game(int width, int height, const char* title);
    ~Game();

    void Run();

private:
    void Update();
    void Draw();

    int screenWidth, screenHeight;
    bool isDebug = true;

    std::unique_ptr<Player> player;
    std::unique_ptr<Map> map;
    std::unique_ptr<CameraController> cameraController;
};

#endif //GAME_HPP