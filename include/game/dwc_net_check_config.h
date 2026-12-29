#ifndef GAME_DWC_NET_CHECK_CONFIG_H_
#define GAME_DWC_NET_CHECK_CONFIG_H_

/* `name` is a text such as "ALLOC url"; DwcHttp passes 0 as `size` when it frees. */
typedef void *(*DwcHttpAllocFunc)(const char *name, int size);
typedef void (*DwcHttpFreeFunc)(const char *name, void *block, int size);

/* What DwcNetCheck_StartCheck is given. */
typedef struct DwcNetCheckConfig {
    DwcHttpAllocFunc alloc; /* 0x00 */
    DwcHttpFreeFunc free;   /* 0x04 */
    int unk8;
} DwcNetCheckConfig; /* 0x0c */

#endif
