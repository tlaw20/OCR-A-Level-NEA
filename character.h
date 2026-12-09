#pragma once
#include "raylib.h"
#include "string"

class Character {
public:
    Character(Texture2D texture, float startX, float feetY, float speed, int leftKey, int rightKey, Color tint = WHITE, float scale = 1.0f, float Health, string CurState,)
        : texture_(texture), speed_(speed), leftKey_(leftKey), rightKey_(rightKey), tint_(tint)
    {
        const bool loaded = (texture.id != 0); 
        const float width  = loaded ? texture.width  * scale : 50.0f;
        const float height = loaded ? texture.height * scale : 50.0f;

        bounds_ = { startX - width / 2.0f, feetY - height, width, height };
    }

    void Update(float dt, float gameWidth) {
        float direction = 0.0f;
        if (IsKeyDown(leftKey_))  direction -= 1.0f;
        if (IsKeyDown(rightKey_)) direction += 1.0f;

        if (direction > 0.0f) facingRight_ = true;
        if (direction < 0.0f) facingRight_ = false;

        bounds_.x += direction * speed_ * dt;

        if (bounds_.x < 0) bounds_.x = 0;
        if (bounds_.x + bounds_.width > gameWidth) bounds_.x = gameWidth - bounds_.width;
    }

    void Draw() const {
        if (texture_.id != 0) {
            Rectangle source = {
                0.0f, 0.0f,
                facingRight_ ? (float)texture_.width : -(float)texture_.width,
                (float)texture_.height
            };
            DrawTexturePro(texture_, source, bounds_, Vector2{ 0.0f, 0.0f }, 0.0f, tint_);
        } else {
            DrawRectangleRec(bounds_, BLUE);
        }
    }


    Rectangle GetBounds() const { return bounds_; }

private:
    Texture2D texture_;
    float speed_;
    int leftKey_;
    int rightKey_;
    Color tint_;
    Rectangle bounds_;           
    bool facingRight_ = true;    
};
