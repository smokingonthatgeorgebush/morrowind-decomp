// NiAVObject: an object in the scene graph, with a transform, bounds and
// properties. Its NiObject/NiObjectNET bases and its fields are not declared
// yet; the size is.
#ifndef NI_AV_OBJECT_H
#define NI_AV_OBJECT_H

#include <mw/common.h>
#include <ni/NiRefObject.h>

class NiObject;
class NiPoint3;
class NiRTTI;

// The NiObject virtual functions are declared here too, as NiObject itself is
// still a stub (include/ni/NiClasses.h). Slot names follow MWSE.
// NiProperty: the base of the render properties (material, fog, ...).
// Only the reference count is declared so far.
class NiProperty : public NiRefObject {
public:
    enum PropertyType {
        ALPHA,
        FOG,
        MATERIAL,
    };
    static NiObject* CreateObject();
    static const NiRTTI m_RTTI;
};

class NiAVObject : public NiRefObject {
public:
    static NiObject* CreateObject();
    static const NiRTTI m_RTTI;

    virtual const NiRTTI* GetRTTI() const;                    // 0x04
    virtual NiObject* CreateClone();                          // 0x08
    virtual void LoadBinary(void* pStream);                   // 0x0C
    virtual void LinkObject(void* pStream);                   // 0x10
    virtual bool RegisterStreamables(void* pStream);          // 0x14
    virtual void SaveBinary(void* pStream);                   // 0x18
    virtual bool IsEqual(NiObject* pObject);                  // 0x1C
    virtual void AddViewerStrings(void* pStrings);            // 0x20
    virtual void ProcessClone(void* pCloningProcess);         // 0x24
    virtual void CreateRendererData();                        // 0x28
    virtual void UpdateControllers(float fTime);              // 0x2C
    virtual void ApplyTransform(void* pTransform);            // 0x30
    virtual void* GetWorldBound();                            // 0x34
    virtual void CreateWorldVertices();                       // 0x38
    virtual void UpdateWorldVertices();                       // 0x3C
    virtual void DestroyWorldVertices();                      // 0x40
    virtual void CreateWorldNormals();                        // 0x44
    virtual void UpdateWorldNormals();                        // 0x48
    virtual void DestroyWorldNormals();                       // 0x4C
    virtual void SetAppCulled(bool bCulled);                  // 0x50
    virtual bool GetAppCulled();                              // 0x54
    virtual void SetPropagationMode(int iMode);               // 0x58
    virtual NiAVObject* GetObjectByName(const char* pcName);  // 0x5C
    virtual void UpdateDownwardPass(float fTime, bool bUpdateControllers);   // 0x60
    virtual bool IsVisualObject();                            // 0x64
    virtual void UpdatePropertiesDownward(void* pState);      // 0x68
    virtual void UpdateEffectsDownward(void* pState);         // 0x6C
    virtual void* GetPropertyState();                         // 0x70
    virtual void* GetEffectsState();                          // 0x74
    virtual void Display(void* pCamera);                      // 0x78
    virtual void UpdateCollisionData();                       // 0x7C
    virtual bool TestCollisions(float fTime, void* pRecord);  // 0x80
    virtual int FindCollisions(float fTime, void* pRecord);   // 0x84
    virtual bool FindIntersections(void* pOrigin, void* pDir, void* pPick);   // 0x88
    virtual void UpdateWorldData();                           // 0x8C
    virtual void UpdateWorldBound();                          // 0x90

    void SetVelocity(const NiPoint3& kVelocity);              // 0x0050e040
    void Update(float fTime, bool bUpdateControllers, bool bUpdateBounds);   // 0x006eb000
    void UpdateProperties();                                  // 0x006eb0e0
    NiPointer<NiProperty> GetProperty(int iType);              // 0x006ead20
    void UpdateEffects();                                     // 0x006eb380

    char m_pad08[0x74 - 0x08];
    void* m_pkVelocities;            // +0x74: local and world velocity, allocated on first use
    char m_pad78[0x90 - 0x78];
};
MW_ASSERT_OFFSET(NiAVObject, m_pkVelocities, 0x74);
MW_ASSERT_SIZE(NiAVObject, 0x90);

#endif // NI_AV_OBJECT_H
