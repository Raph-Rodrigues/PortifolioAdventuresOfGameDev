#include "Map.hpp"
#include <fstream>
#include <iostream>

Map::Map(const std::string& jsonPath, const std::string& tilesetPath) {
    std::cout << "DEBUG MAP: Construindo mapa..." << std::endl;
    std::cout << "DEBUG MAP: Tileset path: " << tilesetPath << std::endl;
    std::cout << "DEBUG MAP: JSON path: " << jsonPath << std::endl;

    LoadTileset(tilesetPath);
    LoadFromJson(jsonPath);

    std::cout << "DEBUG MAP: Mapa construído - " << width << "x" << height
              << " tiles (" << tileWidth << "x" << tileHeight << "px)" << std::endl;
}

Map::~Map() {
    std::cout << "DEBUG MAP: Destruindo mapa..." << std::endl;
    UnloadTexture(tileset);
}

void Map::LoadTileset(const std::string& path) {
    std::cout << "DEBUG MAP: Carregando tileset..." << std::endl;
    tileset = LoadTexture(path.c_str());

    if (tileset.id == 0) {
        std::cerr << "ERRO: Falha ao carregar tileset: " << path << std::endl;
    } else {
        std::cout << "DEBUG MAP: Tileset carregado - " << tileset.width << "x" << tileset.height << std::endl;
    }
}

void Map::LoadFromJson(const std::string& jsonPath) {
    std::cout << "DEBUG MAP: Carregando JSON..." << std::endl;

    std::ifstream file(jsonPath);
    if (!file.is_open()) {
        std::cerr << "ERRO: Não foi possível abrir arquivo de mapa: " << jsonPath << std::endl;
        // VALORES PADRÃO SEGUROS
        width = 10;
        height = 10;
        tileWidth = 16;
        tileHeight = 16;
        globalCollidable = false;
        collisionLayer.resize(height, std::vector<int>(width, -1));
        backgroundLayer.resize(height, std::vector<int>(width, -1));
        return;
    }

    json mapData;
    try {
        file >> mapData;
        std::cout << "DEBUG MAP: JSON parseado com sucesso" << std::endl;
    }
    catch (const std::exception& e) {
        std::cerr << "ERRO ao parsear JSON: " << e.what() << std::endl;
        file.close();
        // VALORES PADRÃO SEGUROS
        width = 10;
        height = 10;
        tileWidth = 16;
        tileHeight = 16;
        globalCollidable = false;
        collisionLayer.resize(height, std::vector<int>(width, -1));
        backgroundLayer.resize(height, std::vector<int>(width, -1));
        return;
    }
    file.close();

    // Informações básicas com validação
    try {
        width = mapData.contains("width") ? mapData["width"].get<int>() : 10;
        height = mapData.contains("height") ? mapData["height"].get<int>() : 10;
        tileWidth = mapData.contains("tilewidth") ? mapData["tilewidth"].get<int>() : 16;
        tileHeight = mapData.contains("tileheight") ? mapData["tileheight"].get<int>() : 16;

        std::cout << "DEBUG MAP: Dimensões lidas - " << width << "x" << height
                  << " tiles (" << tileWidth << "x" << tileHeight << "px)" << std::endl;

        // VALIDAÇÃO CRÍTICA
        if (width <= 0 || height <= 0 || tileWidth <= 0 || tileHeight <= 0) {
            std::cerr << "ERRO: Dimensões inválidas! Usando padrões." << std::endl;
            width = 10;
            height = 10;
            tileWidth = 16;
            tileHeight = 16;
        }

        // Propriedade global de colisão
       /* globalCollidable = false;
        if (mapData.contains("properties")) {
            for (const auto& prop : mapData["properties"]) {
                if (prop["name"] == "collidable" && prop["value"] == true) {
                    globalCollidable = true;
                    break;
                }
            }
        }
        */
        std::cout << "DEBUG MAP: Global collidable: " << (globalCollidable ? "true" : "false") << std::endl;

        // Inicialize os vetores com tamanho fixo
        collisionLayer.resize(height, std::vector<int>(width, -1));
        backgroundLayer.resize(height, std::vector<int>(width, -1));

        std::cout << "DEBUG MAP: Vetores inicializados" << std::endl;

        // Processa camadas
        if (mapData.contains("layers")) {
            std::cout << "DEBUG MAP: Processando " << mapData["layers"].size() << " camadas..." << std::endl;

            for (const auto& layer : mapData["layers"]) {
                std::string layerName = layer["name"];
                std::cout << "DEBUG MAP: Processando camada: " << layerName << std::endl;

                if (!layer.contains("data")) {
                    std::cout << "DEBUG MAP: Camada " << layerName << " não tem dados" << std::endl;
                    continue;
                }

                auto& data = layer["data"];
                std::cout << "DEBUG MAP: Camada " << layerName << " tem " << data.size() << " elementos" << std::endl;

                if (layerName == "Ground") {
                    for (int y = 0; y < height && y * width < data.size(); y++) {
                        for (int x = 0; x < width; x++) {
                            int index = y * width + x;
                            if (index < data.size()) {
                                collisionLayer[y][x] = data[index].get<int>() - 1;
                            }
                        }
                    }
                    std::cout << "DEBUG MAP: Camada Ground processada" << std::endl;
                }
                else if (layerName == "Background") {
                    for (int y = 0; y < height && y * width < data.size(); y++) {
                        for (int x = 0; x < width; x++) {
                            int index = y * width + x;
                            if (index < data.size()) {
                                backgroundLayer[y][x] = data[index].get<int>() - 1;
                            }
                        }
                    }
                    std::cout << "DEBUG MAP: Camada Background processada" << std::endl;
                }
            }
        }

        std::cout << "DEBUG MAP: JSON carregado com sucesso!" << std::endl;
    }
    catch (const std::exception& e) {
        std::cerr << "ERRO durante processamento do JSON: " << e.what() << std::endl;
        // Fallback para valores seguros
        width = 10;
        height = 10;
        tileWidth = 16;
        tileHeight = 16;
        globalCollidable = false;
        collisionLayer.resize(height, std::vector<int>(width, -1));
        backgroundLayer.resize(height, std::vector<int>(width, -1));
    }
}

void Map::Draw() const {
    // VALIDAÇÃO CRÍTICA ANTES DE QUALQUER OPERAÇÃO
    if (tileWidth <= 0 || tileHeight <= 0) {
        std::cerr << "ERRO Draw: tileWidth ou tileHeight inválido!" << std::endl;
        return;
    }

    if (tileset.width <= 0 || tileset.height <= 0) {
        std::cerr << "ERRO Draw: tileset dimensions inválidas!" << std::endl;
        return;
    }

    int tilesetColumns = tileset.width / tileWidth;
    if (tilesetColumns <= 0) {
        std::cerr << "ERRO Draw: tilesetColumns inválido: " << tilesetColumns << std::endl;
        return;
    }

    // DESENHA O FUNDO PRIMEIRO (para ver se o mapa está sendo desenhado)
    DrawRectangle(0, 0, width * tileWidth, height * tileHeight, DARKGREEN);

    // Desenha camada de fundo
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int tileId = backgroundLayer[y][x];
            if (tileId < 0) continue; // Pula tiles vazios

            // Calcula posição no tileset
            int tilesetX = (tileId % tilesetColumns) * tileWidth;
            int tilesetY = (tileId / tilesetColumns) * tileHeight;

            // Verifica bounds do tileset
            if (tilesetX + tileWidth > tileset.width || tilesetY + tileHeight > tileset.height) {
                continue; // Pula tiles que estão fora do tileset
            }

            Rectangle source = {
                static_cast<float>(tilesetX),
                static_cast<float>(tilesetY),
                static_cast<float>(tileWidth),
                static_cast<float>(tileHeight)
            };

            Rectangle dest = {
                static_cast<float>(x * tileWidth),
                static_cast<float>(y * tileHeight),
                static_cast<float>(tileWidth),
                static_cast<float>(tileHeight)
            };

            DrawTexturePro(tileset, source, dest, {0,0}, 0, WHITE);
        }
    }

    // Desenha camada principal (Ground)
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int tileId = collisionLayer[y][x];
            if (tileId < 0) continue; // Pula tiles vazios

            // Calcula posição no tileset
            int tilesetX = (tileId % tilesetColumns) * tileWidth;
            int tilesetY = (tileId / tilesetColumns) * tileHeight;

            // Verifica bounds do tileset
            if (tilesetX + tileWidth > tileset.width || tilesetY + tileHeight > tileset.height) {
                continue; // Pula tiles que estão fora do tileset
            }

            Rectangle source = {
                static_cast<float>(tilesetX),
                static_cast<float>(tilesetY),
                static_cast<float>(tileWidth),
                static_cast<float>(tileHeight)
            };

            Rectangle dest = {
                static_cast<float>(x * tileWidth),
                static_cast<float>(y * tileHeight),
                static_cast<float>(tileWidth),
                static_cast<float>(tileHeight)
            };

            DrawTexturePro(tileset, source, dest, {0,0}, 0, WHITE);
        }
    }

    // Debug info no canto superior esquerdo (fora da câmera)
    DrawText(TextFormat("Map: %dx%d tiles", width, height), 10, 50, 10, WHITE);
    DrawText(TextFormat("Tile: %dx%d px", tileWidth, tileHeight), 10, 65, 10, WHITE);
    DrawText(TextFormat("Tileset: %dx%d", tileset.width, tileset.height), 10, 80, 10, WHITE);
}

Vector2 Map::GetWorldSize() const {
    return {
        static_cast<float>(width * tileWidth),
        static_cast<float>(height * tileHeight)
    };
}

Rectangle Map::GetWorldBounds() const {
    return {
        0, 0,
        static_cast<float>(width * tileWidth),
        static_cast<float>(height * tileHeight)
    };
}

/*
bool Map::IsCollidable(int tileX, int tileY) const {
    if (tileX < 0 || tileY < 0 || tileX >= width || tileY >= height)
        return true; // Fora do mapa

    if (!globalCollidable)
        return false; // Colisão desativada globalmente

    // Verifica apenas na camada de colisão (não na camada Ground)
    int tileId = collisionLayer[tileY][tileX];
    return tileId >= 0; // Tile não vazio é colisível
}
*/