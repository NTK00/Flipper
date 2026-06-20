#include "radio_device_loader.h"

const SubGhzDevice* radio_device_loader_set(const SubGhzDevice* radio_device, SubGhzRadioDeviceType type) {
    UNUSED(radio_device);
    
    // Get the appropriate radio device
    const SubGhzDevice* device = subghz_devices_get_by_type(type);
    
    if(device) {
        // Initialize the device
        subghz_devices_init();
        subghz_devices_reset(device);
        subghz_devices_idle(device);
    }
    
    return device;
}
