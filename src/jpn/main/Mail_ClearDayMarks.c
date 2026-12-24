/* Mail_ClearDayMarks — counted scan over 0x50 entries, stride 6, clear a flag bit.
   ldrh + (h<<24>>24) test => :8 unsigned bitfield in a u16 unit (shift pair, not 'and').
   f4 &= ~1 on a plain u16 => ldrh; bic #1; strh. */

extern unsigned short data_02106730;

struct Ent {
    unsigned short act : 8;   /* 0x0 low byte (lsl#24; lsr#24) */
    unsigned short      : 8;
    unsigned short _pad;      /* 0x2 */
    unsigned short f4;        /* 0x4 */
};

void Mail_ClearDayMarks(void)
{
    struct Ent *e = (struct Ent *)&data_02106730;
    int i = 0;
    do {
        if (e->act)
            e->f4 &= ~1;
        i++;
        e++;
    } while (i < 0x50);
}
