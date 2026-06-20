#pragma once

#include <furi.h>

#define PCSG_HISTORY_MAX_ITEMS 50

typedef struct {
    uint32_t frequency;
    FuriString* message;
    FuriString* timestamp;
} PCSGHistoryItem;

typedef struct {
    PCSGHistoryItem* items;
    uint8_t count;
    uint8_t capacity;
} PCSGHistory;

// History functions
PCSGHistory* pcsg_history_alloc();
void pcsg_history_free(PCSGHistory* history);

// Add item to history
void pcsg_history_add(PCSGHistory* history, uint32_t frequency, const char* message);

// Clear history
void pcsg_history_clear(PCSGHistory* history);
