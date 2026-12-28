#ifndef GAME_DWC_RECORD_H_
#define GAME_DWC_RECORD_H_

/* A friend or a login ID: 12 bytes that hold one of three things. */
typedef struct DwcRecord {
    unsigned int flags;             /* bits 11 and 12: DWC_RECORD_...; below: top of the user ID */
    unsigned int low;               /* user ID, friend key (low half) or profile ID */
    unsigned int high;              /* player ID or friend key (high half) */
} DwcRecord;

#endif
