// Reading the action data of an actor from a save game.
#include <game/action_data_loader.h>
#include <game/mobile.h>
#include <game/tes3_file.h>

unsigned char RemapIndex(unsigned char ucIndex);   // 0x004927d0

static inline unsigned char RemapGroup(unsigned char ucGroup) { return RemapIndex(ucGroup); }

bool ActionDataLoader::Load(TES3File* pFile, ActionData* pData) {
    if (pFile->m_fVersion < 1.3f) {
        if (Read(pFile, pData)) {
            pData->m_ucAnimGroupCurrentAction = RemapGroup(pData->m_ucAnimGroupCurrentAction);
            pData->m_ucAnimGroupStunEffect = RemapGroup(pData->m_ucAnimGroupStunEffect);
            pData->m_ucAnimGroupBlocking = RemapGroup(pData->m_ucAnimGroupBlocking);
            return true;
        }
    } else if (pFile->m_kCurrentChunkHeader.m_uiSize == sizeof(ActionData)) {
        return pFile->ReadChunkData(pData, sizeof(ActionData));
    }
    return false;
}
