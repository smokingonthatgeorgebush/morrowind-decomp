// Source file ending at 0x005b0418 (real name unknown).
//
// Only its static initialisers are reconstructed so far: the NetImmerse
// loader registrations and <iostream> objects from the headers it
// includes, in include order. The code just before
// 0x005b03e0 most likely belongs to this file too; add it here
// as it is decompiled.
#include <ni/NiRegisterLoaders.h>
#include <game/ui_id.h>

NI_REGISTER_LOADER(NiParticleSystemController)
UI_DECLARE_ID(MenuClassChoice)
UI_DECLARE_ID(MenuClassChoice_Questionbutton)
UI_DECLARE_ID(MenuClassChoice_PickClassbutton)
UI_DECLARE_ID(MenuClassChoice_CreateClassbutton)
UI_DECLARE_ID(MenuClassChoice_Backbutton)
