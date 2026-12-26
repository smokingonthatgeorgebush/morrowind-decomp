// BountyData: the table of numbers by name behind the player's bounty.
#include <game/player_bounty.h>

static const int ADDED_BEFORE_GROWING = 32;
static const int GROW_BY = 64;

static inline unsigned int HashName(std::string& kName) {
    unsigned int uiHash = 0;
    for (unsigned int i = 0; i < kName.size(); i++) uiHash = (uiHash + kName[i]) << 2;
    return uiHash;
}

BountyData::BountyData(int iDefault, int iCapacity) {
    m_piValues = new int[iCapacity];
    m_pkNames = new std::string[iCapacity];
    m_iCapacity = iCapacity;
    m_iAdded = 0;
    m_iDefault = iDefault;
}

int BountyData::GetValue(std::string& kName) {
    unsigned int uiIndex = HashName(kName) % (unsigned int)m_iCapacity;
    for (int i = 0; i < m_iCapacity; i++) {
        if (m_pkNames[uiIndex] == kName) return m_piValues[uiIndex];
        if (m_pkNames[uiIndex].empty()) return m_iDefault;
        uiIndex = (uiIndex + 1) % (unsigned int)m_iCapacity;
    }
    return m_iDefault;
}

void BountyData::SetValue(std::string& kName, int iValue) {
    unsigned int uiIndex = HashName(kName) % (unsigned int)m_iCapacity;
    for (int i = 0; i < m_iCapacity; i++) {
        if (m_pkNames[uiIndex] == kName) {
            m_piValues[uiIndex] = iValue;
            return;
        }
        if (m_pkNames[uiIndex].empty()) {
            if (++m_iAdded > ADDED_BEFORE_GROWING) {
                Grow();
                m_iAdded = 0;
            }
            m_pkNames[uiIndex] = kName;
            m_piValues[uiIndex] = iValue;
            return;
        }
        uiIndex = (uiIndex + 1) % (unsigned int)m_iCapacity;
    }
}

// Two bugs of the original, kept: the copied names are never stored in
// m_pkNames, which stays too short for the new capacity, and the entries are
// not hashed again for it. With seven names in use the game should not get here.
void BountyData::Grow() {
    int* piValues = new int[m_iCapacity + GROW_BY];
    std::string* pkNames = new std::string[m_iCapacity + GROW_BY];
    for (int i = 0; i < m_iCapacity; i++) {
        piValues[i] = m_piValues[i];
        pkNames[i] = m_pkNames[i];
    }
    delete[] m_piValues;
    m_piValues = piValues;
    m_iCapacity += GROW_BY;
}

BountyData::~BountyData() {   // 0x0055c0e0
    delete[] m_piValues;
    delete[] m_pkNames;
}
