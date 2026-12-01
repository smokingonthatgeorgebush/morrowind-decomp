// TES3::InputController: reading buffered keyboard input.
#include <game/input_controller.h>

// NOT MATCHING YET (0x00406950): the original loads the button state before
// storing the button number.
int InputController::ReadButtonPressed(DWORD* pdwButton) {
    DWORD dwItems;
    DirectInputObjectData8 kData;
    if (m_pKeyboard) {
        dwItems = 1;
        if (!m_pKeyboard->GetDeviceData(sizeof(kData), &kData, &dwItems, 0) && dwItems) {
            *pdwButton = kData.dwOfs;
            return (kData.dwData & 0x80) ? 1 : 2;
        }
    }
    return 0;
}
