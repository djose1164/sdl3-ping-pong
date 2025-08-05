#include "game.h"

#include "entity.h"

Game::Game()
    : quit_{}
    , renderer_{}
    , window_{}
    , entities_{}
{}

Game::~Game()
{
    SDL_DestroyWindow(window_);
    window_ = nullptr;
    SDL_DestroyRenderer(renderer_);
    renderer_ = nullptr;

    for (auto e : entities_)
    {
        e->destroy();
        delete e;
        e = nullptr;
    }

    close();
}

bool Game::init()
{
    if (not SDL_Init(SDL_INIT_VIDEO))
    {
        SDL_Log("Could not initialize SDL! SDL error: %s\n", SDL_GetError());
        return false;
    }

    if (not SDL_CreateWindowAndRenderer(TITLE.data(),
                                        SCREEN_WIDTH,
                                        SCREEN_HEIGHT,
                                        0,
                                        &window_,
                                        &renderer_))
    {
        SDL_Log("Could not create window! SDL error: %s\n", SDL_GetError());
        return false;
    }

    return true;
}

void Game::loadMedia() {}

void Game::close()
{
    SDL_Quit();
}

void Game::handleEvents(SDL_Event &e)
{
    if (e.type == SDL_EVENT_QUIT)
        quit_ = true;
    for (const auto entity : entities_)
        entity->handleEvents(e);
}

void Game::update(float dt)
{
    for (const auto e : entities_)
        e->update(dt);
    checkCollisions();
}

void Game::render()
{
    // Draw background
    SDL_SetRenderDrawColor(renderer_, 0x00, 0x00, 0xff, 0xff);
    SDL_RenderClear(renderer_);

    // Draw entities
    for (const auto e : entities_)
        e->render(renderer_);

    // Show everything
    SDL_RenderPresent(renderer_);
}

bool Game::running() const
{
    return not quit_;
}

void Game::addEntity(Entity *e)
{
    entities_.push_back(e);
}

void Game::checkCollisions()
{
    for (auto e : entities_)
    {
        const auto &box{e->collisionBox()};
        SDL_assert(box.x + box.w);
        SDL_assert(box.y + box.h);
    }

    for (int i{}; i < entities_.size(); ++i)
    {
        for (int j{i + 1}; j < entities_.size(); ++j)
        {
            auto entityA{entities_[i]};
            auto entityB{entities_[j]};

            if (checkCollision(entityA->collisionBox(), entityB->collisionBox()))
            {
                entityA->onCollision(entityB);
                entityB->onCollision(entityA);
                SDL_Log("Collision happened!\n");
            }
        }
    }
}

bool Game::checkCollision(SDL_Rect a, SDL_Rect b)
{
    int aMinX{a.x};
    int aMaxX{a.x + a.w};
    int aMinY{a.y};
    int aMaxY{a.y + a.h};

    int bMinX{b.x};
    int bMaxX{b.x + b.w};
    int bMinY{b.y};
    int bMaxY{b.y + b.h};

    // Is left side of A to the right of B
    if (aMinX >= bMaxX)
        return false;

    // Is the right side of A to the left of B
    if (aMaxX <= bMinX)
        return false;
    // Is the upper side of A below B
    if (aMinY >= bMaxY)
        return false;
    // Is the bottom side of A upper B
    if (aMaxY <= bMinY)
        return false;

    // If none, it must be colliding
    return true;
}

SDL_Renderer *Game::renderer() const
{
    return renderer_;
}
