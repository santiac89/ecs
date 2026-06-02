#pragma once

struct PatrolComponent {
    float directionX;
    float directionY;
    float speed = 200;
    float seconds = 0;
    float update_every = 0.1f;
};
