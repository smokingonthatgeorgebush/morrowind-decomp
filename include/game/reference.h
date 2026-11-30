// TES3::Reference: a placed instance of a base object, with its attachments.
#ifndef GAME_REFERENCE_H
#define GAME_REFERENCE_H

#include <game/object.h>

class MobileObject;
class ReferenceList;
class ScriptVariables;

// Attachment types (MWSE AttachmentType).
enum {
    ATTACHMENT_LIGHT = 2,
    ATTACHMENT_LEVELED_BASE = 4,
    ATTACHMENT_VARIABLES = 6,
    ATTACHMENT_ACTION = 9
};

struct Attachment {
    int m_iType;             // +0x00
    Attachment* m_pNext;     // +0x04
    void* m_pData;           // +0x08 (most attachment types)
};

struct ActionAttachment {
    int m_iType;             // +0x00
    Attachment* m_pNext;     // +0x04
    unsigned int m_uiFlags;  // +0x08
    Reference* m_pReference; // +0x0C
};

class Reference : public Object {
public:
    Attachment* GetAttachment(int iType) {
        for (Attachment* p = m_pAttachments; p; p = p->m_pNext) {
            if (p->m_iType == iType) return p;
        }
        return 0;
    }
    ActionAttachment* FUN_004e5480();   // adds an action attachment
    ReferenceList* FUN_004f0fb0();      // the reference list (and so the cell) the reference is in
    void FUN_004e9080(int iUnknown);
    MobileObject* FUN_004e5750();       // the attached mobile, if any
    ScriptVariables* GetScriptVariables();   // 0x004e7020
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
