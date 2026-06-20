#pragma once

#include <furi.h>
#include <furi_hal.h>

#define PCSG_FR_VERSION_APP FAP_VERSION
#define PCSG_FR_DEVELOPED \
    "@NTK00\\nInspired by xMasterX/flipper-pager"
#define PCSG_FR_GITHUB "https://github.com/NTK00/Flipper"

#define PCSG_FR_KEY_FILE_VERSION 1
#define PCSG_FR_KEY_FILE_TYPE "Flipper POCSAG French Key File"

// French POCSAG frequencies in Hz
#define PCSG_FR_FREQ_466_025 466025000
#define PCSG_FR_FREQ_466_050 466050000
#define PCSG_FR_FREQ_466_075 466075000
#define PCSG_FR_FREQ_466_175 466175000
#define PCSG_FR_FREQ_466_20625 466206250
#define PCSG_FR_FREQ_466_23125 466231250

#define PCSG_FR_FREQUENCIES_COUNT 6

/** PCSGRxKeyState state */
typedef enum {
    PCSGRxKeyStateIDLE,
    PCSGRxKeyStateBack,
    PCSGRxKeyStateStart,
    PCSGRxKeyStateAddKey,
} PCSGRxKeyState;

/** PCSGHopperState state */
typedef enum {
    PCSGHopperStateOFF,
    PCSGHopperStateRunning,
    PCSGHopperStatePause,
    PCSGHopperStateRSSITimeOut,
} PCSGHopperState;

/** PCSGLock */
typedef enum {
    PCSGLockOff,
    PCSGLockOn,
} PCSGLock;

typedef enum {
    POCSAGFrenchViewVariableItemList,
    POCSAGFrenchViewSubmenu,
    POCSAGFrenchViewReceiver,
    POCSAGFrenchViewReceiverInfo,
    POCSAGFrenchViewWidget,
    POCSAGFrenchViewSettings,
} POCSAGFrenchView;

/** POCSAGFrenchTxRx state */
typedef enum {
    PCSGTxRxStateIDLE,
    PCSGTxRxStateRx,
    PCSGTxRxStateTx,
    PCSGTxRxStateSleep,
} PCSGTxRxState;

// Frequency list structure
typedef struct {
    uint32_t frequency;
    const char* name;
} POCSAGFrenchFrequency;

// External declaration of frequency list
extern const POCSAGFrenchFrequency pocsag_french_frequencies[PCSG_FR_FREQUENCIES_COUNT];
