/* SPDX-License-Identifier: GPL-3.0-or-later
 * cc -std=c11 tests/frame-dimensions.c -o /tmp/test-dims && /tmp/test-dims */
#include <assert.h>
#include <stddef.h>
static int held;
static void dim_acquire(void) { assert(!held); held = 1; }
static void dim_release(void) { assert(held); held = 0; }
#include "../source/frame-dimensions.h"
#define decoder(k) read_dims(mft_dims, MAX_MFT_DIMS, (k))
#define buffer(k) read_dims(buf_dims, MAX_BUF_DIMS, (k))
int main(void)
{
    int a,b,keys[MAX_BUF_DIMS+1],streams[MAX_MFT_DIMS];
    set_mft_dims(&a,1920,1080);
    set_mft_dims(&a,1920,1088);
    set_mft_dims(&b,2560,1440);
    struct frame_dims small = decoder(&a), big = decoder(&b);
    assert(small.h == 1088 && small.disp_h == 1080);
    assert(big.w == 2560 && big.disp_h == 1440);
    set_buf_dims(keys,small);
    struct frame_dims wrapped = buffer(keys);
    for (unsigned i=1;i<=MAX_BUF_DIMS;i++) {
        set_buf_dims(keys+i,big);
        if (i == 256) assert(buffer(keys).w == 1920);
    }
    assert(!buffer(keys).w && wrapped.w == 1920 && wrapped.disp_h == 1080);
    assert(fit_frame(&wrapped,3110400) && wrapped.h == 1080);
    assert(!fit_frame(&big,3133440));
    assert(fit_frame(&big,5529600));
    set_mft_dims(&a,1328,608);
    set_buf_dims(keys+1,decoder(&a));
    assert(buffer(keys+1).w == 1328);
    for (unsigned i=0;i<MAX_MFT_DIMS;i++) set_mft_dims(streams+i,2560,1440);
    assert(!decoder(&a).w);
    set_buf_dims(keys+1,decoder(&a));
    assert(!buffer(keys+1).w);
    assert(!held);
}
