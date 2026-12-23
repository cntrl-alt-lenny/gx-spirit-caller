/* nitro/cps_hash.h: MD5 and SHA-1.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NITRO_CPS_HASH_H_
#define NITRO_CPS_HASH_H_

#ifdef __cplusplus
extern "C" {
#endif

void CPSi_md5_init(void *context);
void CPSi_md5_calc(void *context, const void *data, unsigned int size);
void CPSi_sha1_init(void *context);
void CPSi_sha1_calc(void *context, const void *data, unsigned int size);
/* `digest`: 16 bytes for MD5, 20 for SHA-1. */
void CPSi_md5_result(void *context, void *digest);
void CPSi_sha1_result(void *context, void *digest);

#ifdef __cplusplus
}
#endif

#endif
