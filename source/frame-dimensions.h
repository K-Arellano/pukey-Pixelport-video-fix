/* SPDX-License-Identifier: GPL-3.0-or-later */
#ifndef FRAME_DIMENSIONS_H
#define FRAME_DIMENSIONS_H
#include <stdint.h>

/* The caller supplies dim_acquire/dim_release. Copy dimensions by value so a
 * wrapper keeps its own snapshot even after the buffer is reused or evicted. */
struct frame_dims { uint32_t w, h, disp_h; };
struct dim_entry { void *key; struct frame_dims dims; };
#define MAX_MFT_DIMS 64
#define MAX_BUF_DIMS 512
static struct dim_entry mft_dims[MAX_MFT_DIMS], buf_dims[MAX_BUF_DIMS];
static unsigned mft_next, buf_next;

static struct dim_entry *find_dims(struct dim_entry *table, unsigned count, void *key)
{
    if (key)
        for (unsigned i = 0; i < count; ++i)
            if (table[i].key == key) return &table[i];
    return NULL;
}

static struct frame_dims read_dims(struct dim_entry *table, unsigned count, void *key)
{
    struct frame_dims result = {0};
    dim_acquire();
    struct dim_entry *entry = find_dims(table, count, key);
    if (entry) result = entry->dims;
    dim_release();
    return result;
}

static void set_mft_dims(void *key, uint32_t w, uint32_t h)
{
    if (!key) return;
    dim_acquire();
    struct dim_entry *entry = find_dims(mft_dims, MAX_MFT_DIMS, key);
    uint32_t visible = h;
    if (entry && entry->dims.w == w && entry->dims.disp_h &&
        entry->dims.disp_h < h && h % 16 == 0 && h - entry->dims.disp_h < 16)
        visible = entry->dims.disp_h; /* e.g. 1080 padded to 1088 */
    if (!entry) entry = &mft_dims[mft_next++ % MAX_MFT_DIMS];
    *entry = (struct dim_entry){key, {w, h, visible}};
    dim_release();
}

static void set_buf_dims(void *key, struct frame_dims dims)
{
    if (!key) return;
    dim_acquire();
    struct dim_entry *entry = find_dims(buf_dims, MAX_BUF_DIMS, key);
    /* An unknown decoder must invalidate an old tag on a recycled buffer. */
    if (!entry && dims.w && dims.h) entry = &buf_dims[buf_next++ % MAX_BUF_DIMS];
    if (entry) *entry = (struct dim_entry){key, dims};
    dim_release();
}

/* Never infer geometry from capacity or the last active decoder. Allow a
 * decoder to report padded height when the allocation holds only visible rows. */
static int fit_frame(struct frame_dims *d, uint32_t capacity)
{
    if (!d->w || !d->h || !d->disp_h || d->disp_h > d->h ||
        ((d->w | d->h | d->disp_h) & 1)) return 0;
    uint64_t max_pixels = (uint64_t)capacity * 2 / 3;
    if ((uint64_t)d->w * d->disp_h > max_pixels) return 0;
    if ((uint64_t)d->w * d->h > max_pixels) d->h = d->disp_h;
    return 1;
}
#endif
