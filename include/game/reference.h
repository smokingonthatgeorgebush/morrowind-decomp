// TES3::Reference: a placed instance of a base object, with its attachments.
#ifndef GAME_REFERENCE_H
#define GAME_REFERENCE_H

#include <ni/NiPoint3.h>
#include <game/object.h>

class ItemData;
class MobileObject;
class NiLight;
class ReferenceList;
class ScriptVariables;

// Attachment types (MWSE AttachmentType).
enum {
    ATTACHMENT_ANIMATION = 0,
    ATTACHMENT_BODY_PART_MANAGER = 1,
    ATTACHMENT_LIGHT = 2,
    ATTACHMENT_LOCK = 3,
    ATTACHMENT_LEVELED_BASE = 4,
    ATTACHMENT_TRAVEL_DESTINATION = 5,
    ATTACHMENT_VARIABLES = 6,
    ATTACHMENT_ACTOR_DATA = 8,
    ATTACHMENT_ACTION = 9,
    ATTACHMENT_NEW_ORIENTATION = 10
};

struct Attachment {
    int m_iType;             // +0x00
    Attachment* m_pNext;     // +0x04
    void* m_pData;           // +0x08 (most attachment types)
};

// The data of a light attachment. Its destructor only releases the light;
// the linker folded it with an NiPointer destructor.
struct LightAttachmentData {
    ~LightAttachmentData();  // 0x0040a880
    NiLight* m_pLight;       // +0x00
};

// Removes a dynamic light from the nodes it affects.
void FUN_004d3360(NiLight* pLight);

// A variables attachment, as Reference::SetAttachedItemData creates it.
struct VariablesAttachment : public Attachment {
    VariablesAttachment(ItemData* pItemData) {
        m_iType = ATTACHMENT_VARIABLES;
        m_pNext = 0;
        m_pData = pItemData;
    }
};

// A travel destination attachment.
struct TravelDestinationAttachment : public Attachment {
    TravelDestinationAttachment(void* pDestination);   // 0x004e52b0
};

// A new-orientation attachment: a position and orientation kept for the
// reference.
struct NewOrientationAttachment {
    // Starts from the reference's own position and orientation.
    NewOrientationAttachment(const float* pfPosition, const float* pfOrientation) {
        m_iType = ATTACHMENT_NEW_ORIENTATION;
        m_pNext = 0;
        m_kPosition.x = pfPosition[0];
        m_kPosition.y = pfPosition[1];
        m_kPosition.z = pfPosition[2];
        m_kOrientation.x = pfOrientation[0];
        m_kOrientation.y = pfOrientation[1];
        m_kOrientation.z = pfOrientation[2];
    }
    int m_iType;             // +0x00
    Attachment* m_pNext;     // +0x04
    NiPoint3 m_kPosition;    // +0x08
    NiPoint3 m_kOrientation; // +0x14
};

struct ActionAttachment {
    ActionAttachment() {
        m_iType = ATTACHMENT_ACTION;
        m_pNext = 0;
        m_uiFlags = 1;
        m_pReference = 0;
    }
    int m_iType;             // +0x00
    Attachment* m_pNext;     // +0x04
    unsigned int m_uiFlags;  // +0x08
    Reference* m_pReference; // +0x0C
};

class Reference : public Object {
public:
    Reference();                                    // 0x004e4510
    void RemoveAttachment(Attachment* pAttachment); // 0x004e4c10
    void DeleteDynamicLightAttachment();            // 0x004e50f0
    Reference* GetActionReference();                // 0x004e5650
    Reference* GetLeveledBaseReference();           // 0x004e7ee0: actors placed by a leveled list
    void DetachDynamicLightFromAffectedNodes();     // 0x004eba00
    Attachment* GetAttachment(int iType);           // 0x004e4bc0 (also inlined)
    void AppendAttachment(Attachment* pAttachment); // 0x004e4be0 (also inlined)
    // The data of the first attachment of a type (MWSE AttachmentType).
    void* GetAttachedAnimationData();               // 0x004e4ce0
    void* GetAttachedBodyPartManager();             // 0x004e50c0
    LightAttachmentData* GetAttachedLightData();    // 0x004e5170
    void* GetAttachedLockData();                    // 0x004e5220
    void* GetAttachedTravelDestination();           // 0x004e5340
    // The action attachment, added (flags 1, no reference) if missing.
    ActionAttachment* GetOrAddActionAttachment();   // 0x004e5480

    void FUN_004e9080(int iUnknown);
    MobileObject* GetAttachedMobileObject();        // 0x004e5750: the actor data attachment's mobile
    unsigned int GetActionFlags();                  // 0x004e54f0: 1 without an action attachment
    void SetActionFlags(unsigned int uiFlags);      // 0x004e5560
    NiPoint3* GetPositionFromAttachment();          // 0x004e58d0: 0 without a new-orientation attachment
    NewOrientationAttachment* GetOrAddNewOrientationAttachment();   // 0x004e5850
    NiPoint3* GetOrCreateOrientationFromAttachment();   // 0x004e5970 (MWSE name)
    // Copies of the new-orientation attachment's values, adding it if missing.
    NiPoint3& GetAttachedOrientation(NiPoint3& kOut);   // 0x004e58f0
    NiPoint3& GetAttachedPosition(NiPoint3& kOut);      // 0x004e5930
    // Set the new-orientation attachment's values (adding it if missing);
    // they return the value set.
    NiPoint3 SetAttachedOrientation(NiPoint3 kOrientation);   // 0x004e59a0
    NiPoint3 SetAttachedPosition(NiPoint3 kPosition);         // 0x004e59f0
    const char* GetBaseObjectID();                  // 0x004e5a70: "" without a base object
    ScriptVariables* GetScriptVariables();   // 0x004e7020
    ItemData* GetAttachedItemData();         // 0x004e5460: the variables attachment's data
    Attachment* SetAttachedItemData(ItemData* pItemData);   // 0x004e5360
    void ClearActionFlag(unsigned int uiFlag);
    void SetActionFlag(unsigned int uiFlag);
    bool TestActionFlag(unsigned int uiFlag);
    void SetActionReference(Reference* pReference);

    PhysicalObject* m_pBaseObject;   // +0x28
    float m_afOrientation[3];        // +0x2C
    float m_afPosition[3];           // +0x38
    Attachment* m_pAttachments;      // +0x44
    unsigned int m_uiSourceID;       // +0x48
    unsigned int m_uiTargetID;       // +0x4C
};
MW_ASSERT_OFFSET(Reference, m_pBaseObject, 0x28);
MW_ASSERT_OFFSET(Reference, m_afPosition, 0x38);
MW_ASSERT_OFFSET(Reference, m_pAttachments, 0x44);

#endif // GAME_REFERENCE_H
