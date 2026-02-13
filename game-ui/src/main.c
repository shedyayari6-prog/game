#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>

typedef enum {
    SCREEN_MENU,
    SCREEN_SECOND
} Screen;

typedef struct {
    SDL_Rect rect;
    int hovered;
    const char* label;
} Button;

// Function to render text on a button
void renderButtonText(SDL_Renderer* renderer, TTF_Font* font, Button* button) {
    SDL_Color color = { 255, 255, 255, 255 };
    SDL_Surface* surface = TTF_RenderText_Solid(font, button->label, color);
    if (!surface) return;
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_Rect dst = { button->rect.x + 10, button->rect.y + 10, surface->w, surface->h };
    SDL_FreeSurface(surface);
    SDL_RenderCopy(renderer, texture, NULL, &dst);
    SDL_DestroyTexture(texture);
}

int main(int argc, char* argv[]) {

    // Init SDL
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0) {
        printf("SDL_Init Error: %s\n", SDL_GetError());
        return 1;
    }

    // Init SDL_image
    if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG)) {
        printf("IMG_Init Error: %s\n", IMG_GetError());
        SDL_Quit();
        return 1;
    }

    // Init SDL_mixer
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        printf("Mix_OpenAudio Error: %s\n", Mix_GetError());
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    // Init SDL_ttf
    if (TTF_Init() != 0) {
        printf("TTF_Init Error: %s\n", TTF_GetError());
        Mix_CloseAudio();
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
        "Game Menu",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        800, 600,
        SDL_WINDOW_SHOWN
    );
    // Load icon
SDL_Surface* icon = IMG_Load("assets/images/icon.png");
if (!icon) {
    printf("Icon load error: %s\n", IMG_GetError());
} else {
    SDL_SetWindowIcon(window, icon);
    SDL_FreeSurface(icon);
}


    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    // Load backgrounds
    SDL_Texture* bgMenu   = IMG_LoadTexture(renderer, "assets/images/background.png");
    SDL_Texture* bgSecond = IMG_LoadTexture(renderer, "assets/images/background2.png");

    // Load music and sounds
    Mix_Music* bgMusic   = Mix_LoadMUS("assets/sounds/fly.mp3");
    Mix_Chunk* hoverSnd  = Mix_LoadWAV("assets/sounds/select.mp3");
    Mix_Chunk* clickSnd  = Mix_LoadWAV("assets/sounds/squishing.mp3");
    Mix_PlayMusic(bgMusic, -1);

    // Load font
    TTF_Font* font = TTF_OpenFont("assets/fonts/Roboto-Regular.ttf", 24);
    if (!font) printf("TTF_OpenFont Error: %s\n", TTF_GetError());

    // Buttons
    Button mono  = { {220, 300, 160, 60}, 0, "Mono Joueur" };
    Button multi = { {420, 300, 160, 60}, 0, "Multi Joueur" };

    Button b1 = { {150, 200, 200, 60}, 0, "Option 1" };
    Button b2 = { {450, 200, 200, 60}, 0, "Option 2" };
    Button b3 = { {150, 300, 200, 60}, 0, "Option 3" };
    Button b4 = { {450, 300, 200, 60}, 0, "Option 4" };
    Button back = { {700, 20, 80, 40}, 0, "Back" }; // top-left, smaller

    Screen currentScreen = SCREEN_MENU;

    int running = 1;
    SDL_Event e;

    while (running) {
        int mx, my;
        SDL_GetMouseState(&mx, &my);

        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) running = 0;

            if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {

                if (currentScreen == SCREEN_MENU) {
                    if ((mx >= mono.rect.x && mx <= mono.rect.x + mono.rect.w &&
                         my >= mono.rect.y && my <= mono.rect.y + mono.rect.h) ||
                        (mx >= multi.rect.x && mx <= multi.rect.x + multi.rect.w &&
                         my >= multi.rect.y && my <= multi.rect.y + multi.rect.h)) {

                        Mix_PlayChannel(-1, clickSnd, 0);
                        currentScreen = SCREEN_SECOND;
                    }
                } else if (currentScreen == SCREEN_SECOND) {
                    if (mx >= back.rect.x && mx <= back.rect.x + back.rect.w &&
                        my >= back.rect.y && my <= back.rect.y + back.rect.h) {

                        Mix_PlayChannel(-1, clickSnd, 0);
                        currentScreen = SCREEN_MENU;
                    }
                }
            }
        }

        SDL_RenderClear(renderer);

        if (currentScreen == SCREEN_MENU) {
            SDL_RenderCopy(renderer, bgMenu, NULL, NULL);
            Button* buttons[2] = { &mono, &multi };

            for (int i = 0; i < 2; i++) {
                Button* b = buttons[i];
                int inside = mx >= b->rect.x && mx <= b->rect.x + b->rect.w &&
                             my >= b->rect.y && my <= b->rect.y + b->rect.h;

                if (inside && !b->hovered) {
                    Mix_PlayChannel(-1, hoverSnd, 0);
                    b->hovered = 1;
                }
                if (!inside) b->hovered = 0;

                SDL_SetRenderDrawColor(renderer, b->hovered ? 200 : 100, 100, 100, 255);
                SDL_RenderFillRect(renderer, &b->rect);
                renderButtonText(renderer, font, b);
            }

        } else if (currentScreen == SCREEN_SECOND) {
            SDL_RenderCopy(renderer, bgSecond, NULL, NULL);
            Button* buttons[4] = { &b1, &b2, &b3, &b4 };

            for (int i = 0; i < 4; i++) {
                Button* b = buttons[i];
                int inside = mx >= b->rect.x && mx <= b->rect.x + b->rect.w &&
                             my >= b->rect.y && my <= b->rect.y + b->rect.h;

                if (inside && !b->hovered) {
                    Mix_PlayChannel(-1, hoverSnd, 0);
                    b->hovered = 1;
                }
                if (!inside) b->hovered = 0;

                SDL_SetRenderDrawColor(renderer, b->hovered ? 180 : 90, 90, 90, 255);
                SDL_RenderFillRect(renderer, &b->rect);
                renderButtonText(renderer, font, b);
            }

            // Render back button
            int insideBack = mx >= back.rect.x && mx <= back.rect.x + back.rect.w &&
                             my >= back.rect.y && my <= back.rect.y + back.rect.h;

            if (insideBack && !back.hovered) {
                Mix_PlayChannel(-1, hoverSnd, 0);
                back.hovered = 1;
            }
            if (!insideBack) back.hovered = 0;

            SDL_SetRenderDrawColor(renderer, back.hovered ? 255 : 200, 0, 0, 255);
            SDL_RenderFillRect(renderer, &back.rect);
            renderButtonText(renderer, font, &back);
        }

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    Mix_FreeChunk(hoverSnd);
    Mix_FreeChunk(clickSnd);
    Mix_FreeMusic(bgMusic);

    SDL_DestroyTexture(bgMenu);
    SDL_DestroyTexture(bgSecond);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    TTF_CloseFont(font);
    TTF_Quit();
    Mix_CloseAudio();
    IMG_Quit();
    SDL_Quit();

    return 0;
}

