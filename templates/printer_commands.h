/*
 * Copyright 2021 Google LLC
 * SPDX-License-Identifier: MIT
 */

<%namespace name="command" file="/types_command.h"/>\
<%namespace name="types" file="/types.h"/>\
<%namespace name="union" file="/types_union.h"/>\
\
#ifndef VN_PROTOCOL_PRINTER_${GUARD}_H
#define VN_PROTOCOL_PRINTER_${GUARD}_H

% for ty in STRUCT_TYPES:
/* ${types.vn_type_descriptive_name(ty)} */

${types.vn_print_type_helpers(ty)}\
${types.vn_print_type(ty)}
% endfor
\
% for ty in COMMAND_TYPES:
${command.vn_print_command(ty)}
% endfor
\
#endif /* VN_PROTOCOL_PRINTER_${GUARD}_H */
