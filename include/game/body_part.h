// TES3::BodyPart: a body part record (MWSE layout).
#ifndef GAME_BODY_PART_H
#define GAME_BODY_PART_H

#include <game/object.h>

class BodyPart : public PhysicalObject {
public:
    BodyPart();                             // 0x004a1340
    virtual void Copy(BaseObject* pFrom, int iUnused);   // 0x24 (override): 0x004a1710
    virtual bool SaveRecordSpecific(TES3File* pFile);   // 0x08 (override): 0x004a1670
    virtual bool LoadObjectSpecific(TES3File* pFile);   // 0x04 (override): 0x004a1500

    virtual void ResetVisualNode(NiNode* pNode);        // 0x11C (override): 0x004a1e10

    // The model for one side of a reference's body (BODY_SIDE_*), whose skeleton
    // is under pSkeleton. Sets *piSkinned if it is skinned. Working name.
    NiNode* CreateNode(Reference* pReference, int* piSkinned, int iSide, NiNode* pSkeleton);   // 0x004a1760
    // Gives back the model a reference showed on one side of its body
    // (BODY_SIDE_*). Working name.
    void ReleaseNode(Reference* pReference, int iSide, int iSkinned);   // 0x004a1d80

    char* m_pcFileName;                     // +0x30
    char* m_pcRaceName;                     // +0x34
    signed char m_cPart;                    // +0x38
    bool m_bVampiric;                       // +0x39
    unsigned char m_ucFlags;                // +0x3A
    signed char m_cPartType;                // +0x3B
    NiPointer<NiNode> m_spMirroredNode;     // +0x3C: the model for the left side
};
MW_ASSERT_OFFSET(BodyPart, m_cPart, 0x38);
MW_ASSERT_SIZE(BodyPart, 0x40);

#endif // GAME_BODY_PART_H
