#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"

extern unsigned char gOv002_DialogLineBreak[];
typedef union {
    unsigned int raw;
    struct {
        unsigned int p0 : 9;
        unsigned int b9 : 1;
        unsigned int p1 : 5;
        unsigned int b15 : 1;
        unsigned int b16 : 1;
        unsigned int p2 : 4;
        unsigned int b21 : 1;
        unsigned int p3 : 10;
    } b;
    struct {
        unsigned int p0 : 19;
        unsigned int kind : 4;
        unsigned int p1 : 9;
    } k;
} Packed;
extern void Ov002_CopyDialogText(char *destination, unsigned int text);
extern void Ov002_AppendDialogText(char *destination, unsigned int text);

/* The first event supplies the text for the entire group. */
void Ov002_FormatEventReplyPrompt(char *prompt) {
    int message = 0;
    int event;

    Packed details;
    *(unsigned short *)prompt = 0;
    if (EFFECTS.eventCount != 0) {
        event = EFFECTS.events[0];
        details.raw = EFFECTS.details[0];
        switch (event) {
        case EVENT_DRAW:
            Ov002_CopyDialogText(prompt, 0x3e);
            break;
        case EVENT_STANDBY:
            Ov002_CopyDialogText(prompt, 0x3f);
            break;
        case EVENT_TO_BATTLE:
        case EVENT_TO_END:
            Ov002_CopyDialogText(prompt, 0x40);
            break;
        case EVENT_END_BATTLE:
            if (TURN.turnPlayer != DUEL_INFO.localPlayer) {
                Ov002_CopyDialogText(prompt, 0x110);
            }
            break;
        case EVENT_END_PHASE:
            if (TURN.turnPlayer != DUEL_INFO.localPlayer) {
                Ov002_CopyDialogText(prompt, 0xfb);
            } else {
                Ov002_CopyDialogText(prompt, 0x43);
            }
            break;
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 31:
        case 32:
        case 33: {
            Packed *selection = &details;
            switch (event) {
            case 6:
                message = 0xfc;
                break;
            case 7:
                message = 0xfe;
                break;
            case 8:
                message = 0x100;
                break;
            case 9:
                message = 0xaf;
                break;
            case 10:
                message = 0x9f;
                break;
            case 31:
                message = 0xa9;
                break;
            case 32:
                message = 0xab;
                break;
            case 33:
                message = 0xad;
                break;
            }
            Ov002_CopyDialogText(prompt, message + ((DUEL_INFO.localPlayer ^ 1) ==
                                                           (selection->b.b9 ^ selection->b.b16)));
            break;
        }
        case EVENT_ATTACK:
            if (details.raw != 0) {
                Ov002_CopyDialogText(prompt, 0xb6 + (BATTLE.player == (DUEL_INFO.localPlayer ^ 1)));
            } else {
                Ov002_CopyDialogText(prompt, 0x9a);
            }
            break;
        case EVENT_REPLY:
            Ov002_CopyDialogText(prompt, 0xb5);
            break;
        case EVENT_BEFORE_CALCULATION:
            Ov002_CopyDialogText(prompt, 0xb1);
            break;
        case EVENT_CALCULATE_DAMAGE:
            Ov002_CopyDialogText(prompt, 0x10a);
            break;
        case EVENT_BEFORE_DAMAGE:
            Ov002_CopyDialogText(prompt, 0x105);
            break;
        case EVENT_DAMAGE:
            Ov002_CopyDialogText(prompt, 0xb9 + ((DUEL_INFO.localPlayer ^ 1) == details.b.b21));
            break;
        case EVENT_DESTROYED:
            Ov002_CopyDialogText(prompt, 0xb8);
            break;
        case 11:
            Ov002_CopyDialogText(prompt, 0xb2);
            break;
        case 12:
            Ov002_CopyDialogText(prompt, 0xb3);
            break;
        case 16:
            Ov002_CopyDialogText(prompt, 0xbd + ((DUEL_INFO.localPlayer ^ 1) == details.b.b16));
            break;
        case 24:
            Ov002_CopyDialogText(prompt, 0xc4);
            break;
        case 25:
            Ov002_CopyDialogText(prompt, 0xc5 + ((DUEL_INFO.localPlayer ^ 1) == details.b.b9));
            break;
        case 27:
            if (details.b.b15) {
                Ov002_CopyDialogText(prompt, 0x10b);
            } else {
                switch (details.k.kind) {
                case HAND:
                    Ov002_CopyDialogText(prompt, 0xc7);
                    break;
                case GRAVE:
                    Ov002_CopyDialogText(prompt, 0x10c);
                    break;
                }
            }
            break;
        case 28:
            Ov002_CopyDialogText(prompt, 0xc8);
            break;
        case 29:
            Ov002_CopyDialogText(prompt, 0xc9 + ((DUEL_INFO.localPlayer ^ 1) == details.b.b9));
            break;
        case 30:
            Ov002_CopyDialogText(prompt, 0xcb);
            break;
        }
        if (*(unsigned short *)prompt != 0) {
            Ov002_AppendDialogText(prompt, (unsigned int)gOv002_DialogLineBreak);
        }
    }
    Ov002_AppendDialogText(prompt, 0x10d);
}
