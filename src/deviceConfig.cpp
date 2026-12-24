#include "PicoXAC/deviceConfig.h"

namespace PicoXAC {

void DeviceConfig::setVID(std::uint16_t vid) {
    vid_ = vid;
}

void DeviceConfig::setPID(std::uint16_t pid) {
    pid_ = pid;
}

void DeviceConfig::setLanguage(Language language) {
    language_ = language;
}

void DeviceConfig::setManufacturer(std::string manufacturer) {
    manufacturer_ = manufacturer;
}

void DeviceConfig::setProductName(std::string productName) {
    product_ = productName;
}

void DeviceConfig::setControllerMapping(const ControllerMapping& mapping) {
    controllerMapping_ = mapping;
}

void DeviceConfig::setPort(Port port) {
    port_ = port;
}

std::uint16_t DeviceConfig::getVID() const {
    return vid_;
}

std::uint16_t DeviceConfig::getPID() const {
    return pid_;
}

Language DeviceConfig::getLanguage() const {
    return language_;
}

const std::string& DeviceConfig::getManufacturer() const {
    return manufacturer_;
}

const std::string& DeviceConfig::getProductName() const {
    return product_;
}

const ControllerMapping& DeviceConfig::getControllerMapping() const {
    return controllerMapping_;
}

Port DeviceConfig::getPort() const {
    return port_;
}

} // namespace PicoXAC
