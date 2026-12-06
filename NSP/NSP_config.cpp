#include "../subsystem_configs.hpp"

std::string nspConfiguration(const std::string& chipName) {
    std::string inferenceOptions;
    if (chipName == "CHIP3" || chipName == "CHIP6" || chipName == "CHIP10") {
        inferenceOptions = "  Sparsity acceleration: enabled\n"
                           "  Concurrent inference queues: 4\n"
                           "  Model signature check: enabled\n";
    } else if (chipName == "CHIP2" || chipName == "CHIP5" || chipName == "CHIP9") {
        inferenceOptions = "  Sparsity acceleration: enabled\n"
                           "  Concurrent inference queues: 2\n"
                           "  Model signature check: enabled\n";
    } else if (chipName == "CHIP7" || chipName == "CHIP11" || chipName == "CHIP12") {
        inferenceOptions = "  Sparsity acceleration: disabled\n"
                           "  Concurrent inference queues: 1\n"
                           "  Model signature check: enabled\n";
    } else if (chipName == "CHIP1" || chipName == "CHIP100" || chipName == "CHIP4" || chipName == "CHIP8") {
        inferenceOptions = "  Sparsity acceleration: disabled\n"
                           "  Concurrent inference queues: 1\n"
                           "  Model signature check: enabled\n";
    }

    if (chipName == "CHIP1" || chipName == "CHIP100" || chipName == "CHIP4" || chipName == "CHIP8") {
        return "NSP:\n"
               "  Compute: 4 TOPS\n"
               "  Data width: INT8\n"
               "  MAC units: 256\n"
               "  Local SRAM: 2 MB\n"
               "  Supported models: quantized neural networks\n"
               "  Power profile: low-power\n"
               "  Dependencies: CPU, DSP, system memory\n" +
               inferenceOptions;
    } else if (chipName == "CHIP2" || chipName == "CHIP5" || chipName == "CHIP9") {
        return "NSP:\n"
               "  Compute: 12 TOPS\n"
               "  Data width: INT8 / FP16\n"
               "  MAC units: 768\n"
               "  Local SRAM: 8 MB\n"
               "  Supported models: quantized and mixed-precision networks\n"
               "  Power profile: performance\n"
               "  Dependencies: CPU, DSP, system memory\n" +
               inferenceOptions;
    } else if (chipName == "CHIP3" || chipName == "CHIP6" || chipName == "CHIP10") {
        return "NSP:\n"
               "  Compute: 24 TOPS\n"
               "  Data width: INT8 / FP16 / BF16\n"
               "  MAC units: 1536\n"
               "  Local SRAM: 16 MB\n"
               "  Supported models: quantized and mixed-precision networks\n"
               "  Power profile: high-performance\n"
               "  Dependencies: CPU, DSP, system memory\n" +
               inferenceOptions;
    } else if (chipName == "CHIP7" || chipName == "CHIP11" || chipName == "CHIP12") {
        return "NSP:\n"
               "  Compute: 8 TOPS\n"
               "  Data width: INT8\n"
               "  MAC units: 512\n"
               "  Local SRAM: 4 MB\n"
               "  Supported models: quantized neural networks\n"
               "  Power profile: low-power\n"
               "  Dependencies: CPU, DSP, system memory\n" +
               inferenceOptions;
    } else {
        return "NSP: no configuration found for " + chipName;
    }
}
