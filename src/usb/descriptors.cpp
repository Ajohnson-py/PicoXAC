#include "descriptors.h"
#include "usbDevice.h"

#include "tusb.h"
#include <cstddef>
#include <algorithm>

const tusb_desc_device_t desc_device = {
    .bLength = sizeof(tusb_desc_device_t),
    .bDescriptorType = TUSB_DESC_DEVICE,
    .bcdUSB = 0x0200,
    .bDeviceClass = 0x00,
    .bDeviceSubClass = 0x00,
    .bDeviceProtocol = 0x00,
    .bMaxPacketSize0 = CFG_TUD_ENDPOINT0_SIZE,

    .idVendor = 0x0000,        // Placeholder VID
    .idProduct = 0x0000,        // Placeholder PID
    .bcdDevice = 0x0100,

    .iManufacturer = 0x01,
    .iProduct = 0x02,
    .iSerialNumber = 0x00,

    .bNumConfigurations = 0x01,
};

const std::uint8_t report_descriptor_xac[] = {
    0x05, 0x01,         // Usage Page (Generic Desktop Ctrls)
    0x09, 0x05,         // Usage (Game Pad)
    0xA1, 0x01,         // Collection (Application)

    // Analog sticks
    0x09, 0x30,         //   Usage (X)
    0x09, 0x31,         //   Usage (Y)
    0x09, 0x33,        //   Usage (Ry)
    0x09, 0x34,        //   Usage (Ry)
    0x15, 0x00,        //   Logical Minimum (0)
    0x26, 0xFF, 0x00,  //   Logical Maximum (255)
    0x75, 0x08,        //   Report Size (8)
    0x95, 0x04,        //   Report Count (4)
    0x81, 0x02,        //   Input (Data,Var,Abs,No Wrap,Linear,Preferred State,No Null Position)

    // D-pad
    0x09, 0x39,        //   Usage (Hat switch)
    0x15, 0x00,        //   Logical Minimum (0)
    0x25, 0x07,        //   Logical Maximum (7)
    0x35, 0x00,        //   Physical Minimum (0)
    0x46, 0x3B, 0x01,  //   Physical Maximum (315)
    0x65, 0x14,        //   Unit (System: English Rotation, Length: Centimeter)
    0x75, 0x04,        //   Report Size (4)
    0x95, 0x01,        //   Report Count (1)
    0x81, 0x42,        //   Input (Data,Var,Abs,No Wrap,Linear,Preferred State,Null State)
    0x65, 0x00,        //   Unit (None)
    0x45, 0x00,        //   Physical Maximum (0)
    0x75, 0x04,        //   Report Size (4)
    0x95, 0x01,        //   Report Count (1)
    0x81, 0x01,        //   Input (Const,Array,Abs)

    // Buttons
    0x05, 0x09,        //   Usage Page (Button)
    0x19, 0x01,        //   Usage Minimum (0x01)
    0x29, 0x0C,        //   Usage Maximum (0x0C)
    0x15, 0x00,        //   Logical Minimum (0)
    0x25, 0x01,        //   Logical Maximum (1)
    0x75, 0x01,        //   Report Size (1)
    0x95, 0x0C,        //   Report Count (12)
    0x81, 0x02,        //   Input (Data,Var,Abs)
    0x75, 0x04,        //   Report Size (4)
    0x95, 0x01,        //   Report Count (1)
    0x81, 0x01,        //   Input (Const,Array,Abs)

    0xC0               // End Collection
};

const std::uint8_t config_report_descriptor[] = {
    0x06, 0x00, 0xFF,         // Usage Page (Vendor Defined 0xFF00)
    0x09, 0x22,               // Usage (0x22)
    0xA1, 0x01,               // Collection (Application)
    0x85, REPORT_ID_CONFIG,   //   Report ID (REPORT_ID_CONFIG)
    0x09, 0x22,               //   Usage (0x22)
    0x75, 0x08,               //   Report Size (8)
    0x95, 0x3F,               //   Report Count (63)
    0xB1, 0x02,               //   Feature (Data,Var,Abs,No Wrap,Linear,Preferred State,No Null Position,Non-volatile)
    0x85, REPORT_ID_COMMAND,  //   Report ID (REPORT_ID_COMMAND)
    0x09, 0x22,               //   Usage (0x22)
    0x75, 0x08,               //   Report Size (8)
    0x95, 0x3F,               //   Report Count (63)
    0xB1, 0x02,               //   Feature (Data,Var,Abs,No Wrap,Linear,Preferred State,No Null Position,Non-volatile)
    0xC0,                     // End Collection
};

const std::uint8_t configuration_descriptor[] = {
    TUD_CONFIG_DESCRIPTOR(1, 2, 0, TUD_CONFIG_DESC_LEN + 2 * TUD_HID_DESC_LEN, 0, 100),
    TUD_HID_DESCRIPTOR(0, 0, HID_ITF_PROTOCOL_NONE, sizeof(report_descriptor_xac), 0x81, CFG_TUD_HID_EP_BUFSIZE, 1),
    TUD_HID_DESCRIPTOR(1, 0, HID_ITF_PROTOCOL_NONE, sizeof(config_report_descriptor), 0x83, CFG_TUD_HID_EP_BUFSIZE, 1)
};

extern "C" const std::uint8_t* tud_descriptor_device_cb(void) {
    static tusb_desc_device_t device = desc_device;

    device.idVendor = UsbDevice::getConfig().getVID();
    device.idProduct = UsbDevice::getConfig().getPID();

    return reinterpret_cast<const std::uint8_t*>(&device);
}

extern "C" const std::uint8_t* tud_hid_descriptor_report_cb(std::uint8_t itf) {
    if (itf == 0) {
        return report_descriptor_xac;
    }
    else if (itf == 1) {
        return config_report_descriptor;
    }

    return NULL;
}

extern "C" const std::uint8_t* tud_descriptor_configuration_cb(std::uint8_t index) {
    if (index != 0) {
        return NULL;
    }

    return configuration_descriptor;
}

static std::uint16_t _desc_str[32];

extern "C" const std::uint16_t* tud_descriptor_string_cb(std::uint8_t index, std::uint16_t langid) {
    (void) langid;

    std::uint8_t chr_count = 0;
    const std::string* str = nullptr;

    // Language ID descriptor
    if (index == 0) {
        _desc_str[1] = static_cast<std::uint16_t>(UsbDevice::getConfig().getLanguage());

        chr_count = 1;
    }
    else {
        // Retrieve requested string
        switch (index) {
            case 1:
                str = &UsbDevice::getConfig().getManufacturer();
                break;
            case 2:
                str = &UsbDevice::getConfig().getProductName();
                break;
            default:
                return NULL;
        }

        // Cap string at 31 characters
        chr_count = static_cast<std::uint8_t>(std::min(str->size(), std::size_t{31}));

        // Convert ASCII to UTF-16
        for (std::uint8_t i = 0; i < chr_count; i++) {
            _desc_str[i + 1] = static_cast<std::uint8_t>((*str)[i]);
        }
    }

    // Construct description header
    _desc_str[0] = (TUSB_DESC_STRING << 8) | (2 * chr_count + 2);

    return _desc_str;
}

extern "C" uint16_t tud_hid_get_report_cb(
        uint8_t instance,
        uint8_t report_id,
        hid_report_type_t report_type,
        uint8_t* buffer,
        uint16_t reqlen
) {
    (void) instance;
    (void) report_id;
    (void) report_type;
    (void) buffer;
    (void) reqlen;

    return 0;
}

extern "C" void tud_hid_set_report_cb(
        uint8_t instance,
        uint8_t report_id,
        hid_report_type_t report_type,
        const uint8_t* buffer,
        uint16_t bufsize
) {
    (void) instance;
    (void) report_id;
    (void) report_type;
    (void) buffer;
    (void) bufsize;
}
