#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"

extern int Ov002_AnswerLinkStartEffectRequest(void);
extern int Ov002_AnswerLinkChooseTargetsRequest(void);
extern int Ov002_AnswerLinkReplyRequest(void);
extern int Ov002_AnswerLinkResolveEffectRequest(void);

int Ov002_RunLinkEffectRequests(void) {
    unsigned int flags = LINK_BUFFER.flags;

    if ((flags << 19) >> 31) {
        if (Ov002_AnswerLinkStartEffectRequest() != 0) {
            LINK_BUFFER.flags &= ~LINK_START_REQUESTED;
        }
        return 1;
    }

    if ((flags << 21) >> 31) {
        if (Ov002_AnswerLinkChooseTargetsRequest() != 0) {
            LINK_BUFFER.flags &= ~LINK_CHOICE_REQUESTED;
        }
        return 1;
    }

    if ((flags << 27) >> 31) {
        if (Ov002_AnswerLinkReplyRequest() != 0) {
            LINK_BUFFER.flags &= ~LINK_REPLY_REQUESTED;
        }
        return 1;
    }

    if ((flags << 17) >> 31) {
        if (Ov002_AnswerLinkResolveEffectRequest() != 0) {
            LINK_BUFFER.flags &= ~LINK_RESOLUTION_REQUESTED;
        }
        return 1;
    }

    return 0;
}
