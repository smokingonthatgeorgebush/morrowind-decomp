// The rain and snow particles the weather controller moves (working names).
#ifndef GAME_WEATHER_PARTICLE_H
#define GAME_WEATHER_PARTICLE_H

#include <ni/NiPoint3.h>
#include <ni/NiNode.h>
#include <ni/NiRefObject.h>


class WeatherParticle {
public:
    WeatherParticle();                             // 0x00453340
    virtual ~WeatherParticle() {                   // 0x00451920
        m_spUnknown20 = 0;
        m_spNode = 0;
    }
    virtual void VirtualSlot04() = 0;
    virtual void VirtualSlot08() = 0;
    virtual void VirtualSlot0C() = 0;

    NiPoint3 m_kPosition;                          // +0x04: working name
    NiPoint3 m_kVelocity;                          // +0x10: working name
    int m_iUnknown1C;                              // +0x1C
    NiPointer<NiNode> m_spUnknown20;               // +0x20
    int m_iUnknown24;                              // +0x24
    char m_pad28[0x30 - 0x28];
    NiPointer<NiNode> m_spNode;                    // +0x30: working name
    bool m_bUnknown34;                             // +0x34
};

class WeatherRainParticle : public WeatherParticle {
public:
    virtual ~WeatherRainParticle();                // 0x00451a10
};

class WeatherSnowParticle : public WeatherParticle {
public:
    virtual ~WeatherSnowParticle();                // 0x00452250
};

#endif // GAME_WEATHER_PARTICLE_H
