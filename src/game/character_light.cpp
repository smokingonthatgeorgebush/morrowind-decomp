// The light on the player in the inventory menu.
#include <windows.h>
#include <stdlib.h>
#include <game/ni_matrix.h>
#include <game/node_transform.h>
#include <ni/NiLight.h>
#include <ni/NiPoint3.h>

// What include/ni does not declare of NiDirectionalLight yet.
struct LightView {
    // The renderer notices a change by the count.
    void SetAmbient(const NiPoint3& kColor) { m_kAmbient = kColor; m_iRevision++; }
    void SetDiffuse(const NiPoint3& kColor) { m_kDiffuse = kColor; m_iRevision++; }

    char m_pad00[0x9C];
    int m_iRevision;           // +0x9C
    char m_padA0[0xAC - 0xA0];
    NiPoint3 m_kAmbient;       // +0xAC
    NiPoint3 m_kDiffuse;       // +0xB8
};

#define READ_INVENTORY_SETTING(pcKey, pcDefault) \
    GetPrivateProfileStringA("Inventory", pcKey, pcDefault, acValue, 10, ".\\Morrowind.ini");

#define READ_COLOR(fValue, pcKey, pcDefault) \
    READ_INVENTORY_SETTING(pcKey, pcDefault) \
    fValue = (float)atof(acValue); \
    if (fValue > 1.0f) fValue = 1.0f; \
    else if (fValue < -1.0f) fValue = -1.0f;

// In degrees in the file; from 0 to a full turn in radians here.
#define READ_ROTATION(fValue, pcKey, pcDefault) \
    READ_INVENTORY_SETTING(pcKey, pcDefault) \
    fValue = (float)atof(acValue) * 0.017453292f; \
    while (fValue > 6.2831855f) fValue -= 6.2831855f; \
    while (fValue < 0.0f) fValue += 6.2831855f;

// Reads the colours and direction from the [Inventory] section of
// Morrowind.ini. Working name.
void SetInventoryLightFromIni(NiLight* pLight) {   // 0x004308e0
    if (pLight) {
        char acValue[12];
        float fDiffuseR, fDiffuseG, fDiffuseB, fAmbientR, fAmbientG, fAmbientB, fRotationX, fRotationY;
        READ_COLOR(fDiffuseR, "DirectionalDiffuseR", "1.0")
        READ_COLOR(fDiffuseG, "DirectionalDiffuseG", "1.0")
        READ_COLOR(fDiffuseB, "DirectionalDiffuseB", "1.0")
        READ_COLOR(fAmbientR, "DirectionalAmbientR", "0.5")
        READ_COLOR(fAmbientG, "DirectionalAmbientG", "0.5")
        READ_COLOR(fAmbientB, "DirectionalAmbientB", "0.5")
        READ_ROTATION(fRotationX, "DirectionalRotationX", "1.0")
        READ_ROTATION(fRotationY, "DirectionalRotationY", "0.0")
        ((LightView*)pLight)->SetDiffuse(NiPoint3(fDiffuseR, fDiffuseG, fDiffuseB));
        ((LightView*)pLight)->SetAmbient(NiPoint3(fAmbientR, fAmbientG, fAmbientB));
        NiMatrix3 kRotation;
        NiMatrix3 kRotationY;
        kRotation.MakeXRotation(fRotationX);
        float fY = fRotationY;
        kRotationY.MakeYRotation(fY);
        kRotation = kRotation * kRotationY;
        ((NodeTransform*)pLight)->SetLocalRotation(kRotation);
    }
}
