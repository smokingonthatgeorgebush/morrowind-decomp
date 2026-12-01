// NiRenderer: the abstract renderer. Only the virtual functions up to
// SetBackgroundColor are declared; slot names follow MWSE.
#ifndef NI_RENDERER_H
#define NI_RENDERER_H

#include <mw/common.h>
#include <ni/NiColor.h>
#include <ni/NiRefObject.h>

class NiObject;
class NiRTTI;

// The NiObject virtual functions are declared here too, as in NiAVObject.h.
class NiRenderer : public NiRefObject {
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
    virtual char* GetDriverInfo();                            // 0x2C
    virtual unsigned int GetCapabilityFlags();                // 0x30
    virtual void* FindClosestPixelFormat(void* pPrefs);       // 0x34
    virtual void VirtualSlot38();
    virtual bool SetRenderTarget(void* pTarget);              // 0x3C
    virtual void SwapBuffers();                               // 0x40
    virtual void ClearBuffer(void* pRect, unsigned int uiMode);   // 0x44
    virtual bool GetLeftRightSwap();                          // 0x48
    virtual void SetLeftRightSwap(bool bSwap);                // 0x4C
    virtual void SetUseWBuffer(bool bUse);                    // 0x50
    virtual int GetBackBufferWidth() const;                   // 0x54
    virtual int GetBackBufferHeight() const;                  // 0x58
    virtual void* TakeScreenshot(const void* pRect);          // 0x5C
    virtual void ImageBlt(void* pImage, int iX, int iY);      // 0x60
    virtual void SetDepthClear(float fZ);                     // 0x64
    virtual void SetBackgroundColor(const NiColor& kColor);   // 0x68
};

#endif // NI_RENDERER_H
