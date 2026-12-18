// TES3::LandTexture (LTEX): a terrain texture. Members after BaseObject are
// working names.
#ifndef GAME_LAND_TEXTURE_H
#define GAME_LAND_TEXTURE_H

#include <ni/NiRefObject.h>
#include <game/iterated_list.h>
#include <game/object.h>

// An entry of a land texture's user list: it holds a reference to what it
// added the texture to.
struct LandTextureUser {
    void* m_pOwner;                        // +0x00
    NiPointer<NiRefObject> m_spProperty;   // +0x04
};

// A counted reference to the loaded texture. Unlike NiPointer it can be
// assigned from another reference.
class TextureReference : public NiPointer<NiRefObject> {
public:
    TextureReference& operator=(const TextureReference& kOther) {
        if (m_pObject != kOther.m_pObject) {
            if (m_pObject) m_pObject->DecRefCount();
            m_pObject = kOther.m_pObject;
            if (m_pObject) m_pObject->IncRefCount();
        }
        return *this;
    }
    TextureReference& operator=(NiRefObject* pObject) {
        NiPointer<NiRefObject>::operator=(pObject);
        return *this;
    }
};

class LandTexture : public BaseObject {
public:
    LandTexture();                                      // 0x004c9490
    virtual ~LandTexture();                             // 0x004c9590
    virtual bool LoadObjectSpecific(TES3File* pFile);   // 0x004c97c0
    virtual bool SaveRecordSpecific(TES3File* pFile);   // 0x004c9860
    void CopyFrom(LandTexture* pFrom, int iUnused);     // 0x004c96c0
    TextureReference GetTexture();                // 0x004c97a0
    void UnloadTexture();                               // 0x004c9ba0

    char m_szID[32];                       // +0x10
    TextureReference m_spTexture;          // +0x30
    char m_szFilename[0x104];              // +0x34
    int m_iUnknown138;                     // +0x138
    int m_iIndex;                          // +0x13C: the INTV value
    IteratedList* m_pUsers;                // +0x140
};
MW_ASSERT_OFFSET(LandTexture, m_spTexture, 0x30);
MW_ASSERT_OFFSET(LandTexture, m_pUsers, 0x140);
MW_ASSERT_SIZE(LandTexture, 0x144);

extern int g_iLandTextureSaveIndex;        // 0x007caf24: the next index written

#endif // GAME_LAND_TEXTURE_H
