#pragma once

#include "helpers/pocsag_french_types.h"
#include "helpers/pocsag_french_frequencies.h"
#include "helpers/radio_device_loader.h"

#include "scenes/pocsag_french_scene.h"
#include <gui/gui.h>
#include <gui/view_dispatcher.h>
#include <gui/scene_manager.h>
#include <gui/modules/submenu.h>
#include <gui/modules/variable_item_list.h>
#include <gui/modules/widget.h>
#include <notification/notification_messages.h>
#include "views/pocsag_french_receiver.h"
#include "views/pocsag_french_receiver_info.h"
#include "pocsag_french_history.h"

#include <lib/subghz/subghz_setting.h>
#include <lib/subghz/subghz_worker.h>
#include <lib/subghz/receiver.h>
#include <lib/subghz/transmitter.h>
#include <lib/subghz/registry.h>
#include <lib/subghz/devices/devices.h>

typedef struct POCSAGFrenchApp POCSAGFrenchApp;

struct POCSAGFrenchTxRx {
    SubGhzWorker* worker;

    SubGhzEnvironment* environment;
    SubGhzReceiver* receiver;
    SubGhzRadioPreset* preset;
    PCSGHistory* history;
    uint16_t idx_menu_chosen;
    PCSGTxRxState txrx_state;
    PCSGHopperState hopper_state;
    uint8_t hopper_timeout;
    uint8_t hopper_idx_frequency;
    PCSGRxKeyState rx_key_state;
    uint8_t current_frequency_index;
    bool hopping_mode;

    const SubGhzDevice* radio_device;
};

typedef struct POCSAGFrenchTxRx POCSAGFrenchTxRx;

struct POCSAGFrenchApp {
    Gui* gui;
    ViewDispatcher* view_dispatcher;
    POCSAGFrenchTxRx* txrx;
    SceneManager* scene_manager;
    NotificationApp* notifications;
    VariableItemList* variable_item_list;
    Submenu* submenu;
    Widget* widget;
    PCSGReceiver* pcsg_receiver;
    PCSGReceiverInfo* pcsg_receiver_info;
    PCSGLock lock;
    SubGhzSetting* setting;
};

void pcsg_preset_init(
    void* context,
    const char* preset_name,
    uint32_t frequency,
    uint8_t* preset_data,
    size_t preset_data_size);
void pcsg_get_frequency_modulation(
    POCSAGFrenchApp* app,
    FuriString* frequency,
    FuriString* modulation);
void pcsg_begin(POCSAGFrenchApp* app, uint8_t* preset_data);
uint32_t pcsg_rx(POCSAGFrenchApp* app, uint32_t frequency);
void pcsg_idle(POCSAGFrenchApp* app);
void pcsg_rx_end(POCSAGFrenchApp* app);
void pcsg_sleep(POCSAGFrenchApp* app);
void pcsg_hopper_update(POCSAGFrenchApp* app);
void pcsg_set_frequency(POCSAGFrenchApp* app, uint8_t frequency_index);
void pcsg_toggle_hopping(POCSAGFrenchApp* app);
