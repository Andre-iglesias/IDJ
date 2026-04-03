#include <SDL.h>
#include <SDL_ttf.h>

#include <cstdio>
#include <string>

static bool pointInRect(int x, int y, const SDL_Rect& r) {
    return x >= r.x && x < (r.x + r.w) && y >= r.y && y < (r.y + r.h);
}

static SDL_Texture* makeTextTexture(SDL_Renderer* ren, TTF_Font* font, const char* text, SDL_Color color, int& w, int& h) {
    SDL_Surface* s = TTF_RenderUTF8_Blended(font, text, color);
    if (!s) return nullptr;
    SDL_Texture* t = SDL_CreateTextureFromSurface(ren, s);
    w = s->w; h = s->h;
    SDL_FreeSurface(s);
    return t;
}

int main(int, char**) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::printf("SDL_Init Error: %s\n", SDL_GetError());
        return 1;
    }
    if (TTF_Init() != 0) {
        std::printf("TTF_Init Error: %s\n", TTF_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Window* win = SDL_CreateWindow(
        "SDL2 Menu",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        800, 600,
        SDL_WINDOW_SHOWN
    );
    if (!win) {
        std::printf("SDL_CreateWindow Error: %s\n", SDL_GetError());
        TTF_Quit(); SDL_Quit();
        return 1;
    }

    SDL_Renderer* ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!ren) ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_SOFTWARE);
    if (!ren) {
        std::printf("SDL_CreateRenderer Error: %s\n", SDL_GetError());
        SDL_DestroyWindow(win);
        TTF_Quit(); SDL_Quit();
        return 1;
    }

    // You can change this if you want another font.
    const char* fontPath = "/System/Library/Fonts/Supplemental/Arial.ttf";
    TTF_Font* font = TTF_OpenFont(fontPath, 36);
    if (!font) {
        std::printf("TTF_OpenFont Error (%s): %s\n", fontPath, TTF_GetError());
        SDL_DestroyRenderer(ren);
        SDL_DestroyWindow(win);
        TTF_Quit(); SDL_Quit();
        return 1;
    }

    SDL_Rect btn { 300, 260, 200, 70 };

    bool running = true;
    bool hover = false;

    while (running) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) running = false;

            if (e.type == SDL_MOUSEMOTION) {
                hover = pointInRect(e.motion.x, e.motion.y, btn);
            }

            if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {
                if (pointInRect(e.button.x, e.button.y, btn)) {
                    std::puts("START clicked!");
                }
            }
        }

        // Background: #1E7F4D (30,127,77)
        SDL_SetRenderDrawColor(ren, 30, 127, 77, 255);
        SDL_RenderClear(ren);

        // Button: dark golden (#B8860B) and lighter on hover
        if (hover) SDL_SetRenderDrawColor(ren, 205, 150, 30, 255);
        else       SDL_SetRenderDrawColor(ren, 184, 134, 11, 255);
        SDL_RenderFillRect(ren, &btn);

        // Border
        SDL_SetRenderDrawColor(ren, 40, 25, 0, 255);
        SDL_RenderDrawRect(ren, &btn);

        // Text
        SDL_Color textCol { 15, 10, 0, 255 };
        int tw=0, th=0;
        SDL_Texture* tex = makeTextTexture(ren, font, "START", textCol, tw, th);
        if (tex) {
            SDL_Rect dst { btn.x + (btn.w - tw)/2, btn.y + (btn.h - th)/2, tw, th };
            SDL_RenderCopy(ren, tex, nullptr, &dst);
            SDL_DestroyTexture(tex);
        }

        SDL_RenderPresent(ren);
    }

    TTF_CloseFont(font);
    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    TTF_Quit();
    SDL_Quit();
    return 0;
}