#ifndef GAME_CARD_KINDS_H_
#define GAME_CARD_KINDS_H_

/* Card_GetKind. 10 to 12 are three more kinds of effect monster, each with a frame of its own; what
 * 15 is, no function tells. */
enum {
    CARD_KIND_NORMAL, CARD_KIND_EFFECT, CARD_KIND_FUSION, CARD_KIND_FUSION_EFFECT,
    CARD_KIND_RITUAL, CARD_KIND_RITUAL_EFFECT, CARD_KIND_TOON, CARD_KIND_SPIRIT, CARD_KIND_UNION,
    CARD_KIND_TOKEN, CARD_KIND_SPELL = 13, CARD_KIND_TRAP
};

/* Card_GetFrame. ov006_core.h has the same names. */
enum { FRAME_NORMAL, FRAME_EFFECT, FRAME_RITUAL, FRAME_FUSION, FRAME_SPELL = 7, FRAME_TRAP };

#endif /* GAME_CARD_KINDS_H_ */
