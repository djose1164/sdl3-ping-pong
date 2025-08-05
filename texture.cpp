#include "texture.h"
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

Texture::Texture(SDL_Renderer *renderer)
    : width_{}
    , height_{}
    , texture_{}
    , renderer_{renderer}
{}

Texture::~Texture()
{
    destroy();
}

bool Texture::loadFromFile(const std::string &path)
{
    // Make sure we have no previous texture
    destroy();

    SDL_Surface *surface{IMG_Load(path.c_str())};
    if (not surface)
    {
        SDL_Log("Could not load %s! SDL_image error: %s", path.c_str(), SDL_GetError());
        return false;
    }

    if (texture_ = SDL_CreateTextureFromSurface(renderer_, surface); not texture_)
    {
        SDL_Log("Could not create texture from surface! SDL error: %s", SDL_GetError());
        SDL_DestroySurface(surface);
        return false;
    }

    width_ = surface->w;
    height_ = surface->h;
    SDL_DestroySurface(surface);

    return texture_ != nullptr;
}

void Texture::destroy()
{
    SDL_DestroyTexture(texture_);
    texture_ = nullptr;

    width_ = height_ = 0;
}

void Texture::render(float x, float y, SDL_FRect *clip)
{
    SDL_FRect dstrect{x, y, static_cast<float>(width_), static_cast<float>(height_)};

    if (clip)
    {
        dstrect.w = clip->w;
        dstrect.h = clip->h;
    }
    SDL_RenderTexture(renderer_, texture_, clip, &dstrect);
}
