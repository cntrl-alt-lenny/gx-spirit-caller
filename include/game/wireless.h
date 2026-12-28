/* game/wireless.h: what Wh_GetErrorName.c (the wireless helper, "WH") and Wireless_OnSent.c (the
 * packets on top of it) share. The WH_ names are the ones that the game prints. */
#ifndef GAME_WIRELESS_H_
#define GAME_WIRELESS_H_

/* Wh_GetState: the states, in the order of the table of their names. */
enum {
    WH_SYSSTATE_STOP,
    WH_SYSSTATE_IDLE,
    WH_SYSSTATE_SCANNING,
    WH_SYSSTATE_BUSY,
    WH_SYSSTATE_CONNECTED,
    WH_SYSSTATE_DATASHARING,
    WH_SYSSTATE_KEYSHARING,
    WH_SYSSTATE_MEASURECHANNEL,
    WH_SYSSTATE_CONNECT_FAIL,
    WH_SYSSTATE_ERROR,
    WH_SYSSTATE_FATAL
};

/* Wh_GetRole: the role chosen for a connection. A parent and a child role for each way to exchange
 * data: packets, key sharing, data sharing. */
enum {
    ROLE_PACKET_PARENT,
    ROLE_PACKET_CHILD,
    ROLE_KEY_PARENT,
    ROLE_KEY_CHILD,
    ROLE_DATA_PARENT,
    ROLE_DATA_CHILD
};

#endif /* GAME_WIRELESS_H_ */
