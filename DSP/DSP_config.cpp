#include "../subsystem_configs.hpp"

std::string dspConfiguration(const std::string& chipName) {
    std::string processingOptions;
    if (chipName == "CHIP3" || chipName == "CHIP6" || chipName == "CHIP10") {
        processingOptions = "  Instruction extensions: vector, complex math\n"
                            "  DMA channels: 8\n"
                            "  Real-time priority: high\n";
    } else if (chipName == "CHIP2" || chipName == "CHIP5" || chipName == "CHIP9") {
        processingOptions = "  Instruction extensions: vector, saturating math\n"
                            "  DMA channels: 4\n"
                            "  Real-time priority: normal\n";
    } else if (chipName == "CHIP7" || chipName == "CHIP11" || chipName == "CHIP12") {
        processingOptions = "  Instruction extensions: saturating math\n"
                            "  DMA channels: 2\n"
                            "  Real-time priority: power-saving\n";
    } else if (chipName == "CHIP1" || chipName == "CHIP100" || chipName == "CHIP4" || chipName == "CHIP8") {
        processingOptions = "  Instruction extensions: vector\n"
                            "  DMA channels: 2\n"
                            "  Real-time priority: normal\n";
    }

    if (chipName == "CHIP1" || chipName == "CHIP100" || chipName == "CHIP4" || chipName == "CHIP8") {
        return "DSP:\n"
               "  Data width: 32-bit fixed-point / 32-bit floating-point\n"
               "  Maximum frequency: 600 MHz\n"
               "  Vector lanes: 4\n"
               "  Local memory: 512 KB\n"
               "  Firmware profile: standard\n"
               "  Power profile: balanced\n"
               "  Dependencies: CPU, system memory\n" +
               processingOptions;
    } else if (chipName == "CHIP2" || chipName == "CHIP5" || chipName == "CHIP9") {
        return "DSP:\n"
               "  Data width: 64-bit fixed-point / 32-bit floating-point\n"
               "  Maximum frequency: 900 MHz\n"
               "  Vector lanes: 8\n"
               "  Local memory: 2 MB\n"
               "  Firmware profile: optimized\n"
               "  Power profile: performance\n"
               "  Dependencies: CPU, system memory\n" +
               processingOptions;
    } else if (chipName == "CHIP3" || chipName == "CHIP6" || chipName == "CHIP10") {
        return "DSP:\n"
               "  Data width: 64-bit fixed-point / 64-bit floating-point\n"
               "  Maximum frequency: 1200 MHz\n"
               "  Vector lanes: 16\n"
               "  Local memory: 4 MB\n"
               "  Firmware profile: high-throughput\n"
               "  Power profile: high-performance\n"
               "  Dependencies: CPU, system memory\n" +
               processingOptions;
    } else if (chipName == "CHIP7" || chipName == "CHIP11" || chipName == "CHIP12") {
        return "DSP:\n"
               "  Data width: 32-bit fixed-point / 32-bit floating-point\n"
               "  Maximum frequency: 700 MHz\n"
               "  Vector lanes: 4\n"
               "  Local memory: 1 MB\n"
               "  Firmware profile: low-latency\n"
               "  Power profile: low-power\n"
               "  Dependencies: CPU, system memory\n" +
               processingOptions;
    } else {
        return "DSP: no configuration found for " + chipName;
    }
}
