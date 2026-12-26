// Object record types: the four-character record tag in BaseObject's
// m_kObjectType, as a little-endian integer (names after MWSE's ObjectType).
#ifndef GAME_OBJECT_TYPE_H
#define GAME_OBJECT_TYPE_H

enum ObjectType {
    OBJECT_TYPE_ACTIVATOR = 0x49544341,                 // ACTI
    OBJECT_TYPE_ALCHEMY = 0x48434C41,                   // ALCH
    OBJECT_TYPE_AMMO = 0x4F4D4D41,                      // AMMO
    OBJECT_TYPE_APPARATUS = 0x41505041,                 // APPA
    OBJECT_TYPE_ARMOR = 0x4F4D5241,                     // ARMO
    OBJECT_TYPE_BODY_PART = 0x59444F42,                 // BODY
    OBJECT_TYPE_BOOK = 0x4B4F4F42,                      // BOOK
    OBJECT_TYPE_CLOTHING = 0x544F4C43,                  // CLOT
    OBJECT_TYPE_CONTAINER = 0x544E4F43,                 // CONT
    OBJECT_TYPE_CONTAINER_CLONE = 0x43544E43,           // CNTC
    OBJECT_TYPE_CREATURE = 0x41455243,                  // CREA
    OBJECT_TYPE_CREATURE_CLONE = 0x43455243,            // CREC
    OBJECT_TYPE_DOOR = 0x524F4F44,                      // DOOR
    OBJECT_TYPE_ENCHANTMENT = 0x48434E45,               // ENCH
    OBJECT_TYPE_FACTION = 0x54434146,                   // FACT
    OBJECT_TYPE_INGREDIENT = 0x52474E49,                // INGR
    OBJECT_TYPE_LEVELED_CREATURE = 0x4356454C,          // LEVC
    OBJECT_TYPE_LEVELED_ITEM = 0x4956454C,              // LEVI
    OBJECT_TYPE_LAND = 0x444E414C,                      // LAND
    OBJECT_TYPE_LIGHT = 0x4847494C,                     // LIGH
    OBJECT_TYPE_LOCKPICK = 0x4B434F4C,                  // LOCK
    OBJECT_TYPE_MAGIC_EFFECT = 0x4645474D,              // MGEF
    OBJECT_TYPE_MISC_ITEM = 0x4353494D,                 // MISC
    OBJECT_TYPE_NPC = 0x5F43504E,                       // NPC_
    OBJECT_TYPE_NPC_CLONE = 0x4343504E,                 // NPCC
    OBJECT_TYPE_PROBE = 0x424F5250,                     // PROB
    OBJECT_TYPE_REFERENCE = 0x52464552,                 // REFR
    OBJECT_TYPE_REPAIR_TOOL = 0x41504552,               // REPA
    OBJECT_TYPE_SCRIPT = 0x54504353,                    // SCPT
    OBJECT_TYPE_SOUND = 0x4E554F53,                     // SOUN
    OBJECT_TYPE_SPELL = 0x4C455053,                     // SPEL
    OBJECT_TYPE_STATIC = 0x54415453,                    // STAT
    OBJECT_TYPE_WEAPON = 0x50414557                     // WEAP
};

#endif // GAME_OBJECT_TYPE_H
