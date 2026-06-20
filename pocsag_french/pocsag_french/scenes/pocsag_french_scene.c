#include "pocsag_french_scene.h"
#include "pocsag_french_app_i.h"

// Scene handlers definition
const SceneManagerHandlers pocsag_french_scene_handlers = {
    [POCSAGFrenchSceneStart] = {
        .on_enter = pocsag_french_scene_start_on_enter,
        .on_event = pocsag_french_scene_start_on_event,
        .on_exit = pocsag_french_scene_start_on_exit,
    },
    [POCSAGFrenchSceneReceiver] = {
        .on_enter = pocsag_french_scene_receiver_on_enter,
        .on_event = pocsag_french_scene_receiver_on_event,
        .on_exit = pocsag_french_scene_receiver_on_exit,
    },
    [POCSAGFrenchSceneReceiverInfo] = {
        .on_enter = pocsag_french_scene_receiver_info_on_enter,
        .on_event = pocsag_french_scene_receiver_info_on_event,
        .on_exit = pocsag_french_scene_receiver_info_on_exit,
    },
    [POCSAGFrenchSceneSettings] = {
        .on_enter = pocsag_french_scene_settings_on_enter,
        .on_event = pocsag_french_scene_settings_on_event,
        .on_exit = pocsag_french_scene_settings_on_exit,
    },
};

// Start Scene
void pocsag_french_scene_start_on_enter(void* context) {
    POCSAGFrenchApp* app = context;
    
    // Set up submenu
    submenu_reset(app->submenu);
    submenu_set_header(app->submenu, "POCSAG French");
    
    // Add menu items
    submenu_add_item(app->submenu, "Start Receiver", POCSAGFrenchSceneReceiver, NULL, NULL);
    submenu_add_item(app->submenu, "History", POCSAGFrenchSceneReceiverInfo, NULL, NULL);
    submenu_add_item(app->submenu, "Settings", POCSAGFrenchSceneSettings, NULL, NULL);
    
    // Set current view to submenu
    view_dispatcher_switch_to_view(app->view_dispatcher, POCSAGFrenchViewSubmenu);
}

bool pocsag_french_scene_start_on_event(void* context, SceneManagerEvent event) {
    POCSAGFrenchApp* app = context;
    
    if(event.type == SceneManagerEventTypeCustom) {
        switch(event.event) {
            case POCSAGFrenchSceneReceiver:
                scene_manager_next_scene(app->scene_manager, POCSAGFrenchSceneReceiver);
                return true;
            case POCSAGFrenchSceneReceiverInfo:
                scene_manager_next_scene(app->scene_manager, POCSAGFrenchSceneReceiverInfo);
                return true;
            case POCSAGFrenchSceneSettings:
                scene_manager_next_scene(app->scene_manager, POCSAGFrenchSceneSettings);
                return true;
            default:
                break;
        }
    }
    
    return false;
}

void pocsag_french_scene_start_on_exit(void* context) {
    UNUSED(context);
}

// Receiver Scene
void pocsag_french_scene_receiver_on_enter(void* context) {
    POCSAGFrenchApp* app = context;
    
    // Start receiver
    pcsg_begin(app, NULL);
    
    // Set up receiver view
    pcsg_view_receiver_set_app(app->pcsg_receiver, app);
    pcsg_view_receiver_set_callbacks(app->pcsg_receiver, app);
    
    // Switch to receiver view
    view_dispatcher_switch_to_view(app->view_dispatcher, POCSAGFrenchViewReceiver);
}

bool pocsag_french_scene_receiver_on_event(void* context, SceneManagerEvent event) {
    POCSAGFrenchApp* app = context;
    
    if(event.type == SceneManagerEventTypeBack) {
        // Stop receiver
        pcsg_idle(app);
        pcsg_rx_end(app);
        
        // Go back to start scene
        scene_manager_previous_scene(app->scene_manager);
        return true;
    }
    
    return false;
}

void pocsag_french_scene_receiver_on_exit(void* context) {
    POCSAGFrenchApp* app = context;
    pcsg_idle(app);
    pcsg_rx_end(app);
}

// Receiver Info Scene
void pocsag_french_scene_receiver_info_on_enter(void* context) {
    POCSAGFrenchApp* app = context;
    
    // Set up receiver info view
    pcsg_view_receiver_info_set_app(app->pcsg_receiver_info, app);
    
    // Switch to receiver info view
    view_dispatcher_switch_to_view(app->view_dispatcher, POCSAGFrenchViewReceiverInfo);
}

bool pocsag_french_scene_receiver_info_on_event(void* context, SceneManagerEvent event) {
    POCSAGFrenchApp* app = context;
    
    if(event.type == SceneManagerEventTypeBack) {
        // Go back to start scene
        scene_manager_previous_scene(app->scene_manager);
        return true;
    }
    
    return false;
}

void pocsag_french_scene_receiver_info_on_exit(void* context) {
    UNUSED(context);
}

// Settings Scene
void pocsag_french_scene_settings_on_enter(void* context) {
    POCSAGFrenchApp* app = context;
    
    // Set up variable item list for settings
    variable_item_list_reset(app->variable_item_list);
    
    // Add frequency selection
    VariableItem* frequency_item = variable_item_list_add(app->variable_item_list, 
        "Frequency", PCSG_FR_FREQUENCIES_COUNT, NULL, NULL);
    
    // Set current frequency
    const POCSAGFrenchFrequency* freq = pocsag_french_get_frequency(app->txrx->current_frequency_index);
    variable_item_set_current_value_text(frequency_item, freq->name);
    
    // Add hopping mode toggle
    VariableItem* hopping_item = variable_item_list_add(app->variable_item_list,
        "Hopping Mode", 2, NULL, NULL);
    variable_item_set_current_value_text(hopping_item, app->txrx->hopping_mode ? "ON" : "OFF");
    
    // Add back item
    variable_item_list_add(app->variable_item_list, "Back", 0, NULL, NULL);
    
    // Switch to settings view
    view_dispatcher_switch_to_view(app->view_dispatcher, POCSAGFrenchViewSettings);
}

bool pocsag_french_scene_settings_on_event(void* context, SceneManagerEvent event) {
    POCSAGFrenchApp* app = context;
    
    if(event.type == SceneManagerEventTypeCustom) {
        VariableItem* item = event.event_data;
        uint8_t index = variable_item_get_current_value_index(item);
        
        if(strcmp(variable_item_get_text(item), "Frequency") == 0) {
            // Change frequency
            app->txrx->current_frequency_index = index;
            const POCSAGFrenchFrequency* freq = pocsag_french_get_frequency(index);
            variable_item_set_current_value_text(item, freq->name);
            
            // If not in hopping mode, update the receiver
            if(!app->txrx->hopping_mode) {
                pcsg_set_frequency(app, index);
            }
            
            return true;
        } else if(strcmp(variable_item_get_text(item), "Hopping Mode") == 0) {
            // Toggle hopping mode
            app->txrx->hopping_mode = (index == 1); // 1 = ON, 0 = OFF
            variable_item_set_current_value_text(item, app->txrx->hopping_mode ? "ON" : "OFF");
            
            if(app->txrx->hopping_mode) {
                // Start hopping
                app->txrx->hopper_state = PCSGHopperStateRunning;
                app->txrx->hopper_idx_frequency = 0;
            } else {
                // Stop hopping
                app->txrx->hopper_state = PCSGHopperStateOFF;
                // Set to current frequency
                pcsg_set_frequency(app, app->txrx->current_frequency_index);
            }
            
            return true;
        } else if(strcmp(variable_item_get_text(item), "Back") == 0) {
            // Go back to start scene
            scene_manager_previous_scene(app->scene_manager);
            return true;
        }
    }
    
    return false;
}

void pocsag_french_scene_settings_on_exit(void* context) {
    UNUSED(context);
}
