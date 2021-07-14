/*
 * Copyright 2021 Google LLC
 * SPDX-License-Identifier: MIT
 */

<%namespace name="types" file="/types.h"/>\
<%namespace name="handle" file="/types_handle.h"/>\
\
#ifndef VN_PROTOCOL_PRINTER_HANDLES_H
#define VN_PROTOCOL_PRINTER_HANDLES_H

#include "vn_protocol_printer_types.h"

% for ty in HANDLE_TYPES:
/* ${types.vn_type_descriptive_name(ty)} */

${types.vn_print_type(ty)}
% endfor
\
#endif /* VN_PROTOCOL_PRINTER_HANDLES_H */
