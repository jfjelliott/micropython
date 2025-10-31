#include "py/obj.h"
#include "py/runtime.h"

// Python-callable function
static mp_obj_t helloworld(void) {
    mp_printf(&mp_plat_print, "Hello World Again!!!!\n");
    return mp_const_none;
}
static MP_DEFINE_CONST_FUN_OBJ_0(helloworld_obj, helloworld);

// Module globals table
static const mp_rom_map_elem_t helloworld_module_globals_table[] = {
    { MP_ROM_QSTR(MP_QSTR_helloworld), MP_ROM_PTR(&helloworld_obj) },
};

static MP_DEFINE_CONST_DICT(helloworld_module_globals, helloworld_module_globals_table);

// Define module
const mp_obj_module_t helloworld_module = {
    .base = { &mp_type_module },
    .globals = (mp_obj_dict_t*)&helloworld_module_globals,
};

// Register the module
MP_REGISTER_MODULE(MP_QSTR_helloworld, helloworld_module);
