/*
 * Copyright 2021 Google LLC
 * SPDX-License-Identifier: MIT
 */

#include <inttypes.h>
#include "vkr_cs.h"

struct vn_cs_printer {
    char indent[1024];
    size_t indent_len;
};

static inline void
vn_cs_printer_init(struct vn_cs_printer *printer)
{
    memset(printer, 0, sizeof(*printer));
}

static inline void
vn_cs_printer_fini(struct vn_cs_printer *printer)
{
}

static inline void
vn_print(struct vn_cs_printer *printer, const char *key, const char *val)
{
    printf("%s%s = %s\n", printer->indent, key, val);
}

static inline void
vn_print_push(struct vn_cs_printer *printer, const char *key)
{
    printf("%s%s\n", printer->indent, key);

    memset(printer->indent + printer->indent_len, ' ', 2);
    printer->indent_len += 2;
    printer->indent[printer->indent_len] = '\0';
}

static inline void
vn_print_pop(struct vn_cs_printer *printer)
{
    printer->indent_len -= 2;
    printer->indent[printer->indent_len] = '\0';
}

static inline void
vn_print_pointer(struct vn_cs_printer *printer, const char *key, const void *val)
{
    printf("%s%s = %p\n", printer->indent, key, val);
}

static inline void
vn_print_val(struct vn_cs_printer *printer, const char *key, const void *val, size_t val_size)
{
    int64_t tmp;
    switch (val_size) {
    case 1:
        tmp = *((const uint8_t *)val);
        break;
    case 2:
        tmp = *((const uint16_t *)val);
        break;
    case 4:
        tmp = *((const uint32_t *)val);
        break;
    case 8:
        tmp = *((const uint64_t *)val);
        break;
    default:
        tmp = 123456890;
        break;
    }

    printf("%s%s = %" PRId64 "\n", printer->indent, key, tmp);
}
