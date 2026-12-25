// Object record types: the four-character record tag in BaseObject's
// m_kObjectType, as a little-endian integer (MWSE ObjectType names).
#ifndef GAME_OBJECT_TYPE_H
#define GAME_OBJECT_TYPE_H

enum ObjectType {
    OBJECT_TYPE_ACTIVATOR = 0x49544341,   // ACTI
    OBJECT_TYPE_BOOK = 0x4B4F4F42,        // BOOK
    OBJECT_TYPE_CONTAINER = 0x544E4F43,   // CONT
    OBJECT_TYPE_CREATURE = 0x41455243,    // CREA
    OBJECT_TYPE_DOOR = 0x524F4F44,        // DOOR
    OBJECT_TYPE_FACTION = 0x54434146,     // FACT
    OBJECT_TYPE_NPC = 0x5F43504E          // NPC_
};

#endif // GAME_OBJECT_TYPE_H
