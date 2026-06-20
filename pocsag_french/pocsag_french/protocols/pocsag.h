#pragma once

#include <lib/subghz/protocols/base.h>
#include <lib/subghz/blocks/const.h>
#include <lib/subghz/blocks/math.h>

// POCSAG protocol definition
#define POCSAG_PREAMBLE_BITS 576
#define POCSAG_CODEWORD_SIZE 32
#define POCSAG_BATCH_SIZE 16

// POCSAG baud rates
#define POCSAG_512_BAUD 512
#define POCSAG_1200_BAUD 1200
#define POCSAG_2400_BAUD 2400

// POCSAG functions
typedef struct POCSAGDecoder POCSAGDecoder;

typedef struct {
    SubGhzBlockGeneric generic;
    uint32_t frequency;
    uint8_t baud_rate;
} POCSAGBlock;

// Decoder structure
struct POCSAGDecoder {
    SubGhzProtocolDecoderBase base;
    POCSAGBlock* block;
    uint8_t* data;
    size_t data_size;
    uint8_t state;
    uint32_t preamble_count;
    uint32_t codeword_count;
    uint32_t current_codeword;
};

// Protocol registry
const SubGhzProtocolRegistry pocsag_french_protocol_registry;
