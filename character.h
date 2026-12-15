#pragma once
#include "raylib.h"
#include <string>

class Character {
public:
    Character(Texture2D texture, float startX, float feetY, float speed, int leftKey, int rightKey,
              float Health, std::string CurState, Color tint = WHITE, float scale = 1.0f)
        : texture_(texture), speed_(speed), leftKey_(leftKey), rightKey_(rightKey), tint_(tint), health_(Health)
    {
        const bool loaded = (texture.id != 0);
        const float width  = loaded ? texture.width  * scale : 50.0f;
        const float height = loaded ? texture.height * scale : 50.0f;

        bounds_ = { startX - width / 2.0f, feetY - height, width, height };

        // Start in the state that was passed in. A name that isn't one of the four is
        // ignored, so the character simply starts as "Ready".
        SetState(CurState);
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

    float GetHealth() const { return health_; }

    // The character's current state. It is always one of these four (spelled exactly like this):
    //   "Ready"     - free to act
    //   "Stunned"   - knocked out of action for a moment
    //   "Preparing" - winding up before a hit
    //   "Hitting"   - delivering the hit
    // Other code can read it, for example: if (character.curState == "Hitting") { ... }
    std::string curState = "Ready";

    // Change the state. Only the four names above are accepted. Anything else
    // (for example a typo like "Stuned") is ignored and false is returned.
    bool SetState(const std::string& newState) {
        if (newState == "Ready" || newState == "Stunned" ||
            newState == "Preparing" || newState == "Hitting") {
            curState = newState;
            return true;
        }
        return false;
    }

private:
    Texture2D texture_;
    float speed_;
    int leftKey_;
    int rightKey_;
    Color tint_;
    float health_;
    Rectangle bounds_;
    bool facingRight_ = true;
};
