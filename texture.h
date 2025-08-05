#ifndef TEXTURE_H
#define TEXTURE_H

#include <string>

class SDL_FRect;
class SDL_Texture;
class SDL_Renderer;
class Texture
{
public:
    explicit Texture(SDL_Renderer *renderer);
    ~Texture();

    bool loadFromFile(const std::string &path);

    void destroy();

    void render(float x, float y, SDL_FRect *clip = nullptr);

private:
    int width_;
    int height_;
    SDL_Texture *texture_;
    SDL_Renderer *renderer_;
};

#endif // TEXTURE_H
