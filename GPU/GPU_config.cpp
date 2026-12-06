#include "../subsystem_configs.hpp"

std::string gpuConfiguration(const std::string& chipName) {
    std::string renderingOptions;
    if (chipName == "CHIP3" || chipName == "CHIP6" || chipName == "CHIP10") {
        renderingOptions = "  Async compute queues: 4\n"
                           "  Preemption: fine-grained\n"
                           "  Thermal throttling: adaptive\n";
    } else if (chipName == "CHIP2" || chipName == "CHIP5" || chipName == "CHIP9") {
        renderingOptions = "  Async compute queues: 2\n"
                           "  Preemption: fine-grained\n"
                           "  Thermal throttling: standard\n";
    } else if (chipName == "CHIP7" || chipName == "CHIP11" || chipName == "CHIP12") {
        renderingOptions = "  Async compute queues: 1\n"
                           "  Preemption: coarse-grained\n"
                           "  Thermal throttling: power-saving\n";
    } else if (chipName == "CHIP1" || chipName == "CHIP100" || chipName == "CHIP4" || chipName == "CHIP8") {
        renderingOptions = "  Async compute queues: 1\n"
                           "  Preemption: coarse-grained\n"
                           "  Thermal throttling: standard\n";
    }

    if (chipName == "CHIP1" || chipName == "CHIP100" || chipName == "CHIP4" || chipName == "CHIP8") {
        return "GPU:\n"
               "  Shader cores: 256\n"
               "  Arithmetic width: 32-bit FP / 16-bit FP\n"
               "  Maximum frequency: 700 MHz\n"
               "  Shared memory budget: 4 GB\n"
               "  Graphics API: Vulkan 1.1\n"
               "  Power profile: balanced\n"
               "  Dependencies: CPU, system memory\n" +
               renderingOptions;
    } else if (chipName == "CHIP2" || chipName == "CHIP5" || chipName == "CHIP9") {
        return "GPU:\n"
               "  Shader cores: 512\n"
               "  Arithmetic width: 32-bit FP / 16-bit FP\n"
               "  Maximum frequency: 950 MHz\n"
               "  Shared memory budget: 8 GB\n"
               "  Graphics API: Vulkan 1.3\n"
               "  Ray tracing: supported\n"
               "  Power profile: performance\n"
               "  Dependencies: CPU, system memory\n" +
               renderingOptions;
    } else if (chipName == "CHIP3" || chipName == "CHIP6" || chipName == "CHIP10") {
        return "GPU:\n"
               "  Shader cores: 1024\n"
               "  Arithmetic width: 32-bit FP / 16-bit FP / 8-bit integer\n"
               "  Maximum frequency: 1100 MHz\n"
               "  Shared memory budget: 16 GB\n"
               "  Graphics API: Vulkan 1.3\n"
               "  Ray tracing: supported\n"
               "  Power profile: high-performance\n"
               "  Dependencies: CPU, system memory\n" +
               renderingOptions;
    } else if (chipName == "CHIP7" || chipName == "CHIP11" || chipName == "CHIP12") {
        return "GPU:\n"
               "  Shader cores: 384\n"
               "  Arithmetic width: 32-bit FP / 16-bit FP\n"
               "  Maximum frequency: 650 MHz\n"
               "  Shared memory budget: 6 GB\n"
               "  Graphics API: Vulkan 1.2\n"
               "  Power profile: low-power\n"
               "  Dependencies: CPU, system memory\n" +
               renderingOptions;
    } else {
        return "GPU: no configuration found for " + chipName;
    }
}
