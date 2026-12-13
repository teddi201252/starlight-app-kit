// {{APP_NAME}}: an SDL3 app for PeOS (made by new_app.py --template sdl3).
// Built with the ports SDK (CMakeLists.txt): SDL3 draws into a Starlight
// window, plays sound through PeOS's audio, reads the keyboard, the mouse
// and the game controllers. A square moves; the arrows move it too; Esc or
// the window's close button quit.
#include <SDL3/SDL.h>

#include <stdio.h>

int main(int argc, char **argv) {
    (void)argc;
    (void)argv;
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMEPAD)) {
        fprintf(stderr, "{{APP_ID}}: SDL_Init: %s\n", SDL_GetError());
        return 1;
    }
    SDL_Window *win = SDL_CreateWindow("{{APP_NAME}}", {{WIDTH}}, {{HEIGHT}}, SDL_WINDOW_RESIZABLE);
    SDL_Renderer *r = win ? SDL_CreateRenderer(win, NULL) : NULL;
    if (!r) {
        fprintf(stderr, "{{APP_ID}}: window: %s\n", SDL_GetError());
        return 1;
    }
    float x = 40.0f, y = 40.0f, dx = 2.0f;
    int running = 1;
    while (running) {
        SDL_Event ev;
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_EVENT_QUIT) running = 0;
            if (ev.type == SDL_EVENT_KEY_DOWN) {
                if (ev.key.key == SDLK_ESCAPE) running = 0;
                if (ev.key.key == SDLK_UP) y -= 10.0f;
                if (ev.key.key == SDLK_DOWN) y += 10.0f;
            }
        }
        int w = 0, h = 0;
        SDL_GetWindowSize(win, &w, &h);
        x += dx;
        if (x < 0.0f || x > (float)w - 48.0f) dx = -dx;
        SDL_SetRenderDrawColor(r, 20, 24, 36, 255);
        SDL_RenderClear(r);
        SDL_FRect sq = { x, y, 48.0f, 48.0f };
        SDL_SetRenderDrawColor(r, 89, 208, 255, 255);
        SDL_RenderFillRect(r, &sq);
        SDL_RenderPresent(r);
        SDL_Delay(16);
    }
    SDL_DestroyRenderer(r);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}
