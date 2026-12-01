// TES3::BodyPart: construction.
#include <string.h>
#include <game/body_part.h>
#include <game/util.h>
#include <ni/NiNode.h>

BodyPart::BodyPart() {
    m_pcFileName = 0;
    m_pcRaceName = 0;
    TES3_SetStringSlot(&m_pcFileName, 0);
    TES3_SetStringSlot(&m_pcRaceName, 0);
    memset(&m_cPart, 0, 4);   // part, vampiric, flags, part type
    m_spMirroredNode = 0;
    m_kObjectType.m_iType = 0x59444F42;   // BODY
}
