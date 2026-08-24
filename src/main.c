#define SDL_MAIN_USE_CALLBACKS 1

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_ttf/SDL_ttf.h>

static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;

static TTF_Font *font = NULL;
static SDL_Texture *text_texture1 = NULL;
static SDL_Texture *text_texture2 = NULL;
static SDL_Texture *text_texture3 = NULL;

// Logical reference resolution
#define LOGICAL_WIDTH 1080.0f
#define LOGICAL_HEIGHT 1920.0f

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    if (!SDL_SetHint(SDL_HINT_MAIN_CALLBACK_RATE, "60"))
    {
        SDL_Log("Failed to set a frame rate: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!TTF_Init())
    {
        SDL_Log("Couldn't initialize TTF: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!SDL_CreateWindowAndRenderer("SDL3 TTF Text", 0, 0,
        SDL_WINDOW_FULLSCREEN | SDL_WINDOW_HIGH_PIXEL_DENSITY, &window, &renderer))
    {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    SDL_SetRenderLogicalPresentation(renderer, (int)LOGICAL_WIDTH,
        (int)LOGICAL_HEIGHT, SDL_LOGICAL_PRESENTATION_LETTERBOX);

    // 1. Increased font size from 64.0f to 120.0f for high-density logical resolution
    font = TTF_OpenFont("fonts/LiberationSans-Regular.ttf", 120.0f);
    if (!font)
    {
        SDL_Log("Failed to load font: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    SDL_Color white = { 255, 255, 255, 255 };
    SDL_Color cyan  = { 0, 255, 255, 255 };
    SDL_Color gold  = { 255, 215, 0, 255 };

    SDL_Surface *surf1 = TTF_RenderText_Blended(font, "Left Text", 0, white);
    SDL_Surface *surf2 = TTF_RenderText_Blended(font, "Right Text", 0, cyan);
    SDL_Surface *surf3 = TTF_RenderText_Blended(font, "Large Center Text", 0, gold);

    if (!surf1 || !surf2 || !surf3)
    {
        SDL_Log("Failed to render text surface: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    text_texture1 = SDL_CreateTextureFromSurface(renderer, surf1);
    text_texture2 = SDL_CreateTextureFromSurface(renderer, surf2);
    text_texture3 = SDL_CreateTextureFromSurface(renderer, surf3);

    SDL_DestroySurface(surf1);
    SDL_DestroySurface(surf2);
    SDL_DestroySurface(surf3);

    if (!text_texture1 || !text_texture2 || !text_texture3)
    {
        SDL_Log("Failed to create texture from surface: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    SDL_SetTextureScaleMode(text_texture1, SDL_SCALEMODE_LINEAR);
    SDL_SetTextureScaleMode(text_texture2, SDL_SCALEMODE_LINEAR);
    SDL_SetTextureScaleMode(text_texture3, SDL_SCALEMODE_LINEAR);

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    if (event->type == SDL_EVENT_QUIT)
    {
        return SDL_APP_SUCCESS;
    }
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate)
{
    SDL_SetRenderDrawColor(renderer, 38, 43, 51, 255);
    SDL_RenderClear(renderer);

    float w1 = 0.0f, h1 = 0.0f;
    SDL_GetTextureSize(text_texture1, &w1, &h1);
    
    float w2 = 0.0f, h2 = 0.0f;
    SDL_GetTextureSize(text_texture2, &w2, &h2);

    float w3 = 0.0f, h3 = 0.0f;
    SDL_GetTextureSize(text_texture3, &w3, &h3);

    // Apply a scale factor so rendered textures fit in portrait mode
    float scale = 0.45f;

    float render_w1 = w1 * scale;
    float render_h1 = h1 * scale;
    float render_w2 = w2 * scale;
    float render_h2 = h2 * scale;

    // Position "Left Text" near left edge
    SDL_FRect rect1 = { 80.0f, 300.0f, render_w1, render_h1 };
    SDL_RenderTexture(renderer, text_texture1, NULL, &rect1);

    // Position "Right Text" near right edge
    float right_x = LOGICAL_WIDTH - render_w2 - 80.0f;
    SDL_FRect rect2 = { right_x, 300.0f, render_w2, render_h2 };
    SDL_RenderTexture(renderer, text_texture2, NULL, &rect2);

    // Center "Large Center Text" horizontally across canvas
    float render_w3 = w3 * 0.75f;
    float render_h3 = h3 * 0.75f;
    float center_x = (LOGICAL_WIDTH - render_w3) / 2.0f;
    SDL_FRect rect3 = { center_x, 800.0f, render_w3, render_h3 };
    SDL_RenderTexture(renderer, text_texture3, NULL, &rect3);

    SDL_RenderPresent(renderer);
    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    if (text_texture1) SDL_DestroyTexture(text_texture1);
    if (text_texture2) SDL_DestroyTexture(text_texture2);
    if (text_texture3) SDL_DestroyTexture(text_texture3);

    if (font)
    {
        TTF_CloseFont(font);
        font = NULL;
    }

    TTF_Quit();
}
