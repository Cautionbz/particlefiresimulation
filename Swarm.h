#ifndef PARTICLEFIRESIMULATION_SWARM_H
#define PARTICLEFIRESIMULATION_SWARM_H

#include "Particle.h"

namespace pfs {
    class Swarm {
    public:
        static constexpr int NPARTICLES = 5000;
    private:
        Particle *m_pParticles;
        int lastTime;
    public:
        Swarm();
        ~Swarm();
        void update(int elapsed);
        [[nodiscard]] const Particle *getParticles() const;
    };
} // pfs

#endif //PARTICLEFIRESIMULATION_SWARM_H
