// Book::LoadBookText.
#include <game/book.h>
#include <game/data_handler.h>
#include <game/tes3_file.h>

// NOT MATCHING YET (0x004a2a90): the original gives each failure return its own
// destructor call and epilogue; VC6 merges ours (408 bytes against 472).
char* Book::LoadBookText() {
    delete g_pcBookTextCache;
    g_pcBookTextCache = 0;
    if (m_uiTextFileOffset && GetSourceMod()) {
        TES3File* pSource = GetSourceMod();
        TES3File kFile(pSource->m_szPath, pSource->m_szFileName, 0);
        kFile.CollectActiveMods2(g_pDataHandler->m_pNonDynamicData->m_pGameFiles, false);
        if (!kFile.Reopen(0, false)) return 0;
        if (!kFile.SetFilePointer(m_uiTextFileOffset)) {
            kFile.Close();
            return 0;
        }
        if (kFile.GetFirstSubrecord() != 'KOOB') {
            kFile.Close();
            return 0;
        }
        do {
            if (kFile.GetNextSubrecord() == 'TXET') {
                unsigned int uiSize = kFile.m_kCurrentChunkHeader.m_uiSize;
                g_pcBookTextCache = new char[uiSize + 1];
                g_pcBookTextCache[uiSize] = 0;
                kFile.ReadChunkData(g_pcBookTextCache, 0);
            }
        } while (kFile.HasNextSubrecord());
        kFile.Close();
        return g_pcBookTextCache;
    }
    return g_pcBookTextCache;
}
