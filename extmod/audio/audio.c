#include "py/obj.h"
#include "py/runtime.h"
#include "hardware/pio.h"
#include "hardware/clocks.h"
#include "hardware/dma.h"
#include "hardware/gpio.h"
#include "pico/stdlib.h"

// Include your PIO program header (generated from .pio file)
//#include "i2s.pio.h"

// --- State ---
//static PIO audio_pio = pio0;
//static int audio_sm;
//static int audio_dma_chan;
static uint audio_pin_base;
static uint32_t *audio_buf;
static size_t audio_buf_len;

// --- init() ---
static mp_obj_t audio_init(mp_obj_t pin_base_obj) {
    audio_pin_base = mp_obj_get_int(pin_base_obj);

    // Claim unused SM
//    audio_sm = pio_claim_unused_sm(audio_pio, true);

    // Load I2S program
//    uint offset = pio_add_program(audio_pio, &i2s_program);

    // Configure SM
//    pio_sm_config c = i2s_program_get_default_config(offset);
//    sm_config_set_out_pins(&c, audio_pin_base, 1);
//    sm_config_set_sideset_pins(&c, audio_pin_base);
//    sm_config_set_out_shift(&c, false, true, 32);

//    pio_sm_init(audio_pio, audio_sm, offset, &c);
//    pio_sm_set_enabled(audio_pio, audio_sm, true);

    // Claim DMA
//    audio_dma_chan = dma_claim_unused_channel(true);
//    dma_channel_config cfg = dma_channel_get_default_config(audio_dma_chan);
//    channel_config_set_transfer_data_size(&cfg, DMA_SIZE_32);
//    channel_config_set_read_increment(&cfg, true);
//    channel_config_set_write_increment(&cfg, false);
//    channel_config_set_dreq(&cfg, pio_get_dreq(audio_pio, audio_sm, true));
//    dma_channel_configure(audio_dma_chan, &cfg, &audio_pio->txf[audio_sm], NULL, 0, false);

    return mp_const_none;
}
static MP_DEFINE_CONST_FUN_OBJ_1(audio_init_obj, audio_init);

// --- play_buffer(buf) ---
static mp_obj_t audio_play(mp_obj_t buf_obj) {
    mp_buffer_info_t bufinfo;
    mp_get_buffer_raise(buf_obj, &bufinfo, MP_BUFFER_READ);

    audio_buf = bufinfo.buf;
    audio_buf_len = bufinfo.len / 4; // assuming 32-bit samples

//    dma_channel_set_read_addr(audio_dma_chan, audio_buf, false);
//    dma_channel_set_trans_count(audio_dma_chan, audio_buf_len, true);

    // wait for DMA transfer to complete
//    dma_channel_wait_for_finish_blocking(audio_dma_chan);

    return mp_const_none;
}
static MP_DEFINE_CONST_FUN_OBJ_1(audio_play_obj, audio_play);

// --- Module ---
static const mp_rom_map_elem_t audio_module_globals_table[] = {
    { MP_ROM_QSTR(MP_QSTR_init), MP_ROM_PTR(&audio_init_obj) },
    { MP_ROM_QSTR(MP_QSTR_play), MP_ROM_PTR(&audio_play_obj) },
};

static MP_DEFINE_CONST_DICT(audio_module_globals, audio_module_globals_table);

const mp_obj_module_t audio_module = {
    .base = { &mp_type_module },
    .globals = (mp_obj_dict_t*)&audio_module_globals,
};

MP_REGISTER_MODULE(MP_QSTR_audio, audio_module);
