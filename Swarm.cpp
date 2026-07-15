#include "Swarm.h"

namespace pfs {
    Swarm::Swarm() {
        lastTime = 0;
        m_pParticles = new Particle[NPARTICLES];
    }
    Swarm::~Swarm() {
        delete [] m_pParticles;
    }

    void Swarm::update(const int elapsed) {
        int interval = elapsed - lastTime;
           for (int i = 0; i < NPARTICLES; i++) {
               m_pParticles[i].update(elapsed);
        }
        lastTime = elapsed;
    }

    const Particle * Swarm::getParticles() const {
        return m_pParticles;
    }
} // pfs