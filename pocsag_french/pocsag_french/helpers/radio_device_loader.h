#pragma once

#include <lib/subghz/devices/devices.h>

// Radio device loader functions
const SubGhzDevice* radio_device_loader_set(const SubGhzDevice* radio_device, SubGhzRadioDeviceType type);
