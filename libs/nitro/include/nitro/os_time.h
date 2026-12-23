/* nitro/os_time.h: time.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NITRO_OS_TIME_H_
#define NITRO_OS_TIME_H_

#ifdef __cplusplus
extern "C" {
#endif

/* 64 bits: the overflow count above the 16 bits of hardware timer 0. */
unsigned long long OS_GetTick(void);
void OS_SpinWait(unsigned int cycles);
void OS_InitTick(void);

#ifdef __cplusplus
}
#endif

#endif
