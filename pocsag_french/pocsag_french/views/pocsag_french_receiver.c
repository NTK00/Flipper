#include "pocsag_french_receiver.h"
#include <gui/elements.h>

struct PCSGReceiver {
    View* view;
    POCSAGFrenchApp* app;
};

// Draw callback
static void pcsg_view_receiver_draw_callback(Canvas* canvas, void* context) {
    furi_assert(context);
    PCSGReceiver* receiver = context;
    POCSAGFrenchApp* app = receiver->app;
    
    // Get current frequency
    const POCSAGFrenchFrequency* freq = pocsag_french_get_frequency(app->txrx->current_frequency_index);
    
    // Draw header
    canvas_draw_str(canvas, 10, 10, "POCSAG Receiver");
    
    // Draw frequency
    FuriString* freq_str = furi_string_alloc();
    furi_string_printf(freq_str, "Freq: %s", freq->name);
    canvas_draw_str(canvas, 10, 22, furi_string_get_cstr(freq_str));
    furi_string_free(freq_str);
    
    // Draw hopping status
    if(app->txrx->hopping_mode) {
        canvas_draw_str(canvas, 10, 34, "Mode: Hopping");
        
        // Draw current hop index
        FuriString* hop_str = furi_string_alloc();
        furi_string_printf(hop_str, "Hop: %d/%d", app->txrx->hopper_idx_frequency + 1, PCSG_FR_FREQUENCIES_COUNT);
        canvas_draw_str(canvas, 10, 46, furi_string_get_cstr(hop_str));
        furi_string_free(hop_str);
    } else {
        canvas_draw_str(canvas, 10, 34, "Mode: Fixed");
    }
    
    // Draw status
    canvas_draw_str(canvas, 10, 58, "Status: Running");
    
    // Draw instructions
    canvas_draw_str(canvas, 10, 70, "Press BACK to exit");
}

// Input callback
static bool pcsg_view_receiver_input_callback(InputEvent* input_event, void* context) {
    furi_assert(context);
    PCSGReceiver* receiver = context;
    
    if(input_event->key == InputKeyBack) {
        return true;
    }
    
    return false;
}

PCSGReceiver* pcsg_view_receiver_alloc() {
    PCSGReceiver* receiver = malloc(sizeof(PCSGReceiver));
    receiver->view = view_alloc();
    
    view_set_context(receiver->view, receiver);
    view_set_draw_callback(receiver->view, pcsg_view_receiver_draw_callback);
    view_set_input_callback(receiver->view, pcsg_view_receiver_input_callback);
    
    return receiver;
}

void pcsg_view_receiver_free(PCSGReceiver* receiver) {
    furi_assert(receiver);
    view_free(receiver->view);
    free(receiver);
}

View* pcsg_view_receiver_get_view(PCSGReceiver* receiver) {
    furi_assert(receiver);
    return receiver->view;
}

void pcsg_view_receiver_set_app(PCSGReceiver* receiver, POCSAGFrenchApp* app) {
    furi_assert(receiver);
    receiver->app = app;
}

void pcsg_view_receiver_set_callbacks(PCSGReceiver* receiver, void* context) {
    UNUSED(context);
    // Callbacks can be set here if needed
}

void pcsg_view_receiver_update(PCSGReceiver* receiver) {
    furi_assert(receiver);
    view_commit_model(receiver->view, false);
}
