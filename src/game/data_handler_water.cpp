// DataHandler: letting go of the water.
#include <game/data_handler.h>
#include <game/water_controller.h>

void DataHandler::DeleteWaterController() {   // 0x00484740
    delete m_pWaterController;
}
