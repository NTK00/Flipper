#pragma once

#include "pocsag_french_app_i.h"

typedef struct PCSGReceiverInfo PCSGReceiverInfo;

struct PCSGReceiverInfo {
    View* view;
    POCSAGFrenchApp* app;
};

// View functions
PCSGReceiverInfo* pcsg_view_receiver_info_alloc();
void pcsg_view_receiver_info_free(PCSGReceiverInfo* receiver_info);
View* pcsg_view_receiver_info_get_view(PCSGReceiverInfo* receiver_info);

// Set app
void pcsg_view_receiver_info_set_app(PCSGReceiverInfo* receiver_info, POCSAGFrenchApp* app);

// Update functions
void pcsg_view_receiver_info_update(PCSGReceiverInfo* receiver_info);
