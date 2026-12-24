typedef unsigned short u16;
typedef unsigned int u32;
struct Node {
    u16 id;
    u16 owner:1;
    u16 slot:5;
    u16 category:6;
    u16 mode:2;
    u16 rest:2;
    int fields[5];
};
extern struct { char pad[0xd28]; u32 idx; } data_ov002_022d016c;
extern const unsigned int data_ov002_022c834c[2];
extern int Ov002_SlotHasEffect(int arg0, int arg1, int arg2);
extern int func_ov002_022576d8(struct Node *arg0);
extern void Ov002_QueueShowCardEffect(int arg0, int arg1);
extern unsigned int func_ov002_021de41c(int a, int b, int c);
int func_ov002_022643e8(int a) {
    while (data_ov002_022d016c.idx < 2) {
        int id = data_ov002_022c834c[data_ov002_022d016c.idx];
        if (Ov002_SlotHasEffect(a, 11, id)) {
            struct Node s = {0};
            int result;
            s.id = (u16)id;
            s.owner = (u16)a;
            s.mode = 0;
            result = func_ov002_022576d8(&s);
            if (result) {
                Ov002_QueueShowCardEffect(a, s.id);
                func_ov002_021de41c(a, s.id, result);
                data_ov002_022d016c.idx++;
                return 0;
            }
        }
        data_ov002_022d016c.idx++;
    }
    return 1;
}
