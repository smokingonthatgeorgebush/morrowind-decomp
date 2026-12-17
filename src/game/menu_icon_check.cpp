// Whether an icon path (or the default icon) exists for an object or a record.
#include <stdio.h>
#include <string.h>
#include <game/object.h>
#include <game/string_buffer.h>

extern char g_szIconPathFormat[];               // 0x00775a78
extern char g_szIconsDir[];                     // 0x00775a80
extern char g_szDefaultIconFormat[];            // 0x00775a64

int ResolveAssetPath(const char* pcPath, char* pcOut);

bool UI_IconExistsForName(char* pcRecord) {
    const char* pcName = pcRecord + 0x1c;
    char cEmpty = 0;
    if (strlen(pcName) == 0) cEmpty = 1;
    char* pcBuffer = g_kThreadSafeStringBuffer.Get();
    sprintf(pcBuffer, g_szIconPathFormat, g_szIconsDir, pcName);
    if (!ResolveAssetPath(pcBuffer, 0) || cEmpty) {
        sprintf(pcBuffer, g_szDefaultIconFormat, g_szIconsDir);
        if (!ResolveAssetPath(pcBuffer, 0)) return false;
    }
    return true;
}

void UI_SetObjectIconOrDefault(BaseObject* pObject) {
    char cEmpty = 0;
    pObject->GetIconPath();
    if (strlen(pObject->GetIconPath()) == 0) cEmpty = 1;
    char* pcBuffer = g_kThreadSafeStringBuffer.Get();
    sprintf(pcBuffer, g_szIconPathFormat, g_szIconsDir, pObject->GetIconPath());
    if (!ResolveAssetPath(pcBuffer, 0) || cEmpty) sprintf(pcBuffer, g_szDefaultIconFormat, g_szIconsDir);
}
