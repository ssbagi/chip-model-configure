#ifndef SUBSYSTEM_CONFIGS_HPP
#define SUBSYSTEM_CONFIGS_HPP

#include <string>

std::string cpuConfiguration(const std::string& chipName);
std::string ddrConfiguration(const std::string& chipName);
std::string cameraConfiguration(const std::string& chipName);
std::string videoConfiguration(const std::string& chipName);
std::string gpuConfiguration(const std::string& chipName);
std::string pcieConfiguration(const std::string& chipName);
std::string nspConfiguration(const std::string& chipName);
std::string audioConfiguration(const std::string& chipName);
std::string dspConfiguration(const std::string& chipName);

#endif
