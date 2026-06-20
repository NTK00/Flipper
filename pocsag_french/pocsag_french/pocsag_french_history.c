#include "pocsag_french_history.h"
#include <furi_hal.h>

PCSGHistory* pcsg_history_alloc() {
    PCSGHistory* history = malloc(sizeof(PCSGHistory));
    history->items = malloc(sizeof(PCSGHistoryItem) * PCSG_HISTORY_MAX_ITEMS);
    history->count = 0;
    history->capacity = PCSG_HISTORY_MAX_ITEMS;
    
    for(uint8_t i = 0; i < PCSG_HISTORY_MAX_ITEMS; i++) {
        history->items[i].message = furi_string_alloc();
        history->items[i].timestamp = furi_string_alloc();
    }
    
    return history;
}

void pcsg_history_free(PCSGHistory* history) {
    furi_assert(history);
    
    for(uint8_t i = 0; i < history->capacity; i++) {
        furi_string_free(history->items[i].message);
        furi_string_free(history->items[i].timestamp);
    }
    
    free(history->items);
    free(history);
}

void pcsg_history_add(PCSGHistory* history, uint32_t frequency, const char* message) {
    furi_assert(history);
    
    if(history->count >= history->capacity) {
        // Shift all items up
        for(uint8_t i = 1; i < history->capacity; i++) {
            history->items[i-1].frequency = history->items[i].frequency;
            furi_string_set(history->items[i-1].message, furi_string_get_cstr(history->items[i].message));
            furi_string_set(history->items[i-1].timestamp, furi_string_get_cstr(history->items[i].timestamp));
        }
        history->count = history->capacity - 1;
    }
    
    // Add new item
    history->items[history->count].frequency = frequency;
    furi_string_set(history->items[history->count].message, message);
    
    // Get current timestamp
    FuriString* timestamp = furi_string_alloc();
    furi_hal_rtc_get_datetime_str(timestamp);
    furi_string_set(history->items[history->count].timestamp, furi_string_get_cstr(timestamp));
    furi_string_free(timestamp);
    
    history->count++;
}

void pcsg_history_clear(PCSGHistory* history) {
    furi_assert(history);
    
    for(uint8_t i = 0; i < history->count; i++) {
        furi_string_reset(history->items[i].message);
        furi_string_reset(history->items[i].timestamp);
    }
    
    history->count = 0;
}
