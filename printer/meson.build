# Copyright 2021 Google LLC
# SPDX-License-Identifier: MIT

vn_protocol_printer_files = files(
  'main.c',
)

vn_protocol_printer = executable(
  'vn_protocol_printer',
  [vn_protocol_printer_files,
   vn_protocol_printer,
   vn_protocol_renderer],
  include_directories: ['../include',
                        '../include/vulkan'],
  c_args: ['-D_GNU_SOURCE'],
)
