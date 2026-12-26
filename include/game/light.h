// TES3::Light: a light record (MWSE layout).
#ifndef GAME_LIGHT_H
#define GAME_LIGHT_H

#include <game/iterated_list.h>
#include <game/object.h>

class Cell;
class MobileActor;
class NiLight;

class Light : public SceneObject {
public:
    void SetupInternalLight(MobileActor* pMobile);   // 0x004d3580 (MWSE name)
    // Lights the cell with this record's radius and flags. Working name.
    void AttachToCell(NiLight* pLight, Cell* pCell, int iUnknown);   // 0x004d2bf0
    virtual void Copy(BaseObject* pFrom, int iUnused);        // 0x24 (override): 0x004d2120
    virtual void ResolveInternalIDs(NonDynamicData* pData);   // 0xE0 (override): 0x004d1d30
    virtual bool LoadObjectSpecific(TES3File* pFile);  // 0x04 (override): 0x004d1dc0
    Light();                           // 0x004d1ba0
    virtual ~Light();                  // 0x004d1c90
    virtual bool SaveRecordSpecific(TES3File* pFile);   // 0x08 (override): 0x004d1fc0
    virtual bool LoadMesh();           // 0x134 (override): 0x004d2440
    virtual NiNode* CloneNewModelWithBodyParts(Reference* pReference);   // 0x13C (override): 0x004d22d0
    // Puts the light that this record describes on a model. Working name.
    void AttachLightToModel(Reference* pReference, NiNode* pModel);      // 0x004d27e0

    // An empty method, folded with AudioController::Unknown402eb0; called
    // with the reference's orientation when a light is attached to a cell.
    void Unknown402eb0(NiPoint3* pOrientation);   // 0x00402eb0

    IteratedList m_kStolenList;        // +0x34
    char* m_pcName;                    // +0x48
    Script* m_pScript;                 // +0x4C: the script's id until resolved
    char* m_pcModel;                   // +0x50
    char* m_pcIcon;                    // +0x54
    float m_fWeight;                   // +0x58
    long m_lValue;                     // +0x5C
    int m_iTime;                       // +0x60
    int m_iRadius;                     // +0x64
    union {
        unsigned char m_aucColor[4];   // +0x68: red, green, blue
        unsigned int m_uiColor;        // +0x68: 0x00BBGGRR
    };
    unsigned int m_uiFlags;            // +0x6C: bit 1 is "can be carried"
    Sound* m_pSound;                   // +0x70: the sound's id until resolved
};
MW_ASSERT_OFFSET(Light, m_kStolenList, 0x34);
MW_ASSERT_SIZE(Light, 0x74);

// The light and the scene nodes it reaches are attached to each other. For a
// reference, creatures and NPCs are skipped with bit 0 of iFlags clear. Working names.
void AttachLightToCell(NiLight* pLight, Cell* pCell, int iRadius, int iFlags, int iUnknown);                         // 0x004d2c20
void AttachLightToReference(NiLight* pLight, Reference* pReference, int iRadius, unsigned char ucFlags, int iUnknown);   // 0x004d32f0

#endif // GAME_LIGHT_H
