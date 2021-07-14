/*
 * Copyright 2021 Google LLC
 * SPDX-License-Identifier: MIT
 */

<%namespace name="types" file="/types.h"/>\
<%namespace name="custom" file="/types_custom.h"/>\
<%namespace name="scalar" file="/types_scalar.h"/>\
\
#ifndef VN_PROTOCOL_PRINTER_TYPES_H
#define VN_PROTOCOL_PRINTER_TYPES_H

#include "vn_protocol_renderer_defines.h"

% for ty in EARLY_SCALAR_TYPES:
/* ${types.vn_type_descriptive_name(ty)} */

${types.vn_print_type(ty)}
%   if 'need_array' in ty.attrs:
${scalar.vn_print_scalar_array(ty)}
%   endif
% endfor
\
${custom.vn_custom_print_size_t()}
${custom.vn_custom_print_blob()}
\
% for ty in SCALAR_TYPES:
/* ${types.vn_type_descriptive_name(ty)} */

${types.vn_print_type(ty)}
%   if 'need_array' in ty.attrs:
${scalar.vn_print_scalar_array(ty)}
%   endif
% endfor
\
#endif /* VN_PROTOCOL_PRINTER_TYPES_H */
