#include "pocsag_french_app_i.h"
#include <lib/flipper_format/flipper_format.h>

void pcsg_preset_init(
    void* context,
    const char* preset_name,
    uint32_t frequency,
    uint8_t* preset_data,
    size_t preset_data_size) {
    furi_assert(context);
    POCSAGFrenchApp* app = context;
    
    // Set preset name
    furi_string_set(app->txrx->preset->name, preset_name);
    
    // Set frequency
    app->txrx->preset->frequency = frequency;
    app->txrx->preset->data = preset_data;
    app->txrx->preset->data_size = preset_data_size;
    
    // If no preset data, use default FM preset
    if(!preset_data) {
        static uint8_t default_preset_data[] = {
            0x02, 0x0D, 0x0B, 0x06, 0x08, 0x32, 0x07, 0x04, 
            0x14, 0x00, 0x13, 0x02, 0x12, 0x04, 0x11, 0x83, 
            0x10, 0x67, 0x15, 0x24, 0x18, 0x18, 0x19, 0x16, 
            0x1D, 0x91, 0x1C, 0x00, 0x1B, 0x07, 0x20, 0xFB, 
            0x22, 0x10, 0x21, 0x56, 0x00, 0x00, 0xC0, 0x00, 
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
        };
        app->txrx->preset->data = default_preset_data;
        app->txrx->preset->data_size = sizeof(default_preset_data);
    }
}

void pcsg_get_frequency_modulation(
    POCSAGFrenchApp* app,
    FuriString* frequency,
    FuriString* modulation) {
    furi_assert(app);
    furi_assert(frequency);
    furi_assert(modulation);
    
    // Get current frequency
    const POCSAGFrenchFrequency* freq = pocsag_french_get_frequency(app->txrx->current_frequency_index);
    
    // Format frequency string
    furi_string_printf(frequency, "%lu MHz", freq->frequency / 1000000);
    
    // Set modulation
    furi_string_set(modulation, "2FSK");
}

void pcsg_begin(POCSAGFrenchApp* app, uint8_t* preset_data) {
    furi_assert(app);
    
    // Initialize with current frequency
    const POCSAGFrenchFrequency* freq = pocsag_french_get_frequency(app->txrx->current_frequency_index);
    pcsg_preset_init(app, "FM95", freq->frequency, preset_data, preset_data ? 48 : 0);
    
    // Start receiver
    subghz_worker_start(app->txrx->worker, app->txrx->preset, app->txrx->radio_device);
    
    // Set state
    app->txrx->txrx_state = PCSGTxRxStateRx;
    
    // Start hopper if in hopping mode
    if(app->txrx->hopping_mode) {
        app->txrx->hopper_state = PCSGHopperStateRunning;
        app->txrx->hopper_idx_frequency = 0;
    }
}

uint32_t pcsg_rx(POCSAGFrenchApp* app, uint32_t frequency) {
    furi_assert(app);
    
    // Set frequency
    subghz_worker_set_frequency(app->txrx->worker, frequency);
    
    // Return the frequency
    return frequency;
}

void pcsg_idle(POCSAGFrenchApp* app) {
    furi_assert(app);
    
    // Stop receiver
    subghz_worker_stop(app->txrx->worker);
    subghz_devices_idle(app->txrx->radio_device);
    
    // Set state
    app->txrx->txrx_state = PCSGTxRxStateIDLE;
    app->txrx->hopper_state = PCSGHopperStateOFF;
}

void pcsg_rx_end(POCSAGFrenchApp* app) {
    furi_assert(app);
    
    // End receiver session
    subghz_worker_stop(app->txrx->worker);
    subghz_receiver_reset(app->txrx->receiver);
    
    // Set state
    app->txrx->txrx_state = PCSGTxRxStateIDLE;
}

void pcsg_sleep(POCSAGFrenchApp* app) {
    furi_assert(app);
    
    // Sleep radio device
    subghz_devices_sleep(app->txrx->radio_device);
    
    // Set state
    app->txrx->txrx_state = PCSGTxRxStateSleep;
}

void pcsg_hopper_update(POCSAGFrenchApp* app) {
    furi_assert(app);
    
    if(app->txrx->hopper_state == PCSGHopperStateRunning) {
        // Move to next frequency
        app->txrx->hopper_idx_frequency++;
        
        if(app->txrx->hopper_idx_frequency >= PCSG_FR_FREQUENCIES_COUNT) {
            app->txrx->hopper_idx_frequency = 0;
        }
        
        // Update current frequency
        app->txrx->current_frequency_index = app->txrx->hopper_idx_frequency;
        
        // Set new frequency
        const POCSAGFrenchFrequency* freq = pocsag_french_get_frequency(app->txrx->current_frequency_index);
        pcsg_rx(app, freq->frequency);
    }
}

void pcsg_set_frequency(POCSAGFrenchApp* app, uint8_t frequency_index) {
    furi_assert(app);
    
    if(frequency_index < PCSG_FR_FREQUENCIES_COUNT) {
        app->txrx->current_frequency_index = frequency_index;
        
        // Update preset
        const POCSAGFrenchFrequency* freq = pocsag_french_get_frequency(frequency_index);
        pcsg_preset_init(app, "FM95", freq->frequency, NULL, 0);
        
        // If receiver is running, update frequency
        if(app->txrx->txrx_state == PCSGTxRxStateRx) {
            pcsg_rx(app, freq->frequency);
        }
    }
}

void pcsg_toggle_hopping(POCSAGFrenchApp* app) {
    furi_assert(app);
    
    app->txrx->hopping_mode = !app->txrx->hopping_mode;
    
    if(app->txrx->hopping_mode) {
        app->txrx->hopper_state = PCSGHopperStateRunning;
        app->txrx->hopper_idx_frequency = 0;
    } else {
        app->txrx->hopper_state = PCSGHopperStateOFF;
        // Reset to current frequency
        const POCSAGFrenchFrequency* freq = pocsag_french_get_frequency(app->txrx->current_frequency_index);
        pcsg_rx(app, freq->frequency);
    }
}
