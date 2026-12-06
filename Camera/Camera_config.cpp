#include "../subsystem_configs.hpp"

std::string cameraConfiguration(const std::string& chipName) {
    std::string captureOptions;
    if (chipName == "CHIP3" || chipName == "CHIP6" || chipName == "CHIP10") {
        captureOptions = "  HDR capture: multi-frame\n"
                         "  Autofocus: phase-detection\n"
                         "  Privacy indicator: enabled\n";
    } else if (chipName == "CHIP2" || chipName == "CHIP5" || chipName == "CHIP9") {
        captureOptions = "  HDR capture: enabled\n"
                         "  Autofocus: hybrid\n"
                         "  Privacy indicator: enabled\n";
    } else if (chipName == "CHIP7" || chipName == "CHIP11" || chipName == "CHIP12") {
        captureOptions = "  HDR capture: power-saving\n"
                         "  Autofocus: contrast-detection\n"
                         "  Privacy indicator: enabled\n";
    } else if (chipName == "CHIP1" || chipName == "CHIP100" || chipName == "CHIP4" || chipName == "CHIP8") {
        captureOptions = "  HDR capture: enabled\n"
                         "  Autofocus: contrast-detection\n"
                         "  Privacy indicator: enabled\n";
    }

    if (chipName == "CHIP1" || chipName == "CHIP100" || chipName == "CHIP4" || chipName == "CHIP8") {
        return "Camera:\n"
               "  Sensor: 12 MP\n"
               "  Maximum frame rate: 30 FPS\n"
               "  Pixel data width: 10-bit\n"
               "  Sensor interface: 2-lane MIPI CSI-2\n"
               "  Image buffer: 64 MB\n"
               "  Stabilization: electronic\n"
               "  Dependencies: CPU, GPU\n" +
               captureOptions;
    } else if (chipName == "CHIP2" || chipName == "CHIP5" || chipName == "CHIP9") {
        return "Camera:\n"
               "  Sensor: 48 MP\n"
               "  Maximum frame rate: 60 FPS\n"
               "  Pixel data width: 12-bit\n"
               "  Sensor interface: 4-lane MIPI CSI-2\n"
               "  Image buffer: 128 MB\n"
               "  Stabilization: optical and electronic\n"
               "  Dependencies: CPU, GPU\n" +
               captureOptions;
    } else if (chipName == "CHIP3" || chipName == "CHIP6" || chipName == "CHIP10") {
        return "Camera:\n"
               "  Sensor: 108 MP\n"
               "  Maximum frame rate: 120 FPS\n"
               "  Pixel data width: 14-bit\n"
               "  Sensor interface: 4-lane MIPI CSI-2\n"
               "  Image buffer: 256 MB\n"
               "  Stabilization: optical and electronic\n"
               "  Dependencies: CPU, GPU\n" +
               captureOptions;
    } else if (chipName == "CHIP7" || chipName == "CHIP11" || chipName == "CHIP12") {
        return "Camera:\n"
               "  Sensor: 16 MP\n"
               "  Maximum frame rate: 30 FPS\n"
               "  Pixel data width: 10-bit\n"
               "  Sensor interface: 2-lane MIPI CSI-2\n"
               "  Image buffer: 32 MB\n"
               "  Stabilization: electronic\n"
               "  Dependencies: CPU, GPU\n" +
               captureOptions;
    } else {
        return "Camera: no configuration found for " + chipName;
    }
}
