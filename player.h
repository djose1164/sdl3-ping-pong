#ifndef PLAYER_H
#define PLAYER_H

#include "entity.h"

class Texture;
class Player : public Entity
{
public:
    explicit Player(SDL_Renderer *renderer);

    // Entity interface
    void handleEvents(SDL_Event &e) override;
    void update(float dt) override;
    void render(SDL_Renderer *renderer) override;
    void destroy() override;

    void setPosition(SDL_Point position);
    SDL_Point position() const;

    void setEntityType(EntityType newEntityType);
    EntityType entityType() const override;

    SDL_Rect collisionBox() const override;

    void onCollision(Entity *other) override;

    static constexpr int PLAYER_WIDTH{15};
    static constexpr int PLAYER_HEIGHT{64};

private:
    Texture *texture_;
    SDL_Rect collisionBox_;
    SDL_Point velocity_;
    EntityType entityType_;
};

#endif // PLAYER_H
