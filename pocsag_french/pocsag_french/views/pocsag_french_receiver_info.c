#include "pocsag_french_receiver_info.h"
#include "pocsag_french_history.h"
#include <gui/elements.h>

// Draw callback
static void pcsg_view_receiver_info_draw_callback(Canvas* canvas, void* context) {
    furi_assert(context);
    PCSGReceiverInfo* receiver_info = context;
    POCSAGFrenchApp* app = receiver_info->app;
    
    // Draw header
    canvas_draw_str(canvas, 10, 10, "POCSAG History");
    
    // Draw history items
    if(app->txrx->history && app->txrx->history->count > 0) {
        uint8_t y = 22;
        for(uint8_t i = 0; i < app->txrx->history->count && i < 10; i++) {
            // In a real implementation, we would display actual history items
            // For now, just show placeholder
            FuriString* item_str = furi_string_alloc();
            furi_string_printf(item_str, "%d. Message %d", i + 1, i + 1);
            canvas_draw_str(canvas, 10, y, furi_string_get_cstr(item_str));
            furi_string_free(item_str);
            y += 12;
        }
    } else {
        canvas_draw_str(canvas, 10, 34, "No messages yet");
    }
    
    // Draw instructions
    canvas_draw_str(canvas, 10, 70, "Press BACK to exit");
}

// Input callback
static bool pcsg_view_receiver_info_input_callback(InputEvent* input_event, void* context) {
    furi_assert(context);
    PCSGReceiverInfo* receiver_info = context;
    
    if(input_event->key == InputKeyBack) {
        return true;
    }
    
    return false;
}

PCSGReceiverInfo* pcsg_view_receiver_info_alloc() {
    PCSGReceiverInfo* receiver_info = malloc(sizeof(PCSGReceiverInfo));
    receiver_info->view = view_alloc();
    
    view_set_context(receiver_info->view, receiver_info);
    view_set_draw_callback(receiver_info->view, pcsg_view_receiver_info_draw_callback);
    view_set_input_callback(receiver_info->view, pcsg_view_receiver_info_input_callback);
    
    return receiver_info;
}

void pcsg_view_receiver_info_free(PCSGReceiverInfo* receiver_info) {
    furi_assert(receiver_info);
    view_free(receiver_info->view);
    free(receiver_info);
}

View* pcsg_view_receiver_info_get_view(PCSGReceiverInfo* receiver_info) {
    furi_assert(receiver_info);
    return receiver_info->view;
}

void pcsg_view_receiver_info_set_app(PCSGReceiverInfo* receiver_info, POCSAGFrenchApp* app) {
    furi_assert(receiver_info);
    receiver_info->app = app;
}

void pcsg_view_receiver_info_update(PCSGReceiverInfo* receiver_info) {
    furi_assert(receiver_info);
    view_commit_model(receiver_info->view, false);
}
