#ifndef GAME_BUDDY_EVENTS_H_
#define GAME_BUDDY_EVENTS_H_

typedef struct {
    int profileId;
    int date;
    int index;              /* for Gp_GetBuddyStatus */
} GpStatusReply;

typedef struct {
    int profileId;
    int date;
    char reason[0x404];     /* GP_REASON_SIZE and the padding */
} GpRequestReply;

#endif /* GAME_BUDDY_EVENTS_H_ */
