#ifndef PARTICLEFIRESIMULATION_SCREEN_H
#define PARTICLEFIRESIMULATION_SCREEN_H
#include <SDL3/SDL.h>

namespace pfs {
    class Screen {
    public:
        constexpr static int SCREEN_WIDTH = 800;
        constexpr static int SCREEN_HEIGHT = 600;
    private:
        SDL_Window *m_window;
        SDL_Renderer *m_renderer;
        SDL_Texture *m_texture;
        Uint32 *m_buffer1;
        Uint32 *m_buffer2;
    public:
        Screen();
        int init();
        void update();
        void setPixel(int x, int y, Uint8 red, Uint8 green, Uint8 blue);
        bool processEvents();
        void close() const;

        void boxBlur();

        void clear();
    };
} // pfs

#endif //PARTICLEFIRESIMULATION_SCREEN_H
