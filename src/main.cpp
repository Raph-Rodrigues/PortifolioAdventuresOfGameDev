#include <iostream>
#include <raylib.h>
#include "Game.hpp"

int main() {
    std::cout << "=== DEBUG: Iniciando aplicação ===" << std::endl;

    try {
        std::cout << "1. Criando objeto Game..." << std::endl;
        Game game(800, 600, "Portifolio Adventures of Game Dev");

        std::cout << "2. Game criado com sucesso! Iniciando loop..." << std::endl;
        game.Run();

        std::cout << "3. Game loop finalizado normalmente." << std::endl;
    }
    catch (const std::exception& e) {
        std::cerr << "ERRO CAPTURADO: " << e.what() << std::endl;
        return -1;
    }
    catch (...) {
        std::cerr << "ERRO DESCONHECIDO CAPTURADO!" << std::endl;
        return -1;
    }

    std::cout << "=== DEBUG: Aplicação finalizada ===" << std::endl;
    return 0;
}