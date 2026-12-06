#include "../subsystem_configs.hpp"

std::string videoConfiguration(const std::string& chipName) {
    std::string pipelineOptions;
    if (chipName == "CHIP3" || chipName == "CHIP6" || chipName == "CHIP10") {
        pipelineOptions = "  HDR processing: enabled\n"
                          "  Parallel streams: 4\n"
                          "  Protected playback: enabled\n";
    } else if (chipName == "CHIP2" || chipName == "CHIP5" || chipName == "CHIP9") {
        pipelineOptions = "  HDR processing: enabled\n"
                          "  Parallel streams: 2\n"
                          "  Protected playback: enabled\n";
    } else if (chipName == "CHIP7" || chipName == "CHIP11" || chipName == "CHIP12") {
        pipelineOptions = "  HDR processing: disabled\n"
                          "  Parallel streams: 1\n"
                          "  Protected playback: enabled\n";
    } else if (chipName == "CHIP1" || chipName == "CHIP100" || chipName == "CHIP4" || chipName == "CHIP8") {
        pipelineOptions = "  HDR processing: disabled\n"
                          "  Parallel streams: 1\n"
                          "  Protected playback: disabled\n";
    }

    if (chipName == "CHIP1" || chipName == "CHIP100" || chipName == "CHIP4" || chipName == "CHIP8") {
        return "Video:\n"
               "  Data path width: 64-bit\n"
               "  Codecs: H.264 encode/decode\n"
               "  Maximum resolution: 1920x1080 at 30 FPS\n"
               "  Encoder instances: 1\n"
               "  Memory bandwidth: 8 GB/s\n"
               "  Secure decode: disabled\n"
               "  Dependencies: CPU, GPU, Camera\n" +
               pipelineOptions;
    } else if (chipName == "CHIP2" || chipName == "CHIP5" || chipName == "CHIP9") {
        return "Video:\n"
               "  Data path width: 128-bit\n"
               "  Codecs: H.264 and HEVC encode/decode\n"
               "  Maximum resolution: 3840x2160 at 60 FPS\n"
               "  Encoder instances: 2\n"
               "  Memory bandwidth: 20 GB/s\n"
               "  Secure decode: enabled\n"
               "  Dependencies: CPU, GPU, Camera\n" +
               pipelineOptions;
    } else if (chipName == "CHIP3" || chipName == "CHIP6" || chipName == "CHIP10") {
        return "Video:\n"
               "  Data path width: 256-bit\n"
               "  Codecs: H.264, HEVC, and AV1 encode/decode\n"
               "  Maximum resolution: 7680x4320 at 30 FPS\n"
               "  Encoder instances: 4\n"
               "  Memory bandwidth: 32 GB/s\n"
               "  Secure decode: enabled\n"
               "  Dependencies: CPU, GPU, Camera\n" +
               pipelineOptions;
    } else if (chipName == "CHIP7" || chipName == "CHIP11" || chipName == "CHIP12") {
        return "Video:\n"
               "  Data path width: 64-bit\n"
               "  Codecs: H.264 encode/decode\n"
               "  Maximum resolution: 1920x1080 at 60 FPS\n"
               "  Encoder instances: 1\n"
               "  Memory bandwidth: 10 GB/s\n"
               "  Secure decode: enabled\n"
               "  Dependencies: CPU, GPU, Camera\n" +
               pipelineOptions;
    } else {
        return "Video: no configuration found for " + chipName;
    }
}
