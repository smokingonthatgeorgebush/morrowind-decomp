// BaseObject: checks that branch on the record type and the actor flags.
#include <game/actor.h>
#include <game/object.h>

bool BaseObject::IsActorInstance() {
    switch (m_kObjectType.m_iType) {
    case 0x43544E43:   // 'CNTC': container clone
    case 0x4343504E:   // 'NPCC': NPC clone
    case 0x43455243:   // 'CREC': creature clone
        return true;
    case 0x544E4F43:   // 'CONT'
    case 0x5F43504E:   // 'NPC_'
    case 0x41455243:   // 'CREA'
        unsigned int uiFlags = ((Actor*)this)->m_uiActorFlags;
        bool bResult = (unsigned char)(~uiFlags) >> 3 & 1;
        return bResult;
    }
    return false;
}

// NOT MATCHING YET (0x004f10d0): returns the reference-to-this of actor and
// container base records that have actor flag 8, and 0 for their clones and
// every other type. The original's default case jumps to a `xor eax,eax; ret`
// that lies past the end of the function (shared with the next one), which a
// compiled switch never leaves out.
