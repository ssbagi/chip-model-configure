#include <chrono>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

#include "subsystem_configs.hpp"

struct SubsystemConfig {
    std::string name;
    bool enabled;
    std::string mode;
    int loadPercent;
};

void printLine(std::ofstream& log, const std::string& line) {
    std::cout << line << '\n';
    log << line << '\n';
}

void printSubsystemStatus(const SubsystemConfig& config, std::ofstream& log) {
    printLine(log, "\n[" + config.name + "]");

    if (!config.enabled) {
        printLine(log, "Status: disabled");
    } else {
        printLine(log, "Status: enabled");
    }

    if (config.mode == "performance") {
        printLine(log, "Mode: performance");
    } else if (config.mode == "power-saving") {
        printLine(log, "Mode: power-saving");
    } else {
        printLine(log, "Mode: balanced");
    }

    std::ostringstream loadMessage;
    if (config.loadPercent >= 80) {
        loadMessage << "Load: high (" << config.loadPercent << "%)";
    } else if (config.loadPercent >= 50) {
        loadMessage << "Load: medium (" << config.loadPercent << "%)";
    } else {
        loadMessage << "Load: low (" << config.loadPercent << "%)";
    }
    printLine(log, loadMessage.str());

    if (config.enabled && config.loadPercent >= 90) {
        printLine(log, "Warning: subsystem is close to its load limit.");
    } else {
        printLine(log, "No load warning.");
    }
}

void printSubsystemConfiguration(
    const std::string& subsystemName,
    const std::string& configuration,
    std::ofstream& log) {
    printLine(log, "\n--- " + subsystemName + " subsystem configuration ---");
    printLine(log, configuration);
}

void printChipConfiguration(const std::string& chipName, std::ofstream& log) {
    const std::string divider(72, '=');
    printLine(log, "\n" + divider);
    printLine(log, "CHIP CONFIGURATION PROFILE: " + chipName);
    printLine(log, divider);

    printSubsystemConfiguration("CPU", cpuConfiguration(chipName), log);
    printSubsystemConfiguration("DDR", ddrConfiguration(chipName), log);
    printSubsystemConfiguration("Camera", cameraConfiguration(chipName), log);
    printSubsystemConfiguration("Video", videoConfiguration(chipName), log);
    printSubsystemConfiguration("GPU", gpuConfiguration(chipName), log);
    printSubsystemConfiguration("PCIE", pcieConfiguration(chipName), log);
    printSubsystemConfiguration("NSP", nspConfiguration(chipName), log);
    printSubsystemConfiguration("Audio", audioConfiguration(chipName), log);
    printSubsystemConfiguration("DSP", dspConfiguration(chipName), log);
}

std::string chipNameForId(int chipId) {
    std::ostringstream chipName;
    chipName << "CHIP" << chipId;
    return chipName.str();
}

bool isSupportedChip(const std::string& chipName) {
    if (chipName == "CHIP100") {
        return true;
    }

    for (int chipId = 1; chipId <= 12; ++chipId) {
        if (chipName == chipNameForId(chipId)) {
            return true;
        }
    }
    return false;
}

bool createUniqueLogPath(std::string& logPath, std::string& errorMessage) {
    const auto now = std::chrono::system_clock::now();
    const auto epochMilliseconds =
        std::chrono::duration_cast<std::chrono::milliseconds>(
            now.time_since_epoch()).count();
    const std::time_t timestamp = std::chrono::system_clock::to_time_t(now);
    const std::tm* localTimestamp = std::localtime(&timestamp);
    if (localTimestamp == nullptr) {
        errorMessage = "Could not format the current time for the log filename.";
        return false;
    }

    std::ostringstream filenameStem;
    filenameStem << "Log/subsystem_simulation_"
                 << std::put_time(localTimestamp, "%Y%m%d_%H%M%S")
                 << "_" << std::setw(3) << std::setfill('0')
                 << (epochMilliseconds % 1000);

    for (unsigned int suffix = 0;; ++suffix) {
        std::ostringstream candidate;
        candidate << filenameStem.str();
        if (suffix > 0) {
            candidate << "_" << suffix;
        }
        candidate << ".log";
        logPath = candidate.str();

        std::error_code existsError;
        const bool pathExists = std::filesystem::exists(logPath, existsError);
        if (existsError) {
            errorMessage = "Could not check whether " + logPath +
                           " already exists: " + existsError.message();
            return false;
        }
        if (!pathExists) {
            return true;
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc > 2) {
        std::cerr << "Usage: chip_simulator [CHIP1..CHIP12|CHIP100]\n";
        return 1;
    }

    const std::string selectedChip = argc == 2 ? argv[1] : "";
    if (!selectedChip.empty() && !isSupportedChip(selectedChip)) {
        std::cerr << "Unsupported chip profile: " << selectedChip
                  << ". Choose CHIP1 through CHIP12 or CHIP100.\n";
        return 1;
    }

    std::error_code directoryError;
    std::filesystem::create_directories("Log", directoryError);
    if (directoryError) {
        std::cerr << "Could not create Log directory: "
                  << directoryError.message() << '\n';
        return 1;
    }

    std::string logPath;
    std::string logPathError;
    if (!createUniqueLogPath(logPath, logPathError)) {
        std::cerr << logPathError << '\n';
        return 1;
    }

    std::ofstream log(logPath);
    if (!log) {
        std::cerr << "Could not create " << logPath << ".\n";
        return 1;
    }

    const SubsystemConfig subsystems[] = {
        {"CPU", true, "performance", 72},
        {"DDR", true, "balanced", 68},
        {"Camera", true, "balanced", 38},
        {"Video", true, "performance", 84},
        {"GPU", true, "performance", 91},
        {"PCIE", true, "balanced", 42},
        {"NSP", false, "power-saving", 0},
        {"Audio", true, "power-saving", 24},
        {"DSP", true, "balanced", 56},
    };

    printLine(log, "DETAILED CHIP CONFIGURATION AND SIMULATION REPORT");
    printLine(log, "\nRuntime subsystem status snapshot");
    for (const SubsystemConfig& config : subsystems) {
        printSubsystemStatus(config, log);
    }

    printLine(log, "\nChip profiles (hardware configuration and dependencies)");
    printLine(log, "The runtime status snapshot above is separate from each "
                   "chip's hardware capability profile.");
    if (selectedChip.empty()) {
        for (int chipId = 1; chipId <= 12; ++chipId) {
            printChipConfiguration(chipNameForId(chipId), log);
        }
        printChipConfiguration("CHIP100", log);
    } else {
        printLine(log, "Selected profile: " + selectedChip);
        printChipConfiguration(selectedChip, log);
    }

    printLine(log, "\nSimulation trace");
    for (int cycle = 1; cycle <= 3; ++cycle) {
        std::ostringstream cycleMessage;
        cycleMessage << "\n--- Simulation cycle " << cycle << " ---";
        printLine(log, cycleMessage.str());

        for (const SubsystemConfig& config : subsystems) {
            if (!config.enabled) {
                printLine(log, config.name + ": skipped (subsystem disabled)");
            } else if (config.loadPercent >= 90) {
                printLine(log, config.name + ": running with load protection");
            } else if (config.loadPercent >= 75) {
                printLine(log, config.name + ": processing at high load");
            } else {
                printLine(log, config.name + ": operating normally");
            }
        }
    }

    printLine(log, "\nSimulation complete. Full output saved to " + logPath);
    log.flush();
    if (!log) {
        std::cerr << "Failed while writing " << logPath << ".\n";
        return 1;
    }

    return 0;
}
