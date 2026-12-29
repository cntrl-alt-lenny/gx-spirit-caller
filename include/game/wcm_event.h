#ifndef GAME_WCM_EVENT_H_
#define GAME_WCM_EVENT_H_

typedef struct {
    short type, result;
    union {
        int payload;
        struct WcmBssDesc *accessPoint;
    };
    int detail;
    int line;
} WcmNotification;

#endif /* GAME_WCM_EVENT_H_ */
