#ifndef PARTICLEFIRESIMULATION_PARTICLE_H
#define PARTICLEFIRESIMULATION_PARTICLE_H

namespace pfs {
    struct Particle {
        double m_x;
        double m_y;
        double m_speed;
        double m_direction;

        Particle();
        void init();
        void update(int interval);
    };
} // pfs

#endif //PARTICLEFIRESIMULATION_PARTICLE_H
