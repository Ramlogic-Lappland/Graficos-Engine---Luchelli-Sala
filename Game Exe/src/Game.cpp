#include "Game.h"

#include <cmath>
#include <iostream>
#include <vector>

void Game::OnInit()
{
    GetCamera().SetPosition(0.0f, 0.0f);
    GetCamera().SetVerticalSize(3.5f);

    rock = CreateSprite("res/sprites/Rock.jfif");
    if (!rock)
    {
        std::cerr << "Could not create rock sprite!\n";
        return;
    }
    rock->SetSourceRect(78, 18, 90, 74);

    rock->SetPosition(1.5f, 0.0f);

    float rockHeight = 1.0f;
    float rockWidth = (90.0f / 74.0f) * rockHeight;
    rock->SetScale(rockWidth, rockHeight);

    rock->SetCollisionEnabled(true);
    rock->SetCollisionBox(1.0f, 1.0f);
    rock->SetStaticCollider(false);
    rock->SetWeight(1.0f);

    knuckles = CreateSprite("res/sprites/Knuckles_Sprite_Sheet.png");
    const std::vector<glm::ivec4> walkFrames =
    {
        {  0, 44, 34, 40 }, { 34, 44, 37, 40 },
        { 73, 44, 46, 40 }, {122, 44, 42, 40 },
        {172, 44, 33, 40 }, {206, 44, 35, 40 },
        {244, 44, 46, 40 }, {290, 44, 42, 40 }
    };

    const std::vector<glm::ivec4> spinFrames =
    {
        {  0, 132, 33, 35 }, { 33, 132, 32, 35 },
        { 65, 132, 32, 35 }, { 97, 132, 32, 35 },
        {129, 132, 32, 35 }, {161, 132, 32, 35 }
    };

 
    const std::vector<glm::ivec4> hitFrames =
    {
        {424, 87, 36, 40 }, {463, 87, 32, 40 },
        {497, 87, 33, 40 }, {531, 87, 32, 40 }
    };

    knuckles->SetSourceRect(0, 0, 37, 42) &&
    knuckles->AddRectAnimation("Walk", walkFrames, 10.0f, true) &&
    knuckles->AddRectAnimation("Spin", spinFrames, 12.0f, true) &&
    knuckles->AddRectAnimation("Hit", hitFrames, 8.0f, false);


    knuckles->SetPosition(-1.6f, 0.0f);
    knuckles->SetScale(1.0f, 1.0f);
    knuckles->SetCollisionEnabled(true);
    knuckles->SetCollisionBox(1.0f, 1.0f);
    knuckles->SetWeight(1.0f);
}

void Game::OnUpdate(float deltaTime)
{

    if (reacting)
    {
        if (knuckles->IsAnimationFinished())
        {
            reacting = false;
            knuckles->StopAnimation();
        }
        return;
    }

    float dx = 0.0f;
    float dy = 0.0f;

    if (GetKey(Key::A)) dx -= 1.0f;
    if (GetKey(Key::D)) dx += 1.0f;
    if (GetKey(Key::S)) dy -= 1.0f;
    if (GetKey(Key::W)) dy += 1.0f;

    bool moving = (dx != 0.0f || dy != 0.0f);
    bool spinning = GetKey(Key::Space);

    if (moving)
    {
        float length = std::sqrt(dx * dx + dy * dy);
        dx /= length;
        dy /= length;

        float speed = spinning ? 3.0f : 1.8f;
        knuckles->SetPosition(knuckles->GetPosX() + dx * speed * deltaTime, knuckles->GetPosY() + dy * speed * deltaTime);
    }

    if (spinning)
        knuckles->PlayAnimation("Spin");
    else if (moving)
        knuckles->PlayAnimation("Walk");
    else
        knuckles->StopAnimation();
}

void Game::OnCollision(Entity2D& a, Entity2D& b)
{
    if (!knuckles || !rock || rockHit)
        return;

    bool touchedRock = (&a == knuckles && &b == rock) || (&a == rock && &b == knuckles);

    if (touchedRock)
    {
        rockHit = true;
        reacting = true;
        knuckles->PlayAnimation("Hit", true);
    }
}
