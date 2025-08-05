#include "player.h"
#include "game.h"
#include "texture.h"

constexpr std::string_view IMG_PATH{"sheet.png"};

constexpr int SPEED{(250 + 300) / 2};

Player::Player(SDL_Renderer *renderer)
    : Entity{}
    , texture_{new Texture{renderer}}
    , collisionBox_{0, 0, PLAYER_WIDTH, PLAYER_HEIGHT}
    , velocity_{}
    , entityType_{EntityType::Unknwon}
{
    texture_->loadFromFile(IMG_PATH.data());
    if (entityType_ == EntityType::AI)
        velocity_ = SDL_Point{SPEED, SPEED};
}

void Player::handleEvents(SDL_Event &e)
{
    if (entityType_ != EntityType::Player)
        return;

    if (e.type == SDL_EVENT_KEY_DOWN and not e.key.repeat)
    {
        switch (e.key.key)
        {
        case SDLK_A:
            velocity_.x -= SPEED;
            break;
        case SDLK_D:
            velocity_.x += SPEED;
            break;
        case SDLK_W:
            velocity_.y -= SPEED;
            break;
        case SDLK_S:
            velocity_.y += SPEED;
            break;
        }
    }
    else if (e.type == SDL_EVENT_KEY_UP and not e.key.repeat)
    {
        switch (e.key.key)
        {
        case SDLK_A:
            velocity_.x += SPEED;
            break;
        case SDLK_D:
            velocity_.x -= SPEED;
            break;
        case SDLK_W:
            velocity_.y += SPEED;
            break;
        case SDLK_S:
            velocity_.y -= SPEED;
            break;
        }
    }
}

void Player::update(float dt)
{
    if (entityType_ == EntityType::AI)
    {
        velocity_.y += SPEED * dt;
        if (collisionBox_.y < 0 or collisionBox_.y + collisionBox_.h >= Game::SCREEN_HEIGHT)
            velocity_.y *= -1;
    }

    collisionBox_.x += velocity_.x * dt;
    collisionBox_.y += velocity_.y * dt;

    if (collisionBox_.x < 0)
        collisionBox_.x = 0;
    else if (collisionBox_.x + collisionBox_.w >= Game::SCREEN_WIDTH)
        collisionBox_.x = Game::SCREEN_WIDTH - collisionBox_.w;

    if (collisionBox_.y < 0)
        collisionBox_.y = 0;
    else if (collisionBox_.y + collisionBox_.h >= Game::SCREEN_HEIGHT)
        collisionBox_.y = Game::SCREEN_HEIGHT - collisionBox_.h;
}

void Player::render(SDL_Renderer *renderer)
{
    SDL_FRect clip{0.f, 0.f, static_cast<float>(PLAYER_WIDTH), static_cast<float>(PLAYER_HEIGHT)};
    texture_->render(static_cast<float>(collisionBox_.x),
                     static_cast<float>(collisionBox_.y),
                     &clip);
}

void Player::destroy()
{
    texture_->destroy();
    delete texture_;
    texture_ = nullptr;
}

void Player::setPosition(SDL_Point position)
{
    collisionBox_.x = position.x;
    collisionBox_.y = position.y;
}

SDL_Point Player::position() const
{
    return {collisionBox_.x, collisionBox_.y};
}

void Player::setEntityType(EntityType newEntityType)
{
    entityType_ = newEntityType;
}

EntityType Player::entityType() const
{
    return entityType_;
}

SDL_Rect Player::collisionBox() const
{
    return collisionBox_;
}

void Player::onCollision(Entity *other)
{
    if (other->entityType() == EntityType::Ball)
    {
        SDL_Log("Collision against Ball!\n");
    }
}
