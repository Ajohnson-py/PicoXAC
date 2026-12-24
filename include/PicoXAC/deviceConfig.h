#pragma once

#include <cstdint>
#include <string>

#include "languages.h"
#include "controllerMapping.h"
#include "port.h"

namespace PicoXAC {

class DeviceConfig {
public:
    void setVID(uint16_t vid);
    void setPID(uint16_t pid);

    void setLanguage(Language language);
    void setManufacturer(std::string manufacturer);
    void setProductName(std::string productName);

    void setControllerMapping(const ControllerMapping& mapping);
    void setPort(Port port);

    [[nodiscard]] uint16_t getVID() const;
    [[nodiscard]] uint16_t getPID() const;

    [[nodiscard]] Language getLanguage() const;
    [[nodiscard]] const std::string& getManufacturer() const;
    [[nodiscard]] const std::string& getProductName() const;

    [[nodiscard]] const ControllerMapping& getControllerMapping() const;
    [[nodiscard]] Port getPort() const;

private:
    uint16_t vid_ = 0x0000;
    uint16_t pid_ = 0x0000;

    Language language_ = Language::ENGLISH_US;
    std::string manufacturer_;
    std::string product_;

    ControllerMapping controllerMapping_{};
    Port port_ = Port::LEFT;
};

} // namespace PicoXAC
