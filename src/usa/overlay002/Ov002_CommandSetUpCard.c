#include "../game/ov002_command.h"

extern int Card_IsSpecialSummonOnly(int card);
extern int Ov002_GetPileCount(int player, int area);
extern int Ov002_TakeNextCardIndex(int player);
extern void Ov002_InitMonsterSlot(int player, int slot, const Ov002CardWord *card, int value,
        int active);
extern void Ov002_InitSpellOrTrapSlot(int player, int slot, const Ov002CardWord *card, int faceUp);
extern void Ov002_PutOnTopOfDeck(int player, const Ov002CardWord *card);
extern void Ov002_AddToExtraDeck(int player, const Ov002CardWord *card);
extern void Ov002_AddToGrave(const Ov002CardWord *card);
extern void Ov002_AddToRemoved(const Ov002CardWord *card, int value);
extern void *Ov002_GetCardWord(int player, int area, int index);
extern int Ov002_GetRawCardIdAt(int player, int area, int index);
extern int Ov002_StartScreenCommand(int command, ...);

void Ov002_CommandSetUpCard(void) {
    int player, area, offset, cardId, flags, copy;
    Ov002CardLocation packed;

    Ov002CardWord *p;
    player = COMMAND_PLAYER;
    area = COMMAND.a & 0xff;
    offset = (COMMAND.a >> 8) & 0xff;
    flags = COMMAND.c;
    cardId = COMMAND.b;
    if (area + offset <= FIELD_SLOT) {
        area += offset;
        offset = 0;
    }
    packed.player = (unsigned short)player;
    packed.area = (unsigned short)area;
    packed.index = (unsigned short)offset;
    packed.faceUp = (unsigned short)(flags % 10);
    packed.battlePosition = (unsigned short)(flags / 10);
    if ((area >= EXTRA_DECK ? Ov002_GetPileCount(player, area)
                            : Ov002_GetRawCardIdAt(player, area, offset)) != 0) {
        ((Ov002CardWord *)Ov002_GetCardWord(player, area, offset))->id = cardId;
        p = Ov002_GetCardWord(player, area, offset);
        copy = ((Ov002CardWord *)Ov002_GetCardWord(player, area, offset))->index * 2 + p->player;
        DUEL.records[copy].id = (unsigned short)cardId;
    } else {
        Ov002CardWord slot = {0};
        slot.id = cardId;
        slot.player = player;
        slot.marked = Card_IsSpecialSummonOnly(cardId);
        slot.index = Ov002_TakeNextCardIndex(player);
        copy = slot.index * 2 + slot.player;
        DUEL.records[copy].id = (unsigned short)cardId;
        if (area < 5) {
            Ov002_InitMonsterSlot(player, area, &slot, packed.battlePosition, packed.faceUp);
            SLOT(player, area).flags &= ~SLOT_POSITION_CHANGE_BLOCKED;
            if (Card_IsSpecialSummonOnly(cardId)) {
                SLOT(player, area).flags |= 0x10;
            }
        } else if (area <= FIELD_SLOT) {
            Ov002_InitSpellOrTrapSlot(player, area, &slot, packed.faceUp);
            SLOT(player, area).flags &= ~SLOT_SET_THIS_TURN;
        } else {
            slot.marked = 0;
            switch (area) {
            case EXTRA_DECK:
                Ov002_AddToExtraDeck(player, &slot);
                break;
            case DECK:
                Ov002_PutOnTopOfDeck(player, &slot);
                break;
            case GRAVE:
                Ov002_AddToGrave(&slot);
                break;
            case REMOVED:
                Ov002_AddToRemoved(&slot, 0);
                break;
            }
        }
    }
    Ov002_StartScreenCommand(0x1b, *(unsigned short *)&packed, cardId, copy);
    COMMAND_QUEUE.active = 0;
}
