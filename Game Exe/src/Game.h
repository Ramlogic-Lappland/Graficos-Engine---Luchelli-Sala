#pragma once

#include "BaseGame.h"

class Game : public BaseGame
{
protected:
    void OnInit() override;
    void OnUpdate(float deltaTime) override;
    void OnCollision(Entity2D& a, Entity2D& b) override;

private:
    Sprite* knuckles = nullptr;
    Sprite* rock = nullptr;

    bool reacting = false;
    bool rockHit = false;
};
