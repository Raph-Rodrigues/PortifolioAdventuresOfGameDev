#include "CameraController.hpp"
#include "raymath.h"

CameraController::CameraController(int screenWidth, int screenHeight, float zoom)
    : screenWidth(screenWidth), screenHeight(screenHeight) {

    camera.zoom = zoom;
    camera.rotation = 0;
    camera.offset = {static_cast<float>(screenWidth) / 2, static_cast<float>(screenHeight) / 2};
}

void CameraController::Update(Vector2 target, Rectangle worldBounds) {
    camera.target = target;

    Vector2 cameraMin = {
        worldBounds.x + static_cast<float>(screenWidth) / (2 * camera.zoom),
        worldBounds.y + static_cast<float>(screenHeight) / (2 * camera.zoom)
    };

    Vector2 cameraMax = {
        worldBounds.x + worldBounds.width - cameraMin.x,
        worldBounds.y + worldBounds.height - cameraMin.y
    };

    camera.target.x = Clamp(target.x, cameraMin.x, cameraMax.x);
    camera.target.y = Clamp(target.y, cameraMin.y, cameraMax.y);
}

void CameraController::BeginMode() const {
    BeginMode2D(camera);
}

void CameraController::EndMode() const {
    EndMode2D();
}

void CameraController::SetZoom(float zoom) {
    camera.zoom = zoom;
}
