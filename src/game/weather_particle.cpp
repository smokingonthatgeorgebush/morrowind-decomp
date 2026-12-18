// WeatherParticle: construction and destruction. The rain and snow particles
// add nothing of their own to either.
#include <game/weather_particle.h>

WeatherParticle::WeatherParticle() {
    m_spNode = 0;
    m_kVelocity = NiPoint3::ZERO;
    m_kPosition = m_kVelocity;
    m_bUnknown34 = false;
    m_iUnknown24 = 0;
    m_spUnknown20 = 0;
    m_iUnknown1C = 0;
}

WeatherRainParticle::~WeatherRainParticle() {}

WeatherSnowParticle::~WeatherSnowParticle() {}
