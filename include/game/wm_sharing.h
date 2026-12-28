#ifndef GAME_WM_SHARING_H
#define GAME_WM_SHARING_H

/* Data sharing: every console gives a few bytes, the parent joins them to a set and sends it to
 * all. Four sets take turns. */
#define WM_SHARED_SET_COUNT 4
#define WM_NEXT_SHARED_SET(index) (((index) + 1) & (WM_SHARED_SET_COUNT - 1))
#define WM_NO_SEQUENCE 0xffff

/* WmDataSharing.status. */
enum {
    WM_SHARING_ENDED = 0,
    WM_SHARING_RUNNING = 1,
    WM_SHARING_SEND_AGAIN = 4,  /* the library's queue was full */
    WM_SHARING_FAILED = 5
};

typedef struct WmSharedSet {
    unsigned short aids;        /* 0x0: whose data is missing; once it is sent: who shares */
    unsigned short receivedAids; /* 0x2 */
    unsigned char data[0x1fc];  /* 0x4: `stride` bytes for each console that shares */
} WmSharedSet;                  /* 0x200 bytes */

typedef struct WmDataSharing {
    WmSharedSet sets[WM_SHARED_SET_COUNT];
    unsigned short sequences[WM_SHARED_SET_COUNT]; /* 0x800: number of the packet with each set */
    unsigned short fillIndex;   /* 0x808: the set that received data goes to */
    unsigned short sentIndex;   /* 0x80a: parent: the next set to be reported as sent; child: the
                                 * set whose memory holds what it sends next */
    unsigned short readIndex;   /* 0x80c: the next set for the caller */
    unsigned short aids;        /* 0x80e: who shares */
    unsigned short stride;      /* 0x810: bytes from each console */
    unsigned short count;       /* 0x812: consoles in aids */
    unsigned short setSize;     /* 0x814: to send, with the 4 bytes before the data */
    unsigned short port;        /* 0x816 */
    unsigned short isDouble;    /* 0x818: two sets are being filled at the same time */
    unsigned short readSequence; /* 0x81a: of the set the caller got last */
    unsigned short status;      /* 0x81c: WM_SHARING_... */
    unsigned short unk81e;
} WmDataSharing;                /* 0x820 bytes, cleared in WM_StartDataSharing */

#endif
