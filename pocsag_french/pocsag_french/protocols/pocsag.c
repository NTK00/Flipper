#include "pocsag.h"
#include <lib/subghz/blocks/decoder.h>

// POCSAG decoder state
#define POCSAG_STATE_PREAMBLE 0
#define POCSAG_STATE_SYNC 1
#define POCSAG_STATE_DATA 2

// POCSAG decoder implementation
static void* pocsag_decoder_alloc(SubGhzEnvironment* environment) {
    UNUSED(environment);
    POCSAGDecoder* decoder = malloc(sizeof(POCSAGDecoder));
    decoder->base.protocol = &pocsag_french_protocol_registry;
    decoder->block = NULL;
    decoder->data = NULL;
    decoder->data_size = 0;
    decoder->state = POCSAG_STATE_PREAMBLE;
    decoder->preamble_count = 0;
    decoder->codeword_count = 0;
    decoder->current_codeword = 0;
    return decoder;
}

static void pocsag_decoder_free(void* context) {
    furi_assert(context);
    POCSAGDecoder* decoder = context;
    if(decoder->block) free(decoder->block);
    if(decoder->data) free(decoder->data);
    free(decoder);
}

static void pocsag_decoder_reset(void* context) {
    furi_assert(context);
    POCSAGDecoder* decoder = context;
    decoder->state = POCSAG_STATE_PREAMBLE;
    decoder->preamble_count = 0;
    decoder->codeword_count = 0;
    decoder->current_codeword = 0;
}

static void pocsag_decoder_feed(void* context, bool level, uint32_t duration) {
    furi_assert(context);
    POCSAGDecoder* decoder = context;
    
    // Simple POCSAG decoder implementation
    // This is a placeholder - a full implementation would be more complex
    
    if(decoder->state == POCSAG_STATE_PREAMBLE) {
        // Looking for preamble (alternating 01 pattern)
        if(level != (decoder->preamble_count % 2)) {
            decoder->preamble_count++;
            if(decoder->preamble_count >= POCSAG_PREAMBLE_BITS) {
                decoder->state = POCSAG_STATE_SYNC;
                decoder->preamble_count = 0;
            }
        } else {
            decoder->preamble_count = 0;
        }
    } else if(decoder->state == POCSAG_STATE_SYNC) {
        // Looking for sync codeword (0x7CD215D8)
        decoder->current_codeword = (decoder->current_codeword << 1) | (level ? 1 : 0);
        decoder->codeword_count++;
        
        if(decoder->codeword_count >= POCSAG_CODEWORD_SIZE) {
            if(decoder->current_codeword == 0x7CD215D8) {
                decoder->state = POCSAG_STATE_DATA;
                decoder->codeword_count = 0;
                decoder->current_codeword = 0;
            } else {
                decoder->state = POCSAG_STATE_PREAMBLE;
                decoder->preamble_count = 0;
            }
        }
    } else if(decoder->state == POCSAG_STATE_DATA) {
        // Decoding data codewords
        decoder->current_codeword = (decoder->current_codeword << 1) | (level ? 1 : 0);
        decoder->codeword_count++;
        
        if(decoder->codeword_count >= POCSAG_CODEWORD_SIZE) {
            // Process codeword
            // In a real implementation, we would decode the message here
            
            decoder->codeword_count = 0;
            decoder->current_codeword = 0;
        }
    }
}

// Protocol decoder definition
static const SubGhzProtocolDecoder pocsag_decoder = {
    .alloc = pocsag_decoder_alloc,
    .free = pocsag_decoder_free,
    .reset = pocsag_decoder_reset,
    .feed = pocsag_decoder_feed,
    .get_hash_data = NULL,
    .serialize = NULL,
    .deserialize = NULL,
    .get_string = NULL,
};

// Protocol definition
static const SubGhzProtocol pocsag_protocol = {
    .name = "POCSAG",
    .type = SubGhzProtocolTypeDynamic,
    .flag = SubGhzProtocolFlag_Decodable | SubGhzProtocolFlag_315MHz | SubGhzProtocolFlag_433MHz | SubGhzProtocolFlag_868MHz | SubGhzProtocolFlag_915MHz,
    .decoder = &pocsag_decoder,
};

// Protocol registry
const SubGhzProtocolRegistry pocsag_french_protocol_registry = {
    .name = "POCSAG French",
    .protocols = &pocsag_protocol,
    .count = 1,
};
