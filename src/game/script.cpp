// TES3::Script: construction, and reading local variables, from the
// script's own values or from those of the reference running it.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/game.h>
#include <game/iterated_list.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/script.h>
#include <game/string_buffer.h>
#include <game/world_controller.h>

InfixToPostfix::InfixToPostfix() {
    m_iUnknown444 = -1;
    m_iUnknown648 = -1;
    m_iError = 0;
}

// The interpreter's state, which a new script resets (not identified yet).
extern int DAT_007cead0[10];
extern int DAT_007ce944[10];
extern int DAT_007cebd0;
extern int DAT_007ce91c[10];   // 0x007ce91c: while-loop targets
extern int DAT_007cebd4;
extern char DAT_007cebdc;
extern void* DAT_007cec00;
extern int DAT_007cebcc;

Script::Script() {
    memset(&m_kHeader, 0, sizeof(m_kHeader));
    memset(DAT_007cead0, 0, sizeof(DAT_007cead0));
    memset(DAT_007ce944, 0, sizeof(DAT_007ce944));
    m_ppcShortVarNames = 0;
    m_ppcLongVarNames = 0;
    m_ppcFloatVarNames = 0;
    m_pcVarNames = 0;
    m_pucMachineCode = 0;
    m_pUnknown54 = 0;
    g_pScriptLocalVariables = 0;
    DAT_007cebd0 = 0;
    DAT_007cebd4 = 0;
    DAT_007cebdc = 0;
    DAT_007cec00 = 0;
    DAT_007cebcc = 0;
    g_uiScriptOpCode = 0xFFFF;
    m_kObjectType.m_iType = 0x54504353;   // SCPT
}

short Script::GetShortValue(unsigned int uiIndex, bool bUseLocalVars) {
    if (uiIndex >= m_kHeader.m_uiShortCount) {
        ReportWarning("Trying to access short %d in script %s when there are only %d local shorts.\r\n", uiIndex, m_kHeader.m_szName, m_kHeader.m_uiShortCount);
    }
    if (bUseLocalVars && g_pScriptLocalVariables) return g_pScriptLocalVariables->m_psShortValues[uiIndex];
    return m_kVarValues.m_psShortValues[uiIndex];
}

long Script::GetLongValue(unsigned int uiIndex, bool bUseLocalVars) {
    if (uiIndex >= m_kHeader.m_uiLongCount) {
        ReportWarning("Trying to access long %d in script %s when there are only %d local longs.\r\n", uiIndex, m_kHeader.m_szName, m_kHeader.m_uiLongCount);
    }
    if (bUseLocalVars && g_pScriptLocalVariables) return g_pScriptLocalVariables->m_plLongValues[uiIndex];
    return m_kVarValues.m_plLongValues[uiIndex];
}

float Script::GetFloatValue(unsigned int uiIndex, bool bUseLocalVars) {
    if (uiIndex >= m_kHeader.m_uiFloatCount) {
        ReportWarning("Trying to access float %d in script %s when there are only %d local floats.\r\n", uiIndex, m_kHeader.m_szName, m_kHeader.m_uiFloatCount);
    }
    if (bUseLocalVars && g_pScriptLocalVariables) return g_pScriptLocalVariables->m_pfFloatValues[uiIndex];
    return m_kVarValues.m_pfFloatValues[uiIndex];
}

// Takes copies of the compiled machine code and variable names.
void Script::SetToCompiledResult(ScriptHeader* pHeader, void* pMachineCode, const char* pcVarNames, bool bUnknown) {
    m_kHeader = *pHeader;
    free(m_pcVarNames);
    m_pcVarNames = 0;
    if (m_kHeader.m_uiLocalVarNameSize) {
        m_pcVarNames = (char*)calloc(1, m_kHeader.m_uiLocalVarNameSize);
        memcpy(m_pcVarNames, pcVarNames, m_kHeader.m_uiLocalVarNameSize);
    }
    free(m_pucMachineCode);
    m_pucMachineCode = 0;
    if (m_kHeader.m_uiDataSize) {
        m_pucMachineCode = (unsigned char*)calloc(1, m_kHeader.m_uiDataSize);
        memcpy(m_pucMachineCode, pMachineCode, m_kHeader.m_uiDataSize);
    }
    ResetEventsAndVars();
    if (bUnknown) FUN_004fdb00();
}

ScriptVariables::ScriptVariables() {
    memset(this, 0, sizeof(*this));
}

ScriptVariables::~ScriptVariables() {
    if (m_pHitWeapons) {
        while (m_pHitWeapons->m_uiCount) {
            WeaponHitFlags* pFlags = (WeaponHitFlags*)m_pHitWeapons->GetFirst()->m_pData;
            m_pHitWeapons->RemoveData(pFlags);
            delete pFlags;
        }
        delete m_pHitWeapons;
        m_pHitWeapons = 0;
    }
    free(m_psShortValues);
    free(m_plLongValues);
    free(m_pfFloatValues);
}


// Runtime helpers called by the interpreter (named later as they are
// decompiled; the calls must resolve for the execute loop to match).
void* FUN_004eb670(Reference* pReference);                     // 0x004eb670
void* FUN_004e2850(void* pUnknown);                            // 0x004e2850
void FUN_005d6650(Dialogue* pDialogue);                        // 0x005d6650
void FUN_004b9d20(NonDynamicData* pData);                      // 0x004b9d20
void FUN_004b9f30(NonDynamicData* pData);                      // 0x004b9f30
void FUN_004c3d00(NonDynamicData* pData);                      // 0x004c3d00
void FUN_004350a0(void* pUnknown);                             // 0x004350a0
void FUN_0041c780(DataHandler* pData);                         // 0x0041c780
float* FUN_0045d460(void* pUnknown);                             // 0x0045d460
void FUN_0045e5c0(void* pUnknown);                             // 0x0045e5c0
void FUN_00467350(void* pUnknown);                             // 0x00467350
void FUN_00470400(void* pUnknown);                             // 0x00470400
void FUN_00485490(void* pUnknown);                             // 0x00485490
void FUN_0048cfb0(void* pUnknown);                             // 0x0048cfb0
void FUN_0048e350(DataHandler* pData);                         // 0x0048e350
void FUN_004b2170(void* pUnknown);                             // 0x004b2170
void FUN_0050e880(Script* pScript);                            // 0x0050e880
void* FUN_0050ec80(BaseObject* pObject);                       // 0x0050ec80
void* FUN_00521b50(MobileObject* pMobile);                        // 0x00521b50
float* FUN_0055fe60(void* pUnknown);                             // 0x0055fe60
void FUN_00571110(void* pUnknown);                             // 0x00571110
void FUN_0064dbb0(void* pUnknown);                             // 0x0064dbb0
void FUN_0047f750(void* pUnknown);                             // 0x0047f750
void FUN_0047f830(void* pUnknown);                             // 0x0047f830
void FUN_0047f9a0(void* pUnknown);                             // 0x0047f9a0
void FUN_004b3120(void* pUnknown);                             // 0x004b3120
void TES3_updateInventoryCharacterImage();                     // 0x005cd2a0
void TES3_updateFogOfWarRenderState();                         // 0x005eb340
void TES3_PathGrid_Show();                                     // 0x004f4560
void TES3_PathGrid_Hide();                                     // 0x004f48d0
void TES3_MobManager_resetConstantVelocities();                // 0x00563990
void TES3_MobManager_clampAllActors();                         // 0x00563cf0
void TES3_ConsoleLogResult();                                  // 0x005b2c20
void TES3_cellChange();                                        // 0x0045cef0
void HideCursor();                                              // 0x005966f0
void CloseDialogueMenu();                                       // 0x005be5b0
void FUN_0040a7e0(void* pValue);                                // 0x0040a7e0
void FUN_00727530(void* pValue);                                // 0x00727530: operator delete

// NOT MATCHING YET (0x005028a0): the 61-case dispatch and all case bodies
// are in place, but the trace calls in case 0x10e still need their double
// arguments (the original passes the variable values as varargs, which is
// what makes VC6 emit the frame-pointer + and esp,8 prologue).
// The runtime interpreter loop: fetch one opcode, run it, repeat until
// the program counter passes the end of the bytecode.
void Script::Execute(Reference* pReference, ScriptVariables* pVariables, DialogueInfo* pInfo, Reference* pReference2) {
    if (GetSharedStrings()) {
        InfixToPostfix kParser;
        ScriptVariables* pSavedLocalVariables = g_pScriptLocalVariables;
        bool bReferenceSet = false;
        char* pcTrace = g_kThreadSafeStringBuffer.Get();
        DAT_007cebcc = 0;
        DAT_007cead0[0] = 0;
        DAT_007ce944[0] = 0;
        DAT_007cebd0 = 0;
        DAT_007cebd4 = 0;
        DAT_007cebb0 = 0;
        DAT_007cebdd = 0;
        DAT_007cebec = pReference;
        DAT_007cebfc = pInfo;
        DAT_007cebf0 = pReference2;
        if (pReference == 0) {
            DAT_007cebf4 = 0;
        }
        else {
            DAT_007cebf4 = pReference->m_pBaseObject;
        }
        g_pScriptLocalVariables = pVariables;
        if (pVariables == 0) {
            g_pScriptLocalVariables = &m_kVarValues;
        }
        if (DAT_007cebf4 == 0 || pReference == 0 || pReference2 == 0) {
            DAT_007cec18 = 0;
        }
        else {
            pReference->GetAttachedItemData();
            DAT_007cec18 = FUN_0050ec80(DAT_007cebf4);
        }
        BaseObject* pSavedBaseObject = DAT_007cebf4;
        Reference* pSavedReference = DAT_007cebec;
        while (DAT_007cebb0 < m_kHeader.m_uiDataSize) {
            DAT_007cec00 = 0;
            DAT_007cebb4 = 0;
            DAT_007ceba8 = 0;
            if (bReferenceSet && g_uiScriptOpCode != 0x10c) {
                bReferenceSet = false;
                DAT_007cebec = pSavedReference;
                DAT_007cebf4 = pSavedBaseObject;
            }
            FUN_00500510(0);
            if (g_uiScriptOpCode == 0x10c) {
                bReferenceSet = true;
            }
            if (DAT_007cebcc != 0) {
                if (g_uiScriptOpCode != 0x10c) {
                    DAT_007cebcc--;
                }
                continue;
            }
            if ((((*(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) & 0x8000) != 0) &&
                 ((*(unsigned char*)((char*)g_pScriptLocalVariables + 3) & 2) != 0)) &&
                ((0xff < g_uiScriptOpCode && g_uiScriptOpCode < 0x142) ||
                 (0xfff < g_uiScriptOpCode && g_uiScriptOpCode < 0x11bd))) {
                sprintf(pcTrace, "%s > %s", "", "");
                DebugTrace("");
                TES3_ConsoleLogResult();
            }
            switch (g_uiScriptOpCode) {
            case 0x105: {
                double dValue = kParser.FUN_004790e0(DAT_007ce6f8, this, 0x200);
                void* pObject = DAT_007cec08;
                int iIndex = DAT_007cebb4;
                if (0 != 0) {
                    ReportWarning("");
                    m_kHeader.m_uiDataSize = 0;
                    goto done;
                }
                switch (DAT_007ceba8) {
                case 'F':
                case 'L':
                case 'S':
                    DAT_007cebb4 = (int)(float)dValue;
                    break;
                case 'f':
                    if (DAT_007cec04 == 0) {
                        if (DAT_007cec08 == 0) {
                            *(float*)(g_pScriptLocalVariables->m_pfFloatValues + DAT_007cebb4) = (float)dValue;
                            if (pVariables != 0 && DAT_007cebec != 0 && DAT_007cebdd == 0) {
                                DAT_007cebec->SetObjectModified(true);
                            }
                        }
                        else {
                            if (iIndex >= *(int*)((char*)DAT_007cec08 + 0x38)) {
                                ReportWarning("");
                            }
                            *(float*)(*(int*)((char*)DAT_007cec08 + 0x64) + iIndex * 4) = (float)dValue;
                        }
                    }
                    else {
                        ScriptVariables* pVars = ((Reference*)DAT_007cec04)->GetScriptVariables();
                        if (pVars != 0) {
                            pVars = ((Reference*)DAT_007cec04)->GetScriptVariables();
                            *(float*)(pVars->m_pfFloatValues + DAT_007cebb4) = (float)dValue;
                            if (DAT_007cebdd == 0) {
                                ((Reference*)DAT_007cec04)->SetObjectModified(true);
                            }
                        }
                    }
                    break;
                case 'l':
                    if (DAT_007cec04 == 0) {
                        if (DAT_007cec08 == 0) {
                            g_pScriptLocalVariables->m_plLongValues[DAT_007cebb4] = (long)dValue;
                            if (pVariables != 0 && DAT_007cebec != 0 && DAT_007cebdd == 0) {
                                DAT_007cebec->SetObjectModified(true);
                            }
                        }
                        else {
                            if (iIndex >= *(int*)((char*)DAT_007cec08 + 0x34)) {
                                ReportWarning("");
                            }
                            *(long*)(*(int*)((char*)DAT_007cec08 + 0x60) + iIndex * 4) = (long)dValue;
                        }
                    }
                    else {
                        ScriptVariables* pVars = ((Reference*)DAT_007cec04)->GetScriptVariables();
                        if (pVars != 0) {
                            pVars = ((Reference*)DAT_007cec04)->GetScriptVariables();
                            pVars->m_plLongValues[DAT_007cebb4] = (long)dValue;
                            if (DAT_007cebdd == 0) {
                                ((Reference*)DAT_007cec04)->SetObjectModified(true);
                            }
                        }
                    }
                    break;
                case 's':
                    if (DAT_007cec04 == 0) {
                        if (DAT_007cec08 == 0) {
                            g_pScriptLocalVariables->m_psShortValues[DAT_007cebb4] = (short)dValue;
                            if (pVariables != 0 && DAT_007cebec != 0 && DAT_007cebdd == 0) {
                                DAT_007cebec->SetObjectModified(true);
                            }
                        }
                        else {
                            if (iIndex >= *(int*)((char*)DAT_007cec08 + 0x30)) {
                                ReportWarning("");
                            }
                            *(short*)(*(int*)((char*)DAT_007cec08 + 0x5c) + iIndex * 2) = (short)dValue;
                        }
                    }
                    else {
                        ScriptVariables* pVars = ((Reference*)DAT_007cec04)->GetScriptVariables();
                        if (pVars != 0) {
                            pVars = ((Reference*)DAT_007cec04)->GetScriptVariables();
                            pVars->m_psShortValues[DAT_007cebb4] = (short)dValue;
                            if (DAT_007cebdd == 0) {
                                ((Reference*)DAT_007cec04)->SetObjectModified(true);
                            }
                        }
                    }
                    break;
                }
                break;
            }
            case 0x106:
            case 0x108:
                if (((DAT_007cead0[DAT_007cebd0] & 2) == 0) && FUN_004ffcc0() != 0) {
                    DAT_007cead0[DAT_007cebd0] = DAT_007cead0[DAT_007cebd0] | 2;
                }
                else {
                    DAT_007cebcc += DAT_007cebc0;
                }
                break;
            case 0x107:
                if ((DAT_007cead0[DAT_007cebd0] & 2) == 0) {
                    DAT_007cead0[DAT_007cebd0] = DAT_007cead0[DAT_007cebd0] | 2;
                }
                else {
                    DAT_007cebcc += DAT_007cebc0;
                }
                break;
            case 0x109:
                if (DAT_007cebd0 != 0) {
                    DAT_007cebd0--;
                }
                DAT_007cead0[DAT_007cebd0] = 0;
                break;
            case 0x10a:
                if (FUN_004ffcc0() == 0) {
                    DAT_007ce944[DAT_007cebd4] = DAT_007ce944[DAT_007cebd4] & ~2;
                    DAT_007cebcc += DAT_007cebc0;
                }
                else {
                    DAT_007ce944[DAT_007cebd4] = DAT_007ce944[DAT_007cebd4] | 2;
                }
                break;
            case 0x10b:
                if ((DAT_007ce944[DAT_007cebd4] & 2) != 0) {
                    DAT_007cebb0 = DAT_007ce91c[DAT_007cebd4];
                }
                if (DAT_007cebd4 != 0) {
                    DAT_007cebd4--;
                }
                DAT_007ce944[DAT_007cebd4] = 0;
                break;
            case 0x10d:
                switch (DAT_007ceba8) {
                case 'L':
                    DAT_007cec00 = (void*)DAT_007cebb4;
                    ConsolePrintf(g_pWorldController, "%s", ((BaseObject*)DAT_007cebb4)->GetObjectID());
                    break;
                case 'F':
                    DAT_007cec00 = (void*)DAT_007cebb4;
                    ConsolePrintf(g_pWorldController, "%s", ((BaseObject*)DAT_007cebb4)->GetObjectID());
                    break;
                case 'S':
                    DAT_007cec00 = (void*)DAT_007cebb4;
                    ConsolePrintf(g_pWorldController, "%s", ((BaseObject*)DAT_007cebb4)->GetObjectID());
                    break;
                case 'f':
                    if (DAT_007cec04 == 0) {
                        if (DAT_007cec08 == 0) {
                            void* pVars = DAT_007cebec->GetItemDataScript();
                            if (DAT_007cebb4 >= *(int*)((char*)pVars + 0x38)) {
                                ReportWarning("");
                            }
                            pVars = DAT_007cebec->GetItemDataScript();
                            ConsolePrintf(g_pWorldController, "%s", ((BaseObject*)*(int*)((char*)pVars + 0x64))->GetObjectID());
                        }
                        else {
                            if (DAT_007cebb4 >= *(int*)((char*)DAT_007cec08 + 0x34)) {
                                ReportWarning("");
                            }
                            if (DAT_007cebb4 >= *(int*)((char*)DAT_007cec08 + 0x38)) {
                                ReportWarning("");
                            }
                            ConsolePrintf(g_pWorldController, "%s", ((BaseObject*)*(int*)((char*)DAT_007cec08 + 0x64))->GetObjectID());
                        }
                    }
                    else {
                        void* pVars = DAT_007cebec->GetItemDataScript();
                        if (DAT_007cebb4 >= *(int*)((char*)pVars + 0x38)) {
                            ReportWarning("");
                        }
                        pVars = DAT_007cebec->GetItemDataScript();
                        ((Reference*)DAT_007cec04)->GetScriptVariables();
                        ConsolePrintf(g_pWorldController, "%s", ((BaseObject*)*(int*)((char*)pVars + 0x64))->GetObjectID());
                    }
                    break;
                case 'l':
                    if (DAT_007cec04 == 0) {
                        if (DAT_007cec08 == 0) {
                            void* pVars = DAT_007cebec->GetItemDataScript();
                            if (DAT_007cebb4 >= *(int*)((char*)pVars + 0x34)) {
                                ReportWarning("");
                            }
                            pVars = DAT_007cebec->GetItemDataScript();
                            ConsolePrintf(g_pWorldController, "%s", ((BaseObject*)*(int*)((char*)pVars + 0x60))->GetObjectID());
                        }
                        else {
                            if (DAT_007cebb4 >= *(int*)((char*)DAT_007cec08 + 0x34)) {
                                ReportWarning("");
                            }
                            if (DAT_007cebb4 >= *(int*)((char*)DAT_007cec08 + 0x34)) {
                                ReportWarning("");
                            }
                            ConsolePrintf(g_pWorldController, "%s", ((BaseObject*)*(int*)((char*)DAT_007cec08 + 0x60))->GetObjectID());
                        }
                    }
                    else {
                        void* pVars = DAT_007cebec->GetItemDataScript();
                        if (DAT_007cebb4 >= *(int*)((char*)pVars + 0x34)) {
                            ReportWarning("");
                        }
                        pVars = DAT_007cebec->GetItemDataScript();
                        ((Reference*)DAT_007cec04)->GetScriptVariables();
                        ConsolePrintf(g_pWorldController, "%s", ((BaseObject*)*(int*)((char*)pVars + 0x60))->GetObjectID());
                    }
                    break;
                case 's':
                    if (DAT_007cec04 == 0) {
                        if (DAT_007cec08 == 0) {
                            void* pVars = DAT_007cebec->GetItemDataScript();
                            if (DAT_007cebb4 >= *(int*)((char*)pVars + 0x30)) {
                                ReportWarning("");
                            }
                            pVars = DAT_007cebec->GetItemDataScript();
                            ConsolePrintf(g_pWorldController, "%s", ((BaseObject*)*(int*)((char*)pVars + 0x5c))->GetObjectID());
                        }
                        else {
                            if (DAT_007cebb4 >= *(int*)((char*)DAT_007cec08 + 0x30)) {
                                ReportWarning("");
                            }
                            if (DAT_007cebb4 >= *(int*)((char*)DAT_007cec08 + 0x30)) {
                                ReportWarning("");
                            }
                            ConsolePrintf(g_pWorldController, "%s", ((BaseObject*)*(int*)((char*)DAT_007cec08 + 0x5c))->GetObjectID());
                        }
                    }
                    else {
                        void* pVars = DAT_007cebec->GetItemDataScript();
                        if (DAT_007cebb4 >= *(int*)((char*)pVars + 0x30)) {
                            ReportWarning("");
                        }
                        pVars = DAT_007cebec->GetItemDataScript();
                        ((Reference*)DAT_007cec04)->GetScriptVariables();
                        ConsolePrintf(g_pWorldController, "%s", ((BaseObject*)*(int*)((char*)pVars + 0x5c))->GetObjectID());
                    }
                    break;
                }
                break;
            case 0x10e:
                break;
            case 0x10f:
                *(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) ^= 1;
                *(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) ^= 0x40000;
                *(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) ^= 0x80000;
                *(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) ^= 0x100000;
                if (DAT_007cebdc != 0) {
                    ConsolePrintf(g_pWorldController, "%s", "");
                    ConsolePrintf(g_pWorldController, "%s", "");
                    ConsolePrintf(g_pWorldController, "%s", "");
                    ConsolePrintf(g_pWorldController, "%s", "");
                }
                break;
            case 0x110:
                *(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) ^= 1;
                if (DAT_007cebdc != 0) {
                    ConsolePrintf(g_pWorldController, "%s", "");
                }
                break;
            case 0x111:
                break;
            case 0x112:
                *(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) ^= 4;
                if (DAT_007cebdc != 0) {
                    ConsolePrintf(g_pWorldController, "%s", "");
                }
                break;
            case 0x113:
                *(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) ^= 8;
                *(unsigned char*)((char*)g_pDataHandler + 0xda) = (*(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) >> 3) & 1;
                if (DAT_007cebdc != 0) {
                    ConsolePrintf(g_pWorldController, "%s", "");
                }
                break;
            case 0x114:
                *(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) ^= 0x10;
                if (*(unsigned char*)((char*)g_pDataHandler + 0xac) == 0) {
                    g_pDataHandler->SetDisplayCellBorders(false);
                }
                if (DAT_007cebdc != 0) {
                    ConsolePrintf(g_pWorldController, "%s", "");
                }
                break;
            case 0x115:
                *(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) ^= 0x20;
                if ((*(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) & 0x20) == 0) {
                    (*(void(**)(void))(*(void**)((char*)g_pWorldController + 0x2e4)))();
                }
                else {
                    (*(void(**)(void))(*(void**)((char*)g_pWorldController + 0x2e4)))();
                }
                if (DAT_007cebdc != 0) {
                    ConsolePrintf(g_pWorldController, "%s", "");
                }
                break;
            case 0x116:
                *(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) ^= 0x40;
                if ((*(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) & 0x40) == 0) {
                    (*(void(**)(void))((char*)*(void**)((char*)*(void**)((char*)g_pDataHandler + 0x8c) + 0x0) + 0x50))();
                    (*(void(**)(void))((char*)*(void**)((char*)*(void**)((char*)g_pDataHandler + 0x90) + 0x0) + 0x50))();
                }
                else {
                    (*(void(**)(void))((char*)*(void**)((char*)*(void**)((char*)g_pDataHandler + 0x8c) + 0x0) + 0x50))();
                    (*(void(**)(void))((char*)*(void**)((char*)*(void**)((char*)g_pDataHandler + 0x90) + 0x0) + 0x50))();
                }
                (*(void(**)(void))((char*)*(void**)((char*)*(void**)((char*)g_pDataHandler + 0x94) + 0x0) + 0x50))();
                if (DAT_007cebdc != 0) {
                    ConsolePrintf(g_pWorldController, "%s", "");
                }
                break;
            case 0x117:
                *(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) ^= 0x80;
                if ((*(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) & 0x80) == 0) {
                    *(unsigned short*)(*(int*)((char*)g_pGame + 0xb0) + 0x14) &= 0xfffe;
                }
                else {
                    *(unsigned char*)(*(int*)((char*)g_pGame + 0xb0) + 0x14) |= 1;
                }
                if (DAT_007cebdc != 0) {
                    ConsolePrintf(g_pWorldController, "%s", "");
                }
                break;
            case 0x118:
                *(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) ^= 0x100;
                if ((*(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) & 0x100) == 0) {
                    *(unsigned char*)((char*)g_pDataHandler + 0xd8) = 1;
                    TES3_MobManager_clampAllActors();
                }
                else {
                    *(unsigned char*)((char*)g_pDataHandler + 0xd8) = 0;
                    TES3_MobManager_resetConstantVelocities();
                }
                if (DAT_007cebdc != 0) {
                    ConsolePrintf(g_pWorldController, "%s", "");
                }
                break;
            case 0x119:
                *(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) ^= 0x200;
                if ((*(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) & 0x200) == 0) {
                    g_pDataHandler->SetActorCollisionBoxesDisplay(false, false);
                    *(unsigned char*)((char*)g_pDataHandler + 0xd9) = 0;
                }
                else {
                    g_pDataHandler->SetActorCollisionBoxesDisplay(false, false);
                    *(unsigned char*)((char*)g_pDataHandler + 0xd9) = 1;
                }
                FUN_0041c780(g_pDataHandler);
                if (DAT_007cebdc != 0) {
                    ConsolePrintf(g_pWorldController, "%s", "");
                }
                break;
            case 0x11a:
                *(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) ^= 0x400;
                if ((*(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) & 0x400) == 0) {
                    (*(void(**)(void))((char*)*(void**)((char*)*(void**)((char*)g_pGame + 0xbc) + 0x0) + 0x50))();
                }
                else {
                    (*(void(**)(void))((char*)*(void**)((char*)*(void**)((char*)g_pGame + 0xbc) + 0x0) + 0x50))();
                }
                if (DAT_007cebdc != 0) {
                    ConsolePrintf(g_pWorldController, "%s", "");
                }
                break;
            case 0x11b:
                *(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) ^= 0x800;
                (*(void(**)(void))((char*)*(void**)((char*)*(void**)((char*)g_pGame + 0xac) + 0x0) + 0x50))();
                if (DAT_007cebdc != 0) {
                    ConsolePrintf(g_pWorldController, "%s", "");
                }
                break;
            case 0x11c:
                *(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) ^= 0x1000;
                (*(void(**)(void))((char*)*(void**)((char*)*(void**)((char*)g_pGame + 0xc8) + 0x0) + 0x50))();
                if (DAT_007cebdc != 0) {
                    ConsolePrintf(g_pWorldController, "%s", "");
                }
                break;
            case 0x11d:
                *(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) ^= 0x2000;
                if ((*(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) & 0x2000) == 0) {
                    (*(void(**)(void))((char*)*(void**)((char*)*(void**)((char*)g_pGame + 0xb8) + 0x0) + 0x50))();
                }
                else {
                    (*(void(**)(void))((char*)*(void**)((char*)*(void**)((char*)g_pGame + 0xb8) + 0x0) + 0x50))();
                    *(unsigned char*)((char*)g_pDataHandler + 0x2d43) = 1;
                }
                if (DAT_007cebdc != 0) {
                    ConsolePrintf(g_pWorldController, "%s", "");
                }
                break;
            case 0x11e:
                *(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) ^= 0x4000;
                if ((*(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) & 0x4000) != 0) {
                    HideCursor();
                    CloseDialogueMenu();
                }
                if (DAT_007cebdc != 0) {
                    ConsolePrintf(g_pWorldController, "%s", "");
                }
                break;
            case 0x11f:
                if (*(char*)((char*)g_pDataHandler + 0xb4dd) != 0 && (FUN_0048cfb0(0), *(int*)((char*)g_pWorldController + 0x84) != 0)) {
                    (*(void(**)(bool))((char*)**(void***)((char*)g_pWorldController + 0x2e4) + 0))(false);
                    FUN_004350a0(0);
                }
                break;
            case 0x120:
                if (*(char*)((char*)g_pDataHandler + 0xb4dd) == 0) {
                    (*(void(**)(bool))((char*)**(void***)((char*)g_pWorldController + 0x2e4) + 0))(false);
                    FUN_0048cfb0(0);
                }
                break;
            case 0x121:
                if (*(char*)((char*)g_pDataHandler + 0xb4dd) == 0) {
                    (*(void(**)(bool))((char*)**(void***)((char*)g_pWorldController + 0x2e4) + 0))(false);
                    FUN_0048cfb0(0);
                }
                break;
            case 0x122:
                FUN_004c3d00(g_pDataHandler->m_pNonDynamicData);
                break;
            case 0x123: {
                if ((char*)*(void**)((char*)g_pGame + 0x94) != 0) {
                    FUN_0047f830(0);
                    FUN_00727530(*(void**)((char*)g_pGame + 0x94));
                }
                DAT_007c9794 = (void*)0x0041d8a0;
                void* pNew = operator new(0x20);
                if (pNew == 0) {
                    pNew = 0;
                }
                else {
                    FUN_0047f750(pNew);
                }
                *(void**)((char*)g_pGame + 0x94) = pNew;
                FUN_0047f9a0(0);
                FUN_0047f9a0(0);
                FUN_0047f9a0(0);
                FUN_0047f9a0(0);
                FUN_0047f9a0(0);
                break;
            }
            case 0x124:
                goto done;
            case 0x125:
                if (DAT_007cec0c == 1) {
                    *(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) ^= 0x8000;
                    if (DAT_007cebdc != 0) {
                        ConsolePrintf(g_pWorldController, "%s", "");
                    }
                }
                else if ((*(unsigned char*)((char*)g_pScriptLocalVariables + 3) & 2) == 0) {
                    *(unsigned char*)((char*)g_pScriptLocalVariables + 3) |= 2;
                }
                else {
                    *(unsigned char*)((char*)g_pScriptLocalVariables + 3) = 0;
                }
                break;
            case 0x126:
                FUN_0064dbb0(0);
                break;
            case 0x127:
                *(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) ^= 0x10000;
                if (DAT_007cebdc != 0) {
                    ConsolePrintf(g_pWorldController, "%s", "");
                }
                break;
            case 0x128:
                if (*(char*)((char*)g_pWorldController->GetMobilePlayer() + 0x5b4) == 0) {
                    g_pWorldController->GetMobilePlayer()->GetVanityState();
                    g_pWorldController->GetMobilePlayer()->SetVanityState(0);
                    if (DAT_007cebdc != 0) {
                        g_pWorldController->GetMobilePlayer()->GetVanityState();
                        ConsolePrintf(g_pWorldController, "%s", "");
                    }
                }
                else if (DAT_007cebdc != 0) {
                    ConsolePrintf(g_pWorldController, "%s", "");
                }
                break;
            case 0x129:
                *(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) ^= 0x20000;
                if ((*(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) & 0x20000) == 0) {
                    (*(void(**)(void))((char*)*(void**)((char*)*(void**)((char*)g_pDataHandler + 0x2d3b) + 0xb4) + 0x50))();
                }
                else {
                    (*(void(**)(void))((char*)*(void**)((char*)*(void**)((char*)g_pDataHandler + 0x2d3b) + 0xb4) + 0x50))();
                }
                if (DAT_007cebdc != 0) {
                    ConsolePrintf(g_pWorldController, "%s", "");
                }
                break;
            case 0x12a:
                if (DAT_007cebec != 0) {
                    FUN_0050e880(this);
                }
                break;
            case 0x12b:
                *(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) ^= 0x40000;
                if (DAT_007cebdc != 0) {
                    ConsolePrintf(g_pWorldController, "%s", "");
                }
                break;
            case 0x12c:
                *(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) ^= 0x80000;
                if (DAT_007cebdc != 0) {
                    ConsolePrintf(g_pWorldController, "%s", "");
                }
                break;
            case 0x12d:
                *(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) ^= 0x100000;
                if (DAT_007cebdc != 0) {
                    ConsolePrintf(g_pWorldController, "%s", "");
                }
                break;
            case 0x12e:
                (*(void(**)(void))((char*)*(void**)((char*)*(void**)((char*)g_pWorldController + 0x30) + 0x0) + 0x80))();
                TES3_updateInventoryCharacterImage();
                FUN_00485490(0);
                break;
            case 0x12f:
                if (DAT_007cebec != 0 && DAT_007cebec->GetAttachedAnimationData() != 0) {
                    void* pAnim = DAT_007cebec->GetAttachedAnimationData();
                    MobileObject* pMobile = DAT_007cebec->GetAttachedMobileObject();
                    if (pMobile != 0 && (*(char(**)(void))(*(void**)((char*)*(void**)pMobile + 0x24)))() != 0) {
                        ConsolePrintf(g_pWorldController, "%s", "");
                        ConsolePrintf(g_pWorldController, "%s", "");
                        ConsolePrintf(g_pWorldController, "%s", "");
                    }
                    ConsolePrintf(g_pWorldController, "%s", "");
                    FUN_00470400(0);
                    if (pMobile == 0 || (*(char(**)(void))(*(void**)((char*)*(void**)pMobile + 0x24)))() == 0 || (char*)*(void**)((char*)pMobile + 0x14) == 0) {
                        ConsolePrintf(g_pWorldController, "%s", "");
                    }
                    else {
                        (*(void(**)(void))((char*)*(void**)((char*)*(void**)((char*)pMobile + 0x14) + 0x0) + 0x2c))();
                        ConsolePrintf(g_pWorldController, "Move / Attack / Delta /");
                    }
                    if (*(char*)((char*)pAnim + 0x38) != -1) {
                        ConsolePrintf(g_pWorldController, "%s", "");
                    }
                    if (*(char*)((char*)pAnim + 0x39) != -1) {
                        ConsolePrintf(g_pWorldController, "%s", "");
                    }
                    if (*(char*)((char*)pAnim + 0x3a) != -1) {
                        ConsolePrintf(g_pWorldController, "%s", "");
                    }
                }
                break;
            case 0x130:
                *(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) ^= 0x400000;
                if (DAT_007cebdc != 0) {
                    ConsolePrintf(g_pWorldController, "%s", "");
                }
                break;
            case 0x131: {
                float* pfPos = (float*)FUN_0045d460(0);
                DAT_007cea48 = pfPos[0];
                DAT_007cea4c = pfPos[1];
                DAT_007cea50 = pfPos[2];
                pfPos = (float*)FUN_0055fe60(0);
                if (DAT_007cea48 != pfPos[0] || DAT_007cea4c != pfPos[1] || DAT_007cea50 != pfPos[2]) {
                    FUN_0048e350(g_pDataHandler);
                    FUN_00467350(0);
                    FUN_0045e5c0(0);
                    FUN_0040a7e0(&DAT_007cea48);
                    TES3_cellChange();
                }
                break;
            }
            case 0x132:
                *(unsigned char*)((char*)g_pDataHandler + 0x2d4f) = (*(unsigned char*)((char*)g_pDataHandler + 0x2d4f) == 0);
                break;
            case 0x133:
                if (DAT_007cebec != 0) {
                    MobileObject* pMobile = DAT_007cebec->GetAttachedMobileObject();
                    if ((*(char(**)(void))(*(void**)((char*)*(void**)pMobile + 0x24)))() != 0) {
                        void* pList = FUN_00521b50(pMobile);
                        void* pSaved = (char*)*(void**)((char*)pList + 0x10);
                        for (IteratedList::Node* pNode = g_pScriptLocalVariables->m_pHitWeapons->GetFirst(); pNode != 0; pNode = g_pScriptLocalVariables->m_pHitWeapons->GetNext()) {
                            if (pNode->m_pData != 0) {
                                ConsolePrintf(g_pWorldController, "%s", ((BaseObject*)*(void**)((char*)*(void**)((char*)pNode->m_pData + 0x14) + 0x28))->GetObjectID());
                            }
                        }
                        *(void**)((char*)pList + 0x10) = pSaved;
                    }
                }
                break;
            case 0x134:
                if (DAT_007cebec != 0) {
                    MobileObject* pMobile = DAT_007cebec->GetAttachedMobileObject();
                    if ((*(char(**)(void))(*(void**)((char*)*(void**)pMobile + 0x24)))() != 0) {
                        void* pList = FUN_00521b50(pMobile);
                        void* pSaved = (char*)*(void**)((char*)pList + 0x10);
                        for (IteratedList::Node* pNode = g_pScriptLocalVariables->m_pHitWeapons->GetFirst(); pNode != 0; pNode = g_pScriptLocalVariables->m_pHitWeapons->GetNext()) {
                            if (pNode->m_pData != 0) {
                                ConsolePrintf(g_pWorldController, "%s", ((BaseObject*)*(void**)((char*)*(void**)((char*)pNode->m_pData + 0x14) + 0x28))->GetObjectID());
                            }
                        }
                        *(void**)((char*)pList + 0x10) = pSaved;
                    }
                }
                break;
            case 0x135:
                ConsolePrintf(g_pWorldController, "ToggleScripts - toggle scripts");
                ConsolePrintf(g_pWorldController, "TestInteriorCells\t- start interior cell test");
                ConsolePrintf(g_pWorldController, "TestCells\t- start exterior cell test");
                ConsolePrintf(g_pWorldController, "FixMe\t- Fix Me");
                ConsolePrintf(g_pWorldController, "TFOW\t- toggle fog of war");
                ConsolePrintf(g_pWorldController, "MOTO\t- move one to one");
                ConsolePrintf(g_pWorldController, "TWF\t- toggle wireframe");
                ConsolePrintf(g_pWorldController, "TWA\t- toggle water");
                ConsolePrintf(g_pWorldController, "TVM\t- toggle vanity mode");
                ConsolePrintf(g_pWorldController, "TTS\t- toggle texture string");
                ConsolePrintf(g_pWorldController, "TST\t- toggle stats");
                ConsolePrintf(g_pWorldController, "TSO\t- toggle script output");
                ConsolePrintf(g_pWorldController, "TPG\t- toggle path grid display");
                ConsolePrintf(g_pWorldController, "TMS\t- toggle magic stats");
                ConsolePrintf(g_pWorldController, "TLF\t- toggle load fade");
                ConsolePrintf(g_pWorldController, "TKS\t- toggle kill stats");
                ConsolePrintf(g_pWorldController, "TGM\t- toggle god mode");
                ConsolePrintf(g_pWorldController, "TDT\t- toggle debug text");
                ConsolePrintf(g_pWorldController, "TDS\t- toggle dialog stats");
                ConsolePrintf(g_pWorldController, "TFH\t- toggle full help");
                ConsolePrintf(g_pWorldController, "TCS\t- toggle combat stats");
                ConsolePrintf(g_pWorldController, "TCL\t- toggle collision");
                ConsolePrintf(g_pWorldController, "TCG\t- toggle collision grid");
                ConsolePrintf(g_pWorldController, "TCB\t- toggle collision boxes");
                ConsolePrintf(g_pWorldController, "TAI\t- toggle AI");
                ConsolePrintf(g_pWorldController, "T3D\t- test models");
                ConsolePrintf(g_pWorldController, "SSG\t- show scene graph");
                ConsolePrintf(g_pWorldController, "SCT\t- stop cell test");
                ConsolePrintf(g_pWorldController, "ORI\t- output reference info");
                ConsolePrintf(g_pWorldController, "TW\t\t- toggle world");
                ConsolePrintf(g_pWorldController, "TS\t\t- toggle sky");
                ConsolePrintf(g_pWorldController, "TM\t\t- toggle menus");
                ConsolePrintf(g_pWorldController, "TL\t\t- toggle lights");
                ConsolePrintf(g_pWorldController, "TG\t\t- toggle grid");
                ConsolePrintf(g_pWorldController, "TB\t\t- toggle borders");
                ConsolePrintf(g_pWorldController, "SV\t\t- show variables");
                ConsolePrintf(g_pWorldController, "ST\t\t- show targets");
                ConsolePrintf(g_pWorldController, "SG\t\t- show group");
                ConsolePrintf(g_pWorldController, "SA\t\t- show animation");
                ConsolePrintf(g_pWorldController, "RA\t\t- reset actors");
                ConsolePrintf(g_pWorldController, "PT\t\t- purge textures");
                ConsolePrintf(g_pWorldController, "BC\t\t- beta comment");
                break;
            case 0x136:
                *(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) ^= 0x800000;
                if (*(unsigned char*)((char*)g_pDataHandler + 0xac) == 0) {
                    for (int i = 4; i < 0x28; i += 4) {
                        for (int j = 3; j != 0; j--) {
                            if (*(void**)((char*)g_pDataHandler + i + 4) != 0 && FUN_004e2850(0) != 0) {
                                if ((((*(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24)) >> 0x17) & 1) == 0) {
                                    TES3_PathGrid_Hide();
                                }
                                else {
                                    TES3_PathGrid_Show();
                                }
                            }
                        }
                    }
                }
                else {
                    if (FUN_004e2850(0) != 0) {
                        if ((((*(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24)) >> 0x17) & 1) == 0) {
                            TES3_PathGrid_Hide();
                        }
                        else {
                            TES3_PathGrid_Show();
                        }
                    }
                }
                if (DAT_007cebdc != 0) {
                    ConsolePrintf(g_pWorldController, "%s", "");
                }
                break;
            case 0x137:
                *(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) ^= 0x1000000;
                if (DAT_007cebdc != 0) {
                    ConsolePrintf(g_pWorldController, "%s", "");
                }
                break;
            case 0x138:
                if (*(char*)((char*)g_pDataHandler + 0xb4dd) == 0) {
                    (*(void(**)(bool))((char*)**(void***)((char*)g_pWorldController + 0x2e4) + 0))(false);
                    FUN_0048cfb0(0);
                }
                break;
            case 0x139:
                if (g_pDataHandler->m_pNonDynamicData->GetGameFile(0) != 0) {
                    FUN_0048cfb0(0);
                }
                break;
            case 0x13a:
                *(unsigned int*)(*(int*)((char*)g_pWorldController + 0x2e4) + 0x24) ^= 0x2000000;
                TES3_updateFogOfWarRenderState();
                if (DAT_007cebdc != 0) {
                    ConsolePrintf(g_pWorldController, "%s", "");
                }
                break;
            case 0x13b:
                if (DAT_007cebec == 0) {
                    ConsolePrintf(g_pWorldController, "%s", "");
                }
                else {
                    ConsolePrintf(g_pWorldController, "%s", "");
                    ConsolePrintf(g_pWorldController, "%s", ((BaseObject*)DAT_007cebf4)->GetObjectID());
                    ConsolePrintf(g_pWorldController, "%s", "");
                    ConsolePrintf(g_pWorldController, "%s", "");
                    ConsolePrintf(g_pWorldController, "%s", "");
                    if (DAT_007cebf4->GetSourceMod() == 0) {
                        ConsolePrintf(g_pWorldController, "%s", "");
                    }
                    else {
                        ConsolePrintf(g_pWorldController, "%s", DAT_007cebf4->GetSourceMod());
                    }
                    void* pCell = FUN_004eb670(DAT_007cebec);
                    if (pCell == 0) {
                        ConsolePrintf(g_pWorldController, "%s", "");
                    }
                    else {
                        if (((Cell*)pCell)->IsInterior() == 0) {
                            ((Cell*)pCell)->GetExteriorGridY();
                            ((Cell*)pCell)->GetExteriorGridX();
                            ConsolePrintf(g_pWorldController, "%s", ((BaseObject*)pCell)->GetObjectID());
                        }
                        else {
                            ConsolePrintf(g_pWorldController, "%s", ((BaseObject*)pCell)->GetObjectID());
                        }
                    }
                    void* pStack = (char*)*(void**)((char*)DAT_007cebec + 0x10);
                    if (pStack == 0) {
                        ConsolePrintf(g_pWorldController, "%s", "");
                    }
                    else {
                        if (*(int*)((char*)pStack + 0x18) == 0) {
                            ConsolePrintf(g_pWorldController, "%s", "");
                        }
                        if (((BaseObject*)pStack)->GetRaceID() != 0) {
                            ConsolePrintf(g_pWorldController, "%s", "");
                        }
                    }
                    Reference* pBase = DAT_007cebec->GetLeveledBaseReference();
                    if (pBase != 0) {
                        pBase = DAT_007cebec->GetLeveledBaseReference();
                        ConsolePrintf(g_pWorldController, "%s", ((BaseObject*)pBase->m_pBaseObject)->GetObjectID());
                        ConsolePrintf(g_pWorldController, "%s", "");
                        ConsolePrintf(g_pWorldController, "%s", "");
                        ConsolePrintf(g_pWorldController, "%s", "");
                        if (pBase->m_pBaseObject->GetSourceMod() == 0) {
                            ConsolePrintf(g_pWorldController, "%s", "");
                        }
                        else {
                            ConsolePrintf(g_pWorldController, "%s", pBase->m_pBaseObject->GetSourceMod());
                        }
                        void* pCell2 = FUN_004eb670(pBase);
                        if (pCell2 == 0) {
                            ConsolePrintf(g_pWorldController, "%s", "");
                        }
                        else {
                            if (((Cell*)pCell2)->IsInterior() == 0) {
                                ((Cell*)pCell2)->GetExteriorGridY();
                                ((Cell*)pCell2)->GetExteriorGridX();
                                ConsolePrintf(g_pWorldController, "%s", ((BaseObject*)pCell2)->GetObjectID());
                            }
                            else {
                                ConsolePrintf(g_pWorldController, "%s", ((BaseObject*)pCell2)->GetObjectID());
                            }
                        }
                    }
                    ConsolePrintf(g_pWorldController, "%s", "");
                }
                break;
            case 0x13c:
                FUN_00571110(0);
                if (DAT_007cebdc != 0) {
                    ConsolePrintf(g_pWorldController, "%s", "");
                }
                break;
            case 0x13d:
                break;
            case 0x13e:
                break;
            case 0x13f:
                DAT_007d5bb8 = 1;
                break;
            case 0x140:
                FUN_004b9f30(g_pDataHandler->m_pNonDynamicData);
                break;
            case 0x141:
                FUN_004b9d20(g_pDataHandler->m_pNonDynamicData);
                break;
            default:
                if (0xfff < g_uiScriptOpCode) {
                    executeScriptOpCode(g_uiScriptOpCode, 0, 0);
                }
                break;
            }
        }
done:
        g_pScriptLocalVariables = pSavedLocalVariables;
    }
}

Script::~Script() {
    free(m_ppcShortVarNames);
    free(m_ppcLongVarNames);
    free(m_ppcFloatVarNames);
    free(m_pcVarNames);
    free(m_pucMachineCode);
    free(m_pUnknown54);
}

ScriptVariables* Script::FUN_004ff600() {
    if (!m_kHeader.m_uiShortCount && !m_kHeader.m_uiLongCount && !m_kHeader.m_uiFloatCount
        && (!m_kVarValues.m_pHitWeapons || !m_kVarValues.m_pHitWeapons->m_uiCount)) {
        return 0;
    }
    ScriptVariables* pVariables = new ScriptVariables;
    if (m_kHeader.m_uiShortCount) {
        unsigned int uiSize = m_kHeader.m_uiShortCount * sizeof(short);
        pVariables->m_psShortValues = (short*)malloc(uiSize);
        memcpy(pVariables->m_psShortValues, m_kVarValues.m_psShortValues, uiSize);
    }
    if (m_kHeader.m_uiLongCount) {
        unsigned int uiSize = m_kHeader.m_uiLongCount * sizeof(long);
        pVariables->m_plLongValues = (long*)malloc(uiSize);
        memcpy(pVariables->m_plLongValues, m_kVarValues.m_plLongValues, uiSize);
    }
    if (m_kHeader.m_uiFloatCount) {
        unsigned int uiSize = m_kHeader.m_uiFloatCount * sizeof(float);
        pVariables->m_pfFloatValues = (float*)malloc(uiSize);
        memcpy(pVariables->m_pfFloatValues, m_kVarValues.m_pfFloatValues, uiSize);
    }
    if (m_kVarValues.m_pHitWeapons) pVariables->CopyHitFlags(&m_kVarValues);
    return pVariables;
}
