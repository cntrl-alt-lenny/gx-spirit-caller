typedef struct Entry {
    int unk0;
    int next;
    int unk8;
    int locked;
    int requirement;
    int unk14;
    int unk18;
} Entry;
typedef struct Resource {
    int unk0;
    unsigned int count;
    int unk8;
    Entry entries[1];
} Resource;
typedef struct State {
    char pad0[0x62];
    unsigned short level;
} State;

extern int data_020c3f48[];
extern unsigned char data_02104f4c[];
extern unsigned int data_021067f4[];
extern State data_0210593c;

extern Resource *func_02006c0c(int, int, int);
extern void Copy32(void *src, void *dst, int size);
extern void Task_Invoke(void *p);

void func_0200a7a4(int *out)
{
    unsigned char *save = data_02104f4c;
    Resource *resource;
    int i;
    Entry *entry;
    int ready;
    int level;
    int id;
    int bit;
    int word;

    resource = func_02006c0c(data_020c3f48[1], 4, 0);
    Copy32(data_021067f4, out, 8);
    entry = resource->entries + 1;
    for (i = 1; i <= resource->count; i++) {
        id = (unsigned short)entry->requirement;
        level = (unsigned short)(entry->requirement >> 16);
        ready = 0;
        word = id >> 5;
        bit = 1 << (id & 31);
        if (entry->locked == 0) {
            if (((int *)(save + 0x18a8))[word] & bit) {
                entry++;
                continue;
            }
            /* out[word] as a byte offset: the indexed form does not match. */
            if (*(int *)((char *)out + word * 4) & bit) {
                entry++;
                continue;
            }
            switch (level) {
            case 0: ready = 1; break;
            default: if (data_0210593c.level >= level + 1) ready = 1; break;
            }
            if (ready == 1) *(int *)((char *)out + word * 4) |= bit;
        }
        entry++;
    }
    Task_Invoke(resource);
}
