#include <cstdlib>
#include <cmath>
#include "Particle.h"
using namespace std;

namespace pfs {
    Particle::Particle() {
        init();
        }

    void Particle::init() {
        m_x = 0;
        m_y = 0;
        m_direction = (2 * M_PI * rand())/RAND_MAX;
        m_speed = (0.001 * rand())/RAND_MAX;
        m_speed *= m_speed;
    }

    void Particle::update(int interval) {
        double direction = m_direction + interval * 0.0003;
        double xspeed = m_speed * cos(direction);
        double yspeed = m_speed * sin(direction);
        m_x += xspeed * interval;
        m_y += yspeed * interval;

        if ( m_x < -1 || m_x > 1 || m_y < -1 || m_y > 1) {
            if (rand() < RAND_MAX/1000) {
                init();
            }
        }
    }
} // pfs