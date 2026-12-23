/* nitro/cps_soc.h: sockets of the Wi-Fi library.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NITRO_CPS_SOC_H_
#define NITRO_CPS_SOC_H_

#ifdef __cplusplus
extern "C" {
#endif

void CPS_SocUse(void);
void CPS_SocRelease(void);
void CPS_SocUnRegister(void);
void CPS_SocDatagramMode(void);
void CPS_SocConsume(int size);

#ifdef __cplusplus
}
#endif

#endif
