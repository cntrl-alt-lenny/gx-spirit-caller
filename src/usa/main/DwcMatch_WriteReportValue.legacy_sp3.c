/* DwcMatch_WriteReportValue: write the value of one key into the report for the server list. */
#include "../game/dwc_session.h"
#include "../game/datagrams.h"

enum {
    KEY_NUM_PLAYERS = 8,    /* "numplayers" */
    KEY_MAX_PLAYERS = 10,   /* "maxplayers" */
    KEY_PROFILE_ID = 50,    /* "dwc_pid" */
    KEY_MATCH_TYPE,         /* "dwc_mtype" */
    KEY_RESERVED_ID,        /* "dwc_mresv" */
    KEY_VERSION,            /* "dwc_mver" */
    KEY_RATING,             /* "dwc_eval" */
    FIRST_GAME_KEY = 100,   /* from here on the keys are the game's own */
    GAME_KEY_COUNT = 154,
    GAME_KEY_SIZE = 12
};

/* The table of the game's own keys: the three members used here, each under its own name. */
extern unsigned char gDwcMatchKeys[];       /* the key, 0: not in use */
extern unsigned char gDwcMatchKeys_IsText[];       /* 1: the value is a text */
extern unsigned char gDwcMatchKeys_Value[];       /* where the value is */

void DwcMatch_WriteReportValue(int key, GsReportBuffer *report, void *user) {
    int offset;

    switch (key) {
    case KEY_NUM_PLAYERS:
        GsReport_AppendInt(report, DWC_MATCH->numPlayers);
        return;
    case KEY_MAX_PLAYERS:
        GsReport_AppendInt(report, DWC_MATCH->maxPlayers);
        return;
    case KEY_PROFILE_ID:
        GsReport_AppendInt(report, DWC_MATCH->profileId);
        return;
    case KEY_MATCH_TYPE:
        GsReport_AppendInt(report, DWC_MATCH->type);
        return;
    case KEY_RESERVED_ID:
        GsReport_AppendInt(report, DWC_MATCH->reservedId);
        return;
    case KEY_VERSION:
        GsReport_AppendInt(report, DWC_MATCH_VERSION);
        return;
    case KEY_RATING:
        GsReport_AppendInt(report, 1);
        return;
    }
    offset = key - FIRST_GAME_KEY;
    if (offset < 0) {
        return;
    }
    if (offset >= GAME_KEY_COUNT) {
        return;
    }
    offset *= GAME_KEY_SIZE;
    if (gDwcMatchKeys[offset] == 0) {
        return;
    }
    if (gDwcMatchKeys_IsText[offset] != 0) {
        GsReport_AppendString(report, *(char **)(gDwcMatchKeys_Value + offset));
    } else {
        GsReport_AppendInt(report, **(int **)(gDwcMatchKeys_Value + offset));
    }
}
