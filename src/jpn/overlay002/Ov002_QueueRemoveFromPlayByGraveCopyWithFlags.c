/* Like Ov002_QueueRemoveFromPlayByGraveCopy, this passes command 0x33 to Ov002_QueueCommand.
 * The third halfword carries arg2 directly. */
typedef unsigned short u16;
typedef unsigned int   u32;

struct Ov002Key { u32 id : 13; u32 b : 1; u32 : 8; u32 a : 8; u32 : 2; };

extern void Ov002_QueueCommand(u16 p0, u16 p1, u16 p2, u16 p3);

void Ov002_QueueRemoveFromPlayByGraveCopyWithFlags(int arg0, void *arg1, int arg2) {
    struct Ov002Key *rec = (struct Ov002Key *)arg1;
    int flag = (arg0 != 0) ? 0x8000 : 0;
    Ov002_QueueCommand((u16)(flag | 0x33), 0xe, (u16)arg2, (u16)(rec->a * 2 + rec->b));
}
