/*
 * Copyright 2021 Google LLC
 * SPDX-License-Identifier: MIT
 */

#ifndef VKR_CS_H
#define VKR_CS_H

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#include <vulkan/vulkan.h>

struct vkr_cs_encoder;
struct util_hash_table_u64;

struct vkr_cs_decoder {
    void *temp_pool;
    void *temp_end;
    void *temp_cur;

    const void *cur;
    const void *end;
};

struct vkr_cs_printer {
    int dummy;
};

typedef uint64_t vkr_object_id;

struct vkr_object {
    union {
        uint64_t u64;
    } handle;
};

static inline void
vkr_cs_encoder_write(struct vkr_cs_encoder *enc,
                     size_t size,
                     const void *val,
                     size_t val_size)
{
}

static inline void
vkr_cs_decoder_init(struct vkr_cs_decoder *dec,
                    const struct util_hash_table_u64 *object_table)
{
    memset(dec, 0, sizeof(*dec));
}

void
vkr_cs_decoder_fini(struct vkr_cs_decoder *dec)
{
    free(dec->temp_pool);
}

static inline void
vkr_cs_decoder_set_fatal(const struct vkr_cs_decoder *dec)
{
    abort();
}

static inline bool
vkr_cs_decoder_get_fatal(const struct vkr_cs_decoder *dec)
{
   return false;
}

static inline void
vkr_cs_decoder_set_stream(struct vkr_cs_decoder *dec, const void *data, size_t size)
{
   dec->cur = data;
   dec->end = dec->cur + size;
}

static inline bool
vkr_cs_decoder_has_command(const struct vkr_cs_decoder *dec)
{
   return dec->cur < dec->end;
}

static inline void
vkr_cs_decoder_read(struct vkr_cs_decoder *dec,
                    size_t size,
                    void *val,
                    size_t val_size)
{
    memcpy(val, dec->cur, val_size);
    dec->cur += size;
}

static inline void
vkr_cs_decoder_peek(const struct vkr_cs_decoder *dec,
                    size_t size,
                    void *val,
                    size_t val_size)
{
    memcpy(val, dec->cur, val_size);
}

static inline struct vkr_object *
vkr_cs_decoder_lookup_object(const struct vkr_cs_decoder *dec,
                             vkr_object_id id)
{
    return (struct vkr_object *)id;
}

static inline void
vkr_cs_decoder_reset_temp_pool(struct vkr_cs_decoder *dec)
{
    dec->temp_cur = dec->temp_pool;
}

static inline void *
vkr_cs_decoder_alloc_temp(struct vkr_cs_decoder *dec, size_t size)
{
    if (size > (size_t)(dec->temp_end - dec->temp_cur)) {
        const size_t used = dec->temp_cur - dec->temp_pool;
        const size_t need = size + used;
        if (need < size)
            return NULL;

        size_t new_size = dec->temp_pool ? dec->temp_end - dec->temp_pool : 32 * 1042 * 1024;
        while (new_size < need) {
            new_size *= 2;
            if (!new_size)
                return NULL;
        }

        /* XXX this invalidates all pointers */
        void *new_pool = realloc(dec->temp_pool, new_size);
        if (!new_pool)
            return NULL;

        dec->temp_pool = new_pool;
        dec->temp_end = new_pool + new_size;
        dec->temp_cur = new_pool + used;
    }

    void *ptr = dec->temp_cur;
    dec->temp_cur += (size + 7) & ~7;
    return ptr;
}

static inline bool
vkr_cs_handle_indirect_id(VkObjectType type)
{
    return false;
}

static inline vkr_object_id
vkr_cs_handle_load_id(const void **handle, VkObjectType type)
{
    const vkr_object_id *p = (const vkr_object_id *)handle;
    return *p;
}

static inline void
vkr_cs_handle_store_id(void **handle,
                       vkr_object_id id,
                       VkObjectType type)
{
    vkr_object_id *p = (vkr_object_id *)handle;
    *p = id;
}

#endif /* VKR_CS_H */
