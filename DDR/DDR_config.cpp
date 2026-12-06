#include "../subsystem_configs.hpp"

std::string ddrConfiguration(const std::string& chipName) {
    if (chipName == "CHIP1" || chipName == "CHIP100" || chipName == "CHIP4" || chipName == "CHIP8") {
        return "DDR:\n"
               "  Memory type: LPDDR4X\n"
               "  Data bus width: 64-bit (4 x 16-bit channels)\n"
               "  Data rate: 3200 MT/s\n"
               "  Maximum capacity: 4 GB\n"
               "  Peak bandwidth: 25.6 GB/s\n"
               "  ECC: disabled\n"
               "  Memory training: boot-time\n"
               "  Power policy: balanced\n"
               "  Dependencies: CPU, system memory fabric";
    } else if (chipName == "CHIP2" || chipName == "CHIP5" || chipName == "CHIP9") {
        return "DDR:\n"
               "  Memory type: LPDDR5\n"
               "  Data bus width: 128-bit (8 x 16-bit channels)\n"
               "  Data rate: 5500 MT/s\n"
               "  Maximum capacity: 16 GB\n"
               "  Peak bandwidth: 88 GB/s\n"
               "  ECC: inline error checking enabled\n"
               "  Memory training: boot-time with stored calibration\n"
               "  Power policy: balanced with self-refresh\n"
               "  Dependencies: CPU, system memory fabric";
    } else if (chipName == "CHIP3" || chipName == "CHIP6" || chipName == "CHIP10") {
        return "DDR:\n"
               "  Memory type: LPDDR5X\n"
               "  Data bus width: 128-bit (8 x 16-bit channels)\n"
               "  Data rate: 7500 MT/s\n"
               "  Maximum capacity: 32 GB\n"
               "  Peak bandwidth: 120 GB/s\n"
               "  ECC: inline error correction enabled\n"
               "  Memory training: boot-time and resume recalibration\n"
               "  Power policy: performance with adaptive self-refresh\n"
               "  Dependencies: CPU, system memory fabric";
    } else if (chipName == "CHIP7" || chipName == "CHIP11" || chipName == "CHIP12") {
        return "DDR:\n"
               "  Memory type: LPDDR4X\n"
               "  Data bus width: 64-bit (4 x 16-bit channels)\n"
               "  Data rate: 4266 MT/s\n"
               "  Maximum capacity: 8 GB\n"
               "  Peak bandwidth: 34.1 GB/s\n"
               "  ECC: disabled\n"
               "  Memory training: boot-time\n"
               "  Power policy: low-power with deep self-refresh\n"
               "  Dependencies: CPU, system memory fabric";
    } else {
        return "DDR: no configuration found for " + chipName;
    }
}
