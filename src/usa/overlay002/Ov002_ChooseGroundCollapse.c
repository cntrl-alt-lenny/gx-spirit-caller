/* Ov002_ChooseGroundCollapse: jump-table dispatch on data_ov002_022ce1a8.field_5b8
 * (0 falls through into 2; 1,3 share a body; default returns 1).
 */
#include "../game/ov002_duel.h"

typedef struct {
    unsigned char _pad_000[0x5b8];
    int field_5b8;
} data_ce288_02242450_t;

typedef struct {
    unsigned short field_00;
    unsigned short field_02;
} arg_02242450_t;

extern data_ce288_02242450_t data_ov002_022ce1a8;

#define BIT0(x) (((unsigned)((x) << 31)) >> 31)

extern void Ov002_FormatDialogNumber(void *destination, int format, int value);
extern void Ov002_ShowPrompt(int player, void *text);
extern int Ov002_FitsFreeZoneExceptLast(void *p, int a, int b);
extern void Ov002_StartKind10SlotSelection(int player, int selectionCard, void *filter);
extern int  Ov002_IsTargetPicked(void);
extern void func_ov002_021d8680(int player, int area);
extern void Ov002_AppendEffectChoice(void *self, int val);

int Ov002_ChooseGroundCollapse(arg_02242450_t *p) {
    char local_buf[0x100];

    switch (data_ov002_022ce1a8.field_5b8) {
    case 0:
        Ov002_FormatDialogNumber(local_buf, 0x9b, 2);
        Ov002_ShowPrompt(BIT0(p->field_02), local_buf);
        /* fall through */
    case 2:
        Ov002_StartKind10SlotSelection(BIT0(p->field_02), p->field_00, Ov002_FitsFreeZoneExceptLast);
        data_ov002_022ce1a8.field_5b8++;
        return 0;

    case 1:
    case 3:
        if (Ov002_IsTargetPicked() == 0) {
            goto L_ec;
        }
        {
            int d70 = data_ov002_022cf08c.selectedPlayer;
            int sum = data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex;
            unsigned short packed;
            unsigned char d70_byte, sum_byte;

            func_ov002_021d8680(d70, sum);

            d70_byte = (unsigned char)d70;
            sum_byte = (unsigned char)sum;
            packed = d70_byte | (sum_byte << 8);
            Ov002_AppendEffectChoice(p, packed);
        }
        data_ov002_022ce1a8.field_5b8++;
        return 0;

L_ec:
        data_ov002_022ce1a8.field_5b8--;
        return 0;

    default:
        return 1;
    }
}
