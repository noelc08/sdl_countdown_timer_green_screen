#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <time.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 300

SDL_Window *win;

// Function to parse the time string (e.g., "2m", "4h6m2s")
int parse_time(const char *time_str) {
    int total_seconds = 0;
    int current_value = 0;
    
    for (int i = 0; time_str[i] != '\0'; i++) {
        if (isdigit(time_str[i])) {
            current_value = current_value * 10 + (time_str[i] - '0');
        } else {
            switch (time_str[i]) {
                case 'h':
                    total_seconds += current_value * 3600;
                    break;
                case 'm':
                    total_seconds += current_value * 60;
                    break;
                case 's':
                    total_seconds += current_value;
                    break;
                default:
                    printf("Invalid character: %c\n", time_str[i]);
                    return -1;
            }
            current_value = 0;
        }
    }

    return total_seconds;
}

void countdown(SDL_Renderer *renderer, TTF_Font *font, int seconds) {
    int running = 1;
    SDL_Event e;

    Uint32 start = SDL_GetTicks();

    int winw, winh;
    SDL_GetWindowSize(win, &winw, &winh);

    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) {
                running = 0;
            }
        }

        // Calculate time left
        Uint32 now = SDL_GetTicks();
        int elapsed = (now - start) / 1000;
        int remaining = seconds - elapsed;
        if (remaining < 0) remaining = 0;

        int mins = remaining / 60;
        int secs = remaining % 60;

        // Clear green background
        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
        SDL_RenderClear(renderer);

        // Render countdown text
        char buffer[32];
        snprintf(buffer, sizeof(buffer), "Starting in: %02d:%02d", mins, secs);

        SDL_Color white = {255, 255, 255, 255};
        SDL_Surface *surface = TTF_RenderText_Solid(font, buffer, white);
        SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);

        int tw, th;
        SDL_QueryTexture(texture, NULL, NULL, &tw, &th);

        // Resize window if necessary
        if (winw < tw + 50) {
            SDL_SetWindowSize(win, tw + 50, winh);
            winw = tw + 50;
        }

        // Center the text
        SDL_Rect dst = {(winw / 2) - tw / 2, 100 - th / 2, tw, th};
        SDL_RenderCopy(renderer, texture, NULL, &dst);

        SDL_FreeSurface(surface);
        SDL_DestroyTexture(texture);

        SDL_RenderPresent(renderer);

        if (remaining <= 0) {
            running = 0;
        }

        SDL_Delay(16);
    }
}


int main(int argc, char *argv[]) {

    if (argc < 2) {
        printf("Usage: %s <time>\n", argv[0]);
        return 1;
    }

    int countdown_time = parse_time(argv[1]);
    if (countdown_time == -1) {
        return 1;
    }

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        printf("SDL_Init Error: %s\n", SDL_GetError());
        return 1;
    }

    if (TTF_Init() != 0) {
        printf("TTF_Init Error: %s\n", TTF_GetError());
        SDL_Quit();
        return 1;
    }

    win = SDL_CreateWindow("Stream Countdown", 100, 100, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);
    if (!win) {
        printf("SDL_CreateWindow Error: %s\n", SDL_GetError());
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer) {
        SDL_DestroyWindow(win);
        printf("SDL_CreateRenderer Error: %s\n", SDL_GetError());
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    // Load a specific font with SDL_ttf
    TTF_Font *font = TTF_OpenFont("assets/consolab.ttf", 80);
    if (!font) {
        printf("TTF_OpenFont Error: %s\n", TTF_GetError());
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(win);
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    countdown(renderer, font, countdown_time);

    TTF_CloseFont(font);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(win);
    TTF_Quit();
    SDL_Quit();

    printf("Stream starting now!\n");
    return 0;
}
