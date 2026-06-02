#pragma once

struct Camera {
    float x;
    float y;
    float width;
    float height;
    float offsetX;
    float offsetY;
    float zoom;

    Camera(float _width, float _height) {
        x = 0;
        y = 0;
        width = _width;
        height = _height;
        offsetX = width / 2;
        offsetY = height / 2;
        zoom = 2;
    }

    float getCameraMinX() {
        return x - offsetX;
    }

    float getCameraMinY() {
        return y - offsetY;
    }

    float getCameraMaxX() {
        return x + offsetX;
    }

    float getCameraMaxY() {
        return y + offsetY;
    }

    float WorldToScreenX(float x) {
        return (x - this->x + this->offsetX) * this->zoom;
    }

    float WorldToScreenY(float y) {
        return (y - this->y + this->offsetY) * this->zoom;
    }

    bool IsVisible(float x, float y) {
        return (x > this->getCameraMinX() - 64 && x < this->getCameraMaxX() + 64 && y > this->getCameraMinY() - 64 && y < this->getCameraMaxY() + 64);
    }
};