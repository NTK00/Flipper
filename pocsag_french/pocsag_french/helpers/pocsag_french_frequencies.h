#pragma once

#include "pocsag_french_types.h"

// Function to get frequency by index
const POCSAGFrenchFrequency* pocsag_french_get_frequency(uint8_t index);

// Function to get frequency index by frequency value
uint8_t pocsag_french_get_frequency_index(uint32_t frequency);
