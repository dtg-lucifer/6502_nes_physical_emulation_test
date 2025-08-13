#include <SDL2/SDL.h>

#include <cstring>
#include <iostream>
#include <string>

#include "cartridge.h"
#include "nes.h"

static void sdl_die(const char* msg) {
    std::cerr << msg << " : " << SDL_GetError() << "\n";
    std::exit(1);
}

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: nes <rom.nes>\n";
        return 1;
    }

    RomImage rom;
    std::string err;
    if (!load_ines(argv[1], rom, err)) {
        std::cerr << "ROM load error: " << err << "\n";
        return 1;
    }
    auto mapper = create_mapper_from_ines(rom);
    if (!mapper) {
        std::cerr << "Unsupported mapper: " << rom.mapper << "\n";
        return 1;
    }

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS | SDL_INIT_GAMECONTROLLER) < 0) sdl_die("SDL_Init failed");
    SDL_Window* win =
        SDL_CreateWindow("NES Skeleton", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 768, 720, SDL_WINDOW_SHOWN);
    if (!win) sdl_die("SDL_CreateWindow");
    SDL_Renderer* ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!ren) sdl_die("SDL_CreateRenderer");
    SDL_RenderSetLogicalSize(ren, 256, 240);
    SDL_Texture* tex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, 256, 240);
    if (!tex) sdl_die("SDL_CreateTexture");

    NES nes;
    nes.load_cartridge(mapper, rom);
    nes.reset();

    bool running = true;
    uint32_t last_ticks = SDL_GetTicks();
    while (running) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) running = false;
            if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE) running = false;
            // TODO: map keys to controller bits and write to nes.apu->pad1 on strobe
        }

        // Run a frame's worth of cycles approximately
        // Drive with PPU ticks; when a frame completes, present
        nes.tick();
        if (nes.ppu->frame_ready()) {
            // Upload framebuffer
            void* pixels;
            int pitch;
            SDL_LockTexture(tex, nullptr, &pixels, &pitch);
            const uint32_t* src = nes.ppu->frame();
            for (int y = 0; y < 240; ++y) {
                std::memcpy((uint8_t*)pixels + y * pitch, src + y * 256, 256 * 4);
            }
            SDL_UnlockTexture(tex);
            SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);  // black
            SDL_RenderClear(ren);
            SDL_RenderCopy(ren, tex, nullptr, nullptr);
            SDL_RenderPresent(ren);
            nes.ppu->consume_frame();
        }

        // simple throttle
        uint32_t now = SDL_GetTicks();
        if (now - last_ticks < 1) SDL_Delay(1);
        last_ticks = now;
    }

    SDL_DestroyTexture(tex);
    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}
