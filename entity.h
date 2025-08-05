#ifndef ENTITY_H
#define ENTITY_H

#include <SDL3/SDL_events.h>

enum class EntityType
{
    Player,
    AI,
    Ball,
    Unknwon
};

class SDL_Renderer;
class Entity
{
public:
    virtual ~Entity() = default;

    virtual void handleEvents(SDL_Event &e) = 0;
    virtual void update(float deltatime) = 0;
    virtual void render(SDL_Renderer *renderer) = 0;

    virtual void destroy() = 0;

    virtual EntityType entityType() const = 0;

    virtual SDL_Rect collisionBox() const = 0;

    virtual void onCollision(Entity *other) = 0;
};

#endif // ENTITY_H
