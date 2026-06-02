#pragma once

struct WeaponComponent {
    float fireRate = 1;  // bullets per second
    float damage;
    float bulletVelocity;
    float ticks = 0;

    bool CanFire(float deltaTime) {
       this->ticks += deltaTime;

        if (this->ticks >= (1 / this->fireRate)) {
            this->ticks = 0;
            return true;
        }

        return false;
    }
};