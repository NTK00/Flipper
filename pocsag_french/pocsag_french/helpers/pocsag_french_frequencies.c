#include "pocsag_french_frequencies.h"
#include "pocsag_french_types.h"

// French POCSAG frequencies list
const POCSAGFrenchFrequency pocsag_french_frequencies[PCSG_FR_FREQUENCIES_COUNT] = {
    {PCSG_FR_FREQ_466_025, "466.025 MHz"},
    {PCSG_FR_FREQ_466_050, "466.050 MHz"},
    {PCSG_FR_FREQ_466_075, "466.075 MHz"},
    {PCSG_FR_FREQ_466_175, "466.175 MHz"},
    {PCSG_FR_FREQ_466_20625, "466.20625 MHz"},
    {PCSG_FR_FREQ_466_23125, "466.23125 MHz"},
};

const POCSAGFrenchFrequency* pocsag_french_get_frequency(uint8_t index) {
    if(index < PCSG_FR_FREQUENCIES_COUNT) {
        return &pocsag_french_frequencies[index];
    }
    return NULL;
}

uint8_t pocsag_french_get_frequency_index(uint32_t frequency) {
    for(uint8_t i = 0; i < PCSG_FR_FREQUENCIES_COUNT; i++) {
        if(pocsag_french_frequencies[i].frequency == frequency) {
            return i;
        }
    }
    return 0; // Default to first frequency
}
