/* nitro/os_cache.h: the data cache.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NITRO_OS_CACHE_H_
#define NITRO_OS_CACHE_H_

#ifdef __cplusplus
extern "C" {
#endif

void DC_InvalidateRange(void *start, unsigned int size);
void DC_StoreRange(const void *start, unsigned int size);
void DC_FlushRange(const void *start, unsigned int size);
void DC_WaitWriteBufferEmpty(void);

#ifdef __cplusplus
}
#endif

#endif
