/* game/dwc_errors.h: kinds of errors of the online library, for Dwc_SetError and DwcMatch_Fail. */
#ifndef GAME_DWC_ERRORS_H_
#define GAME_DWC_ERRORS_H_

enum {
    DWC_ERROR_LOGIN = 2,            /* (guess) */
    DWC_ERROR_NETWORK = 6,          /* (guess) */
    DWC_ERROR_FATAL = 9,            /* no later error replaces it */
    DWC_ERROR_NOT_HOSTING = 11,     /* the friend to join is not waiting for players */
    DWC_ERROR_HOST_DONE = 12,       /* follows the command DWC_CMD_HOST_DONE */
    DWC_ERROR_HOST_FULL = 13
};

/* Detail numbers that go with them. */
enum {
    DWC_DETAIL_NO_MEMORY = -80001, /* for a key or a filter of the search */
    DWC_DETAIL_HOST_LOST = -80430  /* a player who joins cannot reach the host */
};

#endif /* GAME_DWC_ERRORS_H_ */
