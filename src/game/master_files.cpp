// Loading order of master files.
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/iterated_list.h>
#include <game/tes3_file.h>

// Marks the masters of pFile to be loaded and moves the missing ones ahead of
// it in pFiles, then does the same for their own masters. pDone keeps the ones
// already moved. Working name.
bool __cdecl AddMasterFiles(TES3File* pFile, StlList* pFiles, IteratedList* pDone) {
    if (!pFile || !pFiles || !pDone) return false;
    bool bResult = true;
    pFile->ReadHeader();
    pFile->CollectActiveMods2(pFiles, true);
    unsigned int uiCount = pFile->GetMasterCount();
    for (unsigned int i = 0; i < uiCount; i++) {
        TES3File* pMaster = pFile->GetMaster(i + 1);
        if (!pMaster) bResult = false;
        if (!bResult) {
            if (pFile->GetMasterName(i + 1)) ReportError("Unable to find masterfile: %s", pFile->GetMasterName(i + 1));
            else ReportError("Unable to find masterfile: <unknown>");
            return false;
        }
        pMaster->SetToLoad(true);
        if (pFile->GetFlag01() && !pDone->FindData(pMaster)) {
            StlList::Node* pFileNode = pFiles->FindNode(pFile);
            StlList::Node* pMasterNode = pFiles->FindNode(pMaster);
            if (!pFileNode || !pMasterNode) {
                bResult = false;
                break;
            }
            pFiles->MoveBefore(pMasterNode, pFileNode);
            pDone->AddTail(pMaster);
            AddMasterFiles(pMaster, pFiles, pDone);
        }
    }
    return bResult;
}
