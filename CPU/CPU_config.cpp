#include "../subsystem_configs.hpp"

std::string cpuConfiguration(const std::string& chipName) {
    std::string tuningOptions;
    if (chipName == "CHIP3" || chipName == "CHIP6" || chipName == "CHIP10") {
        tuningOptions = "  Turbo boost: enabled\n"
                        "  Virtualization: enabled\n"
                        "  Thermal policy: performance-first\n";
    } else if (chipName == "CHIP2" || chipName == "CHIP5" || chipName == "CHIP9") {
        tuningOptions = "  Turbo boost: adaptive\n"
                        "  Virtualization: enabled\n"
                        "  Thermal policy: balanced\n";
    } else if (chipName == "CHIP7" || chipName == "CHIP11" || chipName == "CHIP12") {
        tuningOptions = "  Turbo boost: disabled\n"
                        "  Virtualization: enabled\n"
                        "  Thermal policy: quiet\n";
    } else if (chipName == "CHIP1" || chipName == "CHIP100" || chipName == "CHIP4" || chipName == "CHIP8") {
        tuningOptions = "  Turbo boost: adaptive\n"
                        "  Virtualization: disabled\n"
                        "  Thermal policy: balanced\n";
    }

    if (chipName == "CHIP1" || chipName == "CHIP100" || chipName == "CHIP4" || chipName == "CHIP8") {
        return "CPU:\n"
               "  Architecture: ARMv8-A\n"
               "  Data width: 64-bit\n"
               "  Cores: 4 (2 performance + 2 efficiency)\n"
               "  Maximum frequency: 2.4 GHz\n"
               "  Cache (L1/L2/L3): 512 KB / 2 MB / 8 MB\n"
               "  Memory: LPDDR4X, 3200 MT/s\n"
               "  Power profile: performance\n"
               "  Dependencies: platform clock, power, and memory services\n" +
               tuningOptions;
    } else if (chipName == "CHIP2" || chipName == "CHIP5" || chipName == "CHIP9") {
        return "CPU:\n"
               "  Architecture: ARMv9-A\n"
               "  Data width: 64-bit\n"
               "  Cores: 8 (4 performance + 4 efficiency)\n"
               "  Maximum frequency: 2.8 GHz\n"
               "  Cache (L1/L2/L3): 1 MB / 4 MB / 16 MB\n"
               "  Memory: LPDDR5, 5500 MT/s\n"
               "  Power profile: balanced\n"
               "  Dependencies: platform clock, power, and memory services\n" +
               tuningOptions;
    } else if (chipName == "CHIP3" || chipName == "CHIP6" || chipName == "CHIP10") {
        return "CPU:\n"
               "  Architecture: ARMv9-A\n"
               "  Data width: 64-bit\n"
               "  Cores: 12 (8 performance + 4 efficiency)\n"
               "  Maximum frequency: 3.2 GHz\n"
               "  Cache (L1/L2/L3): 1.5 MB / 6 MB / 24 MB\n"
               "  Memory: LPDDR5X, 7500 MT/s\n"
               "  Power profile: high-performance\n"
               "  Dependencies: platform clock, power, and memory services\n" +
               tuningOptions;
    } else if (chipName == "CHIP7" || chipName == "CHIP11" || chipName == "CHIP12") {
        return "CPU:\n"
               "  Architecture: ARMv8-A\n"
               "  Data width: 64-bit\n"
               "  Cores: 6 (2 performance + 4 efficiency)\n"
               "  Maximum frequency: 2.0 GHz\n"
               "  Cache (L1/L2/L3): 768 KB / 3 MB / 12 MB\n"
               "  Memory: LPDDR4X, 4266 MT/s\n"
               "  Power profile: low-power\n"
               "  Dependencies: platform clock, power, and memory services\n" +
               tuningOptions;
    } else {
        return "CPU: no configuration found for " + chipName;
    }
}
