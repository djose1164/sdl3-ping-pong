#include "ball.h"
#include "game.h"
#include "player.h"
#include <SDL3/SDL_main.h>

int main()
{
    Game game{};

    if (not game.init())
    {
        SDL_Log("Unable to initialize game!\n");
        return -1;
    }
    SDL_SetHint(SDL_HINT_LOGGING, "*=verbose");

    Player *enemy{new Player{game.renderer()}};
    enemy->setEntityType(EntityType::AI);
    enemy->setPosition(SDL_Point{Game::SCREEN_WIDTH - Player::PLAYER_WIDTH, 0});
    game.addEntity(enemy);

    Player *player{new Player{game.renderer()}};
    player->setEntityType(EntityType::Player);
    game.addEntity(player);

    Ball *ball{new Ball{game.renderer()}};
    ball->setPosition({Game::SCREEN_WIDTH / 2, Game::SCREEN_HEIGHT / 2});
    game.addEntity(ball);

    SDL_Event e;
    SDL_zero(e);
    Uint64 last_tick{};
    constexpr Uint64 nsPerSecond{1'000'000'000/60};
    while (game.running())
    {
        const Uint64 current_tick = SDL_GetTicksNS();
        const float dt{(current_tick - last_tick) / 1'000'000'000.f};
        last_tick = current_tick;

        while (SDL_PollEvent(&e))
            game.handleEvents(e);

        game.update(dt);
        game.render();

        const Uint64 elapsed{SDL_GetTicksNS() - current_tick};
        if (elapsed < nsPerSecond)
            SDL_DelayNS(nsPerSecond - elapsed);
    }

    return 0;
}
