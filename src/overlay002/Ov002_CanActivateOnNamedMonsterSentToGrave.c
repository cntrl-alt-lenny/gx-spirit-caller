/* Ov002_CanActivateOnNamedMonsterSentToGrave: ability-gated slot lookup. self->f4 bits[6:14] is
 * an ability id passed to Ov002_GoesToGrave; self->f2 bits[6:11] must be
 * type 0x16 or 0x1b. self->f_14 is a packed F14Word validated
 * against self->f2's player bit plus 4 more field checks, then its
 * slot_id (bits 0-8) indexes the duel's records for a 13-bit node id
 * passed to Card_HasSameName.
 *
 * Bit positions re-derived directly from the lsl/lsr shift amounts in
 * the .s (not copied from the campaign dossier's prose, which had two
 * off-by-N errors: ability is bits 6-14 not 9-15, slot_idx is bits
 * 10-13 not 12-15).
 */
#include "game/ov002_duel.h"

typedef struct {
    unsigned short player : 1;  /* bit 0 */
    unsigned short pad1_5 : 5;  /* bits 1-5 */
    unsigned short type   : 6;  /* bits 6-11 */
    unsigned short pad12  : 4;  /* bits 12-15 */
} F2Word;

typedef struct {
    unsigned short pad0    : 6;  /* bits 0-5 */
    unsigned short ability : 9;  /* bits 6-14 */
    unsigned short pad15   : 1;  /* bit 15 */
} F4Word;

typedef struct {
    unsigned int slot_id   : 9;  /* bits 0-8 */
    unsigned int player    : 1;  /* bit 9 */
    unsigned int slot_idx  : 4;  /* bits 10-13 */
    unsigned int pad14     : 1;  /* bit 14 */
    unsigned int live_flag : 1;  /* bit 15 */
    unsigned int pad16_18  : 3;  /* bits 16-18 */
    unsigned int sub_type  : 4;  /* bits 19-22 */
    unsigned int occ_flag  : 1;  /* bit 23 */
    unsigned int pad24_31  : 8;  /* bits 24-31 */
} F14Word;

typedef struct {
    char    pad0[2];
    F2Word  f2;    /* +0x2 */
    F4Word  f4;    /* +0x4 */
    char    pad6[0x14 - 6];
    F14Word f14;   /* +0x14 */
} Self02206da0;

extern int Ov002_GoesToGrave(int ability);
extern int Card_HasSameName(int first, int second);

int Ov002_CanActivateOnNamedMonsterSentToGrave(Self02206da0 *self)
{
    if (!Ov002_GoesToGrave(self->f4.ability)) {
        return 0;
    }

    if (self->f2.type != 0x16 && self->f2.type != 0x1b) {
        goto fail;
    }

    if (self->f14.player != self->f2.player) {
        goto fail;
    }
    if (self->f14.slot_idx > 4) {
        goto fail;
    }
    if (self->f14.occ_flag != 0) {
        goto fail;
    }
    if (self->f14.live_flag == 0) {
        goto fail;
    }
    if (self->f14.sub_type != 0xe) {
        goto fail;
    }

    {
        Ov002CardRecord *node = &data_ov002_022cf16c.records[self->f14.slot_id];
        return Card_HasSameName(node->id, 0x1691);
    }

fail:
    return 0;
}
