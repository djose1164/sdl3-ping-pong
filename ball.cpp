#include "ball.h"
#include "game.h"
#include "texture.h"

constexpr std::string_view IMG_PATH{"sheet.png"};
// Paddle's width
static constexpr int PLAYER_WIDTH{15};
static constexpr int SPEED{300};

Ball::Ball(SDL_Renderer *renderer)
    : Entity{}
    , width_{BALL_SIZE}
    , height_{BALL_SIZE}
    , texture_{new Texture{renderer}}
    , collisionBox_{0, 0, BALL_SIZE, BALL_SIZE}
    , velocity_{SPEED, SPEED}
{
    texture_->loadFromFile(IMG_PATH.data());

    int randomNum{SDL_rand(2)};
    if (randomNum == 0)
    {
        velocity_.x *= -1;
        velocity_.y *= 1;
    }
    else if (randomNum == 1)
    {
        velocity_.x *= 1;
        velocity_.y *= -1;
    }
}

void Ball::handleEvents(SDL_Event &e) {}

void Ball::update(float deltatime)
{
    collisionBox_.x += velocity_.x * deltatime;
    collisionBox_.y += velocity_.y * deltatime;

    if (collisionBox_.x < 0 or collisionBox_.x + BALL_SIZE >= Game::SCREEN_WIDTH)
        velocity_.x *= -1;
    else if (collisionBox_.y < 0 or collisionBox_.y + BALL_SIZE >= Game::SCREEN_HEIGHT)
        velocity_.y *= -1;
}

void Ball::render(SDL_Renderer *renderer)
{
    const float ballSize{static_cast<float>(BALL_SIZE)};
    SDL_FRect clip{static_cast<float>(PLAYER_WIDTH), 0.f, ballSize, ballSize};
    texture_->render(collisionBox_.x, collisionBox_.y, &clip);
}

void Ball::destroy()
{
    texture_->destroy();
    delete texture_;
    texture_ = nullptr;
}

EntityType Ball::entityType() const
{
    return EntityType::Ball;
}

void Ball::setPosition(SDL_Point position)
{
    collisionBox_.x = position.x;
    collisionBox_.y = position.y;
}

SDL_Point Ball::position() const
{
    return {collisionBox_.x, collisionBox_.y};
}

SDL_Rect Ball::collisionBox() const
{
    return collisionBox_;
}

void Ball::onCollision(Entity *other)
{
    const auto &playerBox{other->collisionBox()};
    SDL_Log("Handing collision against player!\n");
    velocity_.x *= -1;

    const float playerCenterY{(playerBox.y + playerBox.h) / 2.f};

    if (collisionBox_.y + collisionBox_.h > playerCenterY)
        velocity_.y = -.75f *SPEED;
    else
        velocity_.y = .75f *SPEED;

}
