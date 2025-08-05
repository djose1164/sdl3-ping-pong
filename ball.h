#ifndef BALL_H
#define BALL_H

#include "entity.h"

class Texture;
class Ball : public Entity
{
public:
    explicit Ball(SDL_Renderer *renderer);

    // Entity interface
    void handleEvents(SDL_Event &e) override;
    void update(float deltatime) override;
    void render(SDL_Renderer *renderer) override;
    void destroy() override;
    EntityType entityType() const override;

    void setPosition(SDL_Point position);
    SDL_Point position() const;

    SDL_Rect collisionBox() const override;

    void onCollision(Entity *other) override;

    static constexpr int BALL_SIZE{50};

private:
    int width_;
    int height_;
    Texture *texture_;
    SDL_Rect collisionBox_;
    SDL_Point velocity_;
};

#endif // BALL_H
