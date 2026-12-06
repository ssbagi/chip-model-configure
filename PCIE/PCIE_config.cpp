#include "../subsystem_configs.hpp"

std::string pcieConfiguration(const std::string& chipName) {
    if (chipName == "CHIP1" || chipName == "CHIP100" || chipName == "CHIP4" || chipName == "CHIP8") {
        return "PCIE:\n"
               "  Link generation: PCIe 3.0\n"
               "  Link width: x4\n"
               "  Approximate one-way bandwidth: 4 GB/s\n"
               "  Root ports: 1\n"
               "  Maximum payload: 128 bytes\n"
               "  ASPM: L1 supported\n"
               "  AER: enabled; SR-IOV: disabled\n"
               "  Dependencies: CPU, DDR";
    } else if (chipName == "CHIP2" || chipName == "CHIP5" || chipName == "CHIP9") {
        return "PCIE:\n"
               "  Link generation: PCIe 4.0\n"
               "  Link width: x8\n"
               "  Approximate one-way bandwidth: 16 GB/s\n"
               "  Root ports: 1\n"
               "  Maximum payload: 256 bytes\n"
               "  ASPM: L1 supported\n"
               "  AER: enabled; SR-IOV: supported\n"
               "  Hot-plug: enabled\n"
               "  Dependencies: CPU, DDR";
    } else if (chipName == "CHIP3" || chipName == "CHIP6" || chipName == "CHIP10") {
        return "PCIE:\n"
               "  Link generation: PCIe 5.0\n"
               "  Link width: x16\n"
               "  Approximate one-way bandwidth: 64 GB/s\n"
               "  Root ports: 2\n"
               "  Maximum payload: 512 bytes\n"
               "  ASPM: configurable per link\n"
               "  AER: enabled; SR-IOV: supported\n"
               "  Hot-plug: enabled\n"
               "  Dependencies: CPU, DDR";
    } else if (chipName == "CHIP7" || chipName == "CHIP11" || chipName == "CHIP12") {
        return "PCIE:\n"
               "  Link generation: PCIe 3.0\n"
               "  Link width: x2\n"
               "  Approximate one-way bandwidth: 2 GB/s\n"
               "  Root ports: 1\n"
               "  Maximum payload: 128 bytes\n"
               "  ASPM: L1.2 low-power state\n"
               "  AER: enabled; SR-IOV: disabled\n"
               "  Dependencies: CPU, DDR";
    } else {
        return "PCIE: no configuration found for " + chipName;
    }
}
