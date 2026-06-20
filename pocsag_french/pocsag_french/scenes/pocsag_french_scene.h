#pragma once

#include "pocsag_french_app_i.h"

// Scene types
typedef enum {
    POCSAGFrenchSceneStart,
    POCSAGFrenchSceneReceiver,
    POCSAGFrenchSceneReceiverInfo,
    POCSAGFrenchSceneSettings,
    POCSAGFrenchSceneCount,
} POCSAGFrenchScene;

// Scene handlers
extern const SceneManagerHandlers pocsag_french_scene_handlers;

// Scene callbacks
void pocsag_french_scene_start_on_enter(void* context);
bool pocsag_french_scene_start_on_event(void* context, SceneManagerEvent event);
void pocsag_french_scene_start_on_exit(void* context);

void pocsag_french_scene_receiver_on_enter(void* context);
bool pocsag_french_scene_receiver_on_event(void* context, SceneManagerEvent event);
void pocsag_french_scene_receiver_on_exit(void* context);

void pocsag_french_scene_receiver_info_on_enter(void* context);
bool pocsag_french_scene_receiver_info_on_event(void* context, SceneManagerEvent event);
void pocsag_french_scene_receiver_info_on_exit(void* context);

void pocsag_french_scene_settings_on_enter(void* context);
bool pocsag_french_scene_settings_on_event(void* context, SceneManagerEvent event);
void pocsag_french_scene_settings_on_exit(void* context);
