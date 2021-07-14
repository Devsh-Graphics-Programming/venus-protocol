/*
 * Copyright 2021 Google LLC
 * SPDX-License-Identifier: MIT
 */

#ifndef VN_PROTOCOL_PRINTER_DUMP_H
#define VN_PROTOCOL_PRINTER_DUMP_H

% for inc in INCLUDES:
#include "vn_protocol_printer_${inc}.h"
% endfor
% for inc in INCLUDES:
#include "vn_protocol_renderer_${inc}.h"
% endfor

static inline
void vn_dump_command(struct vn_cs_printer *printer, struct vn_cs_decoder *dec, size_t offset)
{
    VkCommandTypeEXT cmd_type;
    VkCommandFlagsEXT cmd_flags;

    vn_decode_VkCommandTypeEXT(dec, &cmd_type);
    vn_decode_VkFlags(dec, &cmd_flags);

    switch (cmd_type) {
% for ty in COMMAND_TYPES:
    case ${ty.attrs['c_type']}: {
            struct vn_command_${ty.name} args;
            vn_decode_${ty.name}_args_temp(dec, &args);
            if (!vn_cs_decoder_get_fatal(dec))
                vn_print_${ty.name}(printer, cmd_flags, offset, &args);
        }
        break;
% endfor
% for ty in COMMAND_SKIPPED:
   case ${ty.attrs['c_type']}:
% endfor
   default:
       vn_cs_decoder_set_fatal(dec);
       break;
    }

    vn_cs_decoder_reset_temp_pool(dec);
}

#endif /* VN_PROTOCOL_PRINTER_DUMP_H */
