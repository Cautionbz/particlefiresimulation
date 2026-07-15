#include "Screen.h"
#include <iostream>
using namespace std;

namespace pfs {
    Screen::Screen() {
        m_window = nullptr;
        m_renderer = nullptr;
        m_texture = nullptr;
        m_buffer1 = nullptr;
        m_buffer2 = nullptr;

    }
    int Screen::init() {
        if (!SDL_Init(SDL_INIT_VIDEO)) {
            return 1;
        }
        m_window = SDL_CreateWindow("Particle Fire Explosion", SCREEN_WIDTH, SCREEN_HEIGHT, 0);
        if (m_window == nullptr) {
            SDL_Quit();
            return 2;
        }
        m_renderer = SDL_CreateRenderer(m_window, nullptr);
        m_texture = SDL_CreateTexture(m_renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STATIC,
                                      SCREEN_WIDTH, SCREEN_HEIGHT);
        if (m_renderer == nullptr) {
            SDL_DestroyWindow(m_window);
            SDL_Quit();
            return 3;
        }
        if (m_texture == nullptr) {
            SDL_DestroyRenderer(m_renderer);
            SDL_DestroyWindow(m_window);
            SDL_Quit();
            return 4;
        }
        m_buffer1 = new(nothrow) Uint32[SCREEN_WIDTH * SCREEN_HEIGHT];
        m_buffer2 = new(nothrow) Uint32[SCREEN_WIDTH * SCREEN_HEIGHT];
        if (m_buffer1 == nullptr || m_buffer2 == nullptr) {
            SDL_DestroyTexture(m_texture);
            SDL_DestroyRenderer(m_renderer);
            SDL_DestroyWindow(m_window);
            SDL_Quit();
            return 5;
        }
        clear();
        return 0;
    }

    void Screen::update() {
        SDL_UpdateTexture(m_texture, nullptr, m_buffer1, SCREEN_WIDTH * sizeof(Uint32));
        SDL_RenderClear(m_renderer);
        SDL_RenderTexture(m_renderer, m_texture, nullptr, nullptr);
        SDL_RenderPresent(m_renderer);
    }

    void Screen::setPixel(int x, int y, Uint8 red, Uint8 green, Uint8 blue) {
        if (x < 0 || x >= SCREEN_WIDTH || y < 0 || y >= SCREEN_HEIGHT) {
            return;
        }
        Uint32 color = 0;
        color += red;
        color <<= 8;
        color += green;
        color <<= 8;
        color += blue;
        color <<= 8;
        color += 0xFF;
        m_buffer1[(y * SCREEN_WIDTH) + x] = color;
    }

    bool Screen::processEvents() {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                return false;
            }
        }
        return true;
    }
    void Screen::close() const {
        delete [] m_buffer1;
        delete [] m_buffer2;
        SDL_DestroyTexture(m_texture);
        SDL_DestroyRenderer(m_renderer);
        SDL_DestroyWindow(m_window);
        SDL_Quit();

    }


    void Screen::boxBlur() {
        Uint32 *temp = m_buffer1;
        m_buffer1 = m_buffer2;
        m_buffer2 = temp;

        for (int y = 0; y < SCREEN_HEIGHT; y++) {
            for (int x = 0; x < SCREEN_WIDTH; x++) {

                int redTotal = 0;
                int greenTotal = 0;
                int blueTotal = 0;

                for (int row = -1; row <= 1; row++) {
                    for (int col = -1; col <= 1; col ++) {
                        int currentX = x + col;
                        int currentY = y + row;
                        if (currentX >= 0 && currentX < SCREEN_WIDTH && currentY >= 0 && currentY < SCREEN_HEIGHT) {
                            Uint32 color = m_buffer2[currentY * SCREEN_WIDTH + currentX];
                            Uint8 red = color >> 24;
                            Uint8 green = color >> 16;
                            Uint8 blue = color >> 8;
                            redTotal += red;
                            greenTotal += green;
                            blueTotal += blue;
                        }
                    }
                }
                Uint8 red = redTotal / 9;
                Uint8 green = greenTotal / 9;
                Uint8 blue = blueTotal / 9;

                setPixel(x, y, red, green, blue);
            }
        }
    }

    void Screen::clear() {
        memset(m_buffer1, 0, SCREEN_WIDTH * SCREEN_HEIGHT * sizeof(Uint32));
        memset(m_buffer2, 0, SCREEN_WIDTH * SCREEN_HEIGHT * sizeof(Uint32));
    }
} // pfs