// Source file ending at 0x005d5518 (real name unknown).
//
// Only its static initialisers are reconstructed so far: the NetImmerse
// loader registrations and <iostream> objects from the headers it
// includes, in include order. The code just before
// 0x005d5490 most likely belongs to this file too; add it here
// as it is decompiled.
#include <ni/NiRegisterLoaders.h>
#include <game/ui_id.h>

static int s_iFUN_0070c510 = FUN_0070c510();
static int s_iFUN_0070c940 = FUN_0070c940();
static int s_iFUN_0070cf40 = FUN_0070cf40();
NI_REGISTER_LOADER(NiKeyframeData)
NI_REGISTER_LOADER(NiKeyframeController)
NI_REGISTER_LOADER(NiTextKeyExtraData)
NI_REGISTER_LOADER(NiKeyframeManager)
UI_DECLARE_ID(MenuJournal)
UI_DECLARE_ID(MenuJournal_bookmark)
UI_DECLARE_ID(MenuJournal_bookmark_layout)
UI_DECLARE_ID(MenuJournal_topics_index_1)
UI_DECLARE_ID(MenuJournal_topics_index_2)
UI_DECLARE_ID(MenuJournal_topics_list)
