/*
 * Copyright 2021 Google LLC
 * SPDX-License-Identifier: MIT
 */

#include <errno.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "vn_protocol_printer.h"
#include "vn_protocol_renderer.h"

struct global {
    const char *filename;
};

static struct global global;

static void
dump(const void *data, size_t size)
{
    struct vkr_cs_decoder dec;
    vkr_cs_decoder_init(&dec, NULL);
    vkr_cs_decoder_set_stream(&dec, data, size);

    struct vn_cs_printer printer;
    vn_cs_printer_init(&printer);

    while (vkr_cs_decoder_has_command(&dec)) {
	vn_dump_command(&printer, (struct vn_cs_decoder *)&dec, dec.cur - data);

        if (vkr_cs_decoder_get_fatal(&dec)) {
            fprintf(stderr, "failed to decode\n");
            break;
        }
    }

    vkr_cs_decoder_fini(&dec);
    vn_cs_printer_fini(&printer);
}

static void *
read_file(const char *filename, size_t *out_size)
{
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        fprintf(stderr, "failed to open %s: %s\n", filename, strerror(errno));
        return NULL;
    }

    off_t size = -1;
    if (!fseeko(fp, 0, SEEK_END)) {
        size = ftello(fp);
        if (fseeko(fp, 0, SEEK_SET))
            size = -1;
    }
    if (size < 0) {
        fprintf(stderr, "failed to get file size: %s\n", strerror(errno));
        goto fail;
    }

    void *data = malloc(size);
    size_t read = fread(data, 1, size, fp);
    if (read != (size_t)size) {
        fprintf(stderr, "failed to read the whole file: %s\n", strerror(errno));
        goto fail;
    }

    fclose(fp);

    *out_size = size;
    return data;

fail:
    fclose(fp);
    return NULL;
}

static void
parse_args(int argc, const char **argv)
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    global.filename = argv[1];
}

int
main(int argc, const char **argv)
{
    parse_args(argc, argv);

    size_t size;
    void *data = read_file(global.filename, &size);
    if (!data)
        return -1;

    dump(data, size);

    free(data);

    return 0;
}
