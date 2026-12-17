// The icon paths of the level-up screens: the picture for a skill or class,
// or the default icon when the file is missing.
#include <stdio.h>

extern char g_szTextures[];                     // 0x00775a58: "Textures"
extern char g_szDefaultIconFormat[];            // 0x00775a64: "%s\\Default Icon.tga"
extern char g_szLevelUpPathFormat[];            // 0x007b7d38: "%s\\levelup\\%s"
extern const char* g_apcLevelUpSkillIcons[];    // 0x007b7b34
extern char g_acLevelUpSkillIconPath[];         // 0x007d3e6c
extern const char* g_apcLevelUpClassIcons[];    // 0x007b9ba8
extern char g_acLevelUpClassIconPath[];         // 0x007d53f8

int ResolveAssetPath(const char* pcPath, char* pcOut);

char* UI_GetLevelUpSkillIcon(int iIndex) {
    char acPath[0x100];
    sprintf(acPath, g_szLevelUpPathFormat, g_szTextures, g_apcLevelUpSkillIcons[iIndex]);
    if (!ResolveAssetPath(acPath, g_acLevelUpSkillIconPath)) {
        sprintf(g_acLevelUpSkillIconPath, g_szDefaultIconFormat, g_szTextures);
    }
    return g_acLevelUpSkillIconPath;
}

char* UI_GetLevelUpClassIcon(int iIndex) {
    char acPath[0x100];
    sprintf(acPath, g_szLevelUpPathFormat, g_szTextures, g_apcLevelUpClassIcons[iIndex]);
    if (!ResolveAssetPath(acPath, g_acLevelUpClassIconPath)) {
        sprintf(g_acLevelUpClassIconPath, g_szDefaultIconFormat, g_szTextures);
    }
    return g_acLevelUpClassIconPath;
}
