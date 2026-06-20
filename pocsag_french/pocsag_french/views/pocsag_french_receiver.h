#pragma once

#include "pocsag_french_app_i.h"

typedef struct PCSGReceiver PCSGReceiver;

typedef void (*PCSGReceiverCallback)(void* context);

struct PCSGReceiver {
    View* view;
    POCSAGFrenchApp* app;
    PCSGReceiverCallback callback;
    void* callback_context;
};

// View functions
PCSGReceiver* pcsg_view_receiver_alloc();
void pcsg_view_receiver_free(PCSGReceiver* receiver);
View* pcsg_view_receiver_get_view(PCSGReceiver* receiver);

// Set app and callbacks
void pcsg_view_receiver_set_app(PCSGReceiver* receiver, POCSAGFrenchApp* app);
void pcsg_view_receiver_set_callbacks(PCSGReceiver* receiver, void* context);

// Update functions
void pcsg_view_receiver_update(PCSGReceiver* receiver);
