// The renderer, as far as the map textures use it.
#ifndef GAME_MAP_RENDERER_H
#define GAME_MAP_RENDERER_H

class NiRefObject;

class MapRenderer {
public:
    virtual void Slot00(); virtual void Slot04(); virtual void Slot08(); virtual void Slot0C();
    virtual void Slot10(); virtual void Slot14(); virtual void Slot18(); virtual void Slot1C();
    virtual void Slot20(); virtual void Slot24(); virtual void Slot28(); virtual void Slot2C();
    virtual void Slot30(); virtual void Slot34(); virtual void Slot38(); virtual void Slot3C();
    virtual void Slot40(); virtual void Slot44(); virtual void Slot48(); virtual void Slot4C();
    virtual void Slot50(); virtual void Slot54(); virtual void Slot58(); virtual void Slot5C();
    virtual void Slot60(); virtual void Slot64(); virtual void Slot68(); virtual void Slot6C();
    virtual void Slot70(); virtual void Slot74(); virtual void Slot78(); virtual void Slot7C();
    virtual void Slot80();
    virtual void PurgeTexture(NiRefObject* pTexture);   // 0x84
};

#endif // GAME_MAP_RENDERER_H
