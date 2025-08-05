#ifndef GAME_H
#define GAME_H

#include <SDL3/SDL.h>
#include <string_view>
#include <vector>

class Entity;
class Game
{
public:
    Game();
    ~Game();

    bool init();

    static void loadMedia();

    void close();

    void handleEvents(SDL_Event &e);

    void update(float dt);

    void render();

    bool running() const;

    void addEntity(Entity *e);

    void checkCollisions();

    static constexpr int SCREEN_WIDTH{600};
    static constexpr int SCREEN_HEIGHT{480};
    static constexpr std::string_view TITLE{"Ping Pong"};

    SDL_Renderer *renderer() const;

private:
    bool checkCollision(SDL_Rect a, SDL_Rect b);

    bool quit_;

    SDL_Renderer *renderer_;
    SDL_Window *window_;

    std::vector<Entity *> entities_;
};

#endif // GAME_H
