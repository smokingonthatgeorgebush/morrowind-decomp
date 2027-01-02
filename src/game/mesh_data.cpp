// The model loader's entries: a loaded mesh and a loaded .kf file.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <game/animation_group.h>
#include <game/asset_files.h>
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/empty_node.h>
#include <game/keyframe_sequence.h>
#include <game/mesh_data.h>
#include <game/node_cast.h>
#include <game/node_children.h>
#include <game/node_properties.h>
#include <game/stream.h>
#include <ni/NiClasses.h>

extern char g_szTextures[];          // 0x00775a58
extern char g_acStreamError[];       // 0x007ddd58: working name

void SetTexturePath(const char* pcPath);   // 0x006c4b30: working name
// Reads a sequence from a .kf file; null if it cannot. Working name.
KeyframeSequence* LoadKeyframeSequence(const char* pcPath, const char* pcName, int iUnused);   // 0x0070f8d0

MeshHolder::~MeshHolder() {   // 0x004edb70
    m_spMesh = 0;
    delete m_pcPath;
}

// Defining the destructor first keeps VC6 from merging the two copies of pcPath.
MeshHolder::MeshHolder(const char* pcPath) {   // 0x004ed6c0
    TES3::Stream kStream;
    bool bAttached = false;
    m_usReferenceCount = 0;
    m_pcPath = new char[strlen(pcPath) + 1];
    strcpy(m_pcPath, pcPath);
    SetTexturePath(g_szTextures);
    void* pTextures = g_pDataHandler->m_pTextures;
    kStream.SetTextureMap(pTextures);
    char szPath[MAX_PATH];
    memset(szPath, 0, sizeof(szPath));
    if (!_strnicmp(pcPath, "Meshes\\", 7)) {
        strcpy(szPath, pcPath);
    } else if (m_pcPath[1] == ':') {
        strcpy(szPath, pcPath);
    } else {
        sprintf(szPath, "%s\\%s", "Meshes", pcPath);
    }
    if (!kStream.Load(szPath)) {
        ReportWarning("Model Load Error: %s in %s.\r\nWill use the default object Marker_Error.NIF.\r\n", g_acStreamError, m_pcPath);
        memset(szPath, 0, sizeof(szPath));
        sprintf(szPath, "%s\\Marker_Error.NIF", "Meshes");
        delete m_pcPath;
        m_pcPath = new char[strlen(szPath) + 1];
        strcpy(m_pcPath, szPath);
        if (!kStream.Load(szPath)) {
            m_spMesh = 0;
            return;
        }
    }
    NiNode* pRoot = (NiNode*)kStream.GetObjectAt(0);
    if (pRoot && IsKindOf(pRoot, &NiNode::m_RTTI)) {
        // A skeleton's root bone gets a node above it.
        const char* pcName = NODE_PROPERTIES(pRoot)->GetName();
        if (pcName && !_stricmp("Bip01", pcName)) {
            m_spMesh = new EmptyNode;
            ((DetachingNode*)(NiNode*)m_spMesh)->SetChildAt(0, pRoot);
        } else {
            m_spMesh = pRoot;
        }
        bAttached = true;
    } else {
        // A file without a root node: everything in it that can be shown.
        m_spMesh = new EmptyNode;
        unsigned int uiChild = 0;
        for (unsigned int i = 0; i < kStream.GetObjectCount(); i++) {
            NiAVObject* pObject = (NiAVObject*)kStream.GetObjectAt(i);
            if (pObject && (IsKindOf(pObject, &NiNode::m_RTTI) || IsKindOf(pObject, &NiGeometry::m_RTTI))) {
                ((DetachingNode*)(NiNode*)m_spMesh)->SetChildAt(uiChild++, pObject);
                bAttached = true;
            }
        }
    }
    if (bAttached) {
        m_usReferenceCount++;
    } else {
        m_spMesh = 0;
    }
}

KeyframeDefinition::KeyframeDefinition(const char* pcPath, const char* pcName) {   // 0x004edbf0
    m_usReferenceCount = 0;
    m_sGroupCount = 0;
    m_pAnimationGroups = 0;
    char szPath[MAX_PATH];
    GetSplitModelPath(pcPath, "KF", szPath, false);
    m_pcName = new char[strlen(pcPath) + 1];
    strcpy((char*)m_pcName, pcPath);
    memset(m_apSequences, 0, sizeof(m_apSequences));
    m_apSequences[0] = LoadKeyframeSequence(szPath, pcName, 0);
    if (m_apSequences[0]) {
        m_usReferenceCount++;
        m_sGroupCount = CreateAnimationGroups(m_apSequences[0], pcPath, &m_pAnimationGroups);
    } else {
        ReportWarning("Could not create KeyframeManager Sequence for \"%s\".\r\n", m_pcName);
    }
}
