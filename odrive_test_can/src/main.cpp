#include "odrive.hpp"
#include "../Components/PUTM_VP_CAN_LIBRARY_RAII/include/can_tx.hpp"
#include <thread>

using namespace std::chrono_literals;

extern PUTM_CAN::CanTx can_tx;

int main() {
    Odrive::Node odrive{};
    odrive.startup_procedure();

    while (1) {
        odrive.set_input_pos(1);
        std::this_thread::sleep_for(1000ms);
        odrive.set_input_pos(-1);
        std::this_thread::sleep_for(1000ms);
    }
    
    return 0;
}