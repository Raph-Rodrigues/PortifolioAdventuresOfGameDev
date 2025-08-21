#ifndef CAMERACONTROLLER_HPP
#define CAMERACONTROLLER_HPP

#include <raylib.h>

class CameraController {
public:
    CameraController(int screenWidth, int screenHeight, float zoom = 1.0f);
    void Update(Vector2 target, Rectangle worldBounds);
    void BeginMode() const;
    void EndMode() const;
    void SetZoom(float zoom);

    Camera2D GetCamera() const {return camera;}

private:
    Camera2D camera;
    int screenWidth, screenHeight;
};



#endif //CAMERACONTROLLER_HPP
