#include <SDL3/SDL.h>
#include <iostream>
#include <cmath>
#include <ctime>
#include "Screen.h"
#include "Swarm.h"
#include "Particle.h"
using namespace std;
using namespace pfs;


int main() {
    srand(time(nullptr));
    Screen screen;
    int screenInit = screen.init();
    if (screenInit == 5) {
        cout << "Not enough free memory" << endl;
    } else if (screenInit != 0) {
        cout << SDL_GetError() << endl;
    }
    Swarm swarm;
    while (true) {
        Uint64 elapsed = SDL_GetTicks();
        swarm.update(elapsed);

        unsigned char green = (1 + sin(elapsed * 0.0001)) * 128;
        unsigned char red = (1 + sin(elapsed * 0.0002)) * 128;
        unsigned char blue = (1 + cos(elapsed * 0.0003)) * 128;

        const Particle * const pParticles = swarm.getParticles();

        for (int i = 0; i < Swarm::NPARTICLES; i++) {
            Particle particle = pParticles[i];
            const int x = (particle.m_x + 1) * Screen::SCREEN_WIDTH/2;
            const int y = particle.m_y * Screen::SCREEN_WIDTH/2 + Screen::SCREEN_HEIGHT/2;
            screen.setPixel(x, y, red, green, blue);
        }
        screen.boxBlur();
        screen.update();
        if (screen.processEvents() == false) {
            break;
        }

    }
    screen.close();
    return 0;
}
