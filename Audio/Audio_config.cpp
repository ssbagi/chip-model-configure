#include "../subsystem_configs.hpp"

std::string audioConfiguration(const std::string& chipName) {
    std::string audioOptions;
    if (chipName == "CHIP3" || chipName == "CHIP6" || chipName == "CHIP10") {
        audioOptions = "  Echo cancellation: enabled\n"
                       "  Beamforming: multi-microphone\n"
                       "  Audio routing: spatial output\n";
    } else if (chipName == "CHIP2" || chipName == "CHIP5" || chipName == "CHIP9") {
        audioOptions = "  Echo cancellation: enabled\n"
                       "  Beamforming: supported\n"
                       "  Audio routing: spatial output\n";
    } else if (chipName == "CHIP7" || chipName == "CHIP11" || chipName == "CHIP12") {
        audioOptions = "  Echo cancellation: enabled\n"
                       "  Beamforming: disabled\n"
                       "  Audio routing: low-power stereo\n";
    } else if (chipName == "CHIP1" || chipName == "CHIP100" || chipName == "CHIP4" || chipName == "CHIP8") {
        audioOptions = "  Echo cancellation: enabled\n"
                       "  Beamforming: disabled\n"
                       "  Audio routing: standard stereo\n";
    }

    if (chipName == "CHIP1" || chipName == "CHIP100" || chipName == "CHIP4" || chipName == "CHIP8") {
        return "Audio:\n"
               "  Channels: 2 input / 2 output\n"
               "  Sample format: 24-bit PCM\n"
               "  Sample rate: 48 kHz\n"
               "  Audio interfaces: I2S, PDM\n"
               "  Noise reduction: enabled\n"
               "  Low-power wake word: enabled\n"
               "  Dependencies: CPU, DSP\n" +
               audioOptions;
    } else if (chipName == "CHIP2" || chipName == "CHIP5" || chipName == "CHIP9") {
        return "Audio:\n"
               "  Channels: 8 input / 8 output\n"
               "  Sample format: 32-bit PCM\n"
               "  Sample rate: 96 kHz\n"
               "  Audio interfaces: I2S, PDM, TDM\n"
               "  Noise reduction: multi-microphone\n"
               "  Spatial audio: enabled\n"
               "  Dependencies: CPU, DSP\n" +
               audioOptions;
    } else if (chipName == "CHIP3" || chipName == "CHIP6" || chipName == "CHIP10") {
        return "Audio:\n"
               "  Channels: 16 input / 16 output\n"
               "  Sample format: 32-bit PCM\n"
               "  Sample rate: 192 kHz\n"
               "  Audio interfaces: I2S, PDM, TDM\n"
               "  Noise reduction: multi-microphone\n"
               "  Spatial audio: enabled\n"
               "  Dependencies: CPU, DSP\n" +
               audioOptions;
    } else if (chipName == "CHIP7" || chipName == "CHIP11" || chipName == "CHIP12") {
        return "Audio:\n"
               "  Channels: 4 input / 4 output\n"
               "  Sample format: 24-bit PCM\n"
               "  Sample rate: 48 kHz\n"
               "  Audio interfaces: I2S, PDM\n"
               "  Noise reduction: enabled\n"
               "  Low-power wake word: enabled\n"
               "  Dependencies: CPU, DSP\n" +
               audioOptions;
    } else {
        return "Audio: no configuration found for " + chipName;
    }
}
