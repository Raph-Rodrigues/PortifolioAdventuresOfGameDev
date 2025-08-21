#include "Game.hpp"
#include <iostream>

Game::Game(int width, int height, const char* title)
    : screenWidth(width), screenHeight(height) {

    std::cout << "DEBUG: Inicializando Raylib PRIMEIRO..." << std::endl;
    InitWindow(screenWidth, screenHeight, title);

    std::cout << "DEBUG: Agora criando objetos que dependem do Raylib..." << std::endl;

    // Agora cria os objetos APÓS Raylib estar inicializado
    map = std::make_unique<Map>("assets/tilemaps/main-gamemap.json",
                               "assets/tilesets/SunnysideWorld_Tileset_V0.1.png");

    player = std::make_unique<Player>(Vector2{width/2.0f, height/2.0f}, width, height);

    cameraController = std::make_unique<CameraController>(width, height, 2.0f);

    std::cout << "DEBUG: Configurando world bounds do player..." << std::endl;
    player->SetWorldBounds(map->GetWorldBounds());

    std::cout << "DEBUG: Game construído com sucesso!" << std::endl;
}

Game::~Game() {
    std::cout << "DEBUG: Destruindo Game e fechando window..." << std::endl;
    // Os unique_ptr se destroem automaticamente
    CloseWindow();
}

void Game::Run() {
    std::cout << "DEBUG: Entrando no game loop..." << std::endl;

    int frameCount = 0;
    while (!WindowShouldClose()) {
        frameCount++;

        if (frameCount % 60 == 0) {
            std::cout << "DEBUG: Frame " << frameCount << " - Game rodando normalmente" << std::endl;
        }

        try {
            Update();
            Draw();
        }
        catch (const std::exception& e) {
            std::cerr << "ERRO no game loop: " << e.what() << std::endl;
            break;
        }
        catch (...) {
            std::cerr << "ERRO DESCONHECIDO no game loop!" << std::endl;
            break;
        }
    }

    std::cout << "DEBUG: Saindo do game loop..." << std::endl;
}

void Game::Update() {
    player->Update(*map);
    cameraController->Update(player->GetPosition(), map->GetWorldBounds());
}

void Game::Draw() {
    BeginDrawing();
    ClearBackground(RAYWHITE); // Mudando para branco para ver melhor

    cameraController->BeginMode();

    // Desenha o mapa
    try {
        map->Draw();
    }
    catch (...) {
        std::cerr << "ERRO ao desenhar mapa!" << std::endl;
        // Desenha um retângulo de fallback
        DrawRectangle(0, 0, 320, 320, LIGHTGRAY);
        DrawText("ERRO NO MAPA", 10, 10, 20, RED);
    }

    // Desenha o player
    player->Draw();

    // Debug bounds (se habilitado)
    if (isDebug) {
        try {
            Rectangle bounds = map->GetWorldBounds();
            DrawRectangleLinesEx(bounds, 2, RED);

            // Mostra posição do player
            Vector2 pos = player->GetPosition();
            DrawText(TextFormat("Player: %.1f,%.1f", pos.x, pos.y), pos.x, pos.y - 20, 10, YELLOW);
        }
        catch (...) {
            std::cerr << "ERRO ao desenhar debug bounds!" << std::endl;
        }
    }

    cameraController->EndMode();

    // UI (fora da câmera)
    DrawFPS(10, 10);
    DrawText("WASD/Arrows: Move", 10, 30, 20, BLACK);
    DrawText("ESC: Exit", 10, 50, 20, BLACK);

    // Info do player
    Vector2 playerPos = player->GetPosition();
    DrawText(TextFormat("Player Position: %.1f, %.1f", playerPos.x, playerPos.y), 10, 70, 15, DARKBLUE);

    EndDrawing();
}