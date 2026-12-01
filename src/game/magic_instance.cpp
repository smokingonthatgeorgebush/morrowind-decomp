// TES3::MagicInstanceController: finding a cast by its serial number.
#include <game/magic_instance.h>

MagicSourceInstance* MagicInstanceController::GetInstanceFromSerial(unsigned int uiSerial) {
    if (uiSerial) {
        std::map<unsigned int, MagicSourceInstance*>::iterator it = m_mapSerialToInstance.find(uiSerial);
        if (it != m_mapSerialToInstance.end()) return it->second;
    }
    return 0;
}
