struct F02202240_Self {
    unsigned short f0;
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};

struct F02202240_Ent {
    unsigned int v : 13;
    unsigned int rest : 19;
};

extern unsigned char data_ov002_022cf08c[];
extern unsigned char data_ov002_022cf0a0[];
extern int func_0202b824(int id);

int func_ov002_02202150(struct F02202240_Self *self) {
    unsigned int i = 0;
    if (i < *(unsigned int *)(data_ov002_022cf0a0 + ((1 - self->bit0) & 1) * 0x868)) {
        do {
            struct F02202240_Ent *e = (struct F02202240_Ent *)(data_ov002_022cf08c + ((1 - self->bit0) & 1) * 0x868 + 0x418);
            if (func_0202b824((unsigned short)e[i].v) == 0x16) {
                return 1;
            }
            i++;
        } while (i < *(unsigned int *)(data_ov002_022cf08c + ((1 - self->bit0) & 1) * 0x868 + 0x14));
    }
    return 0;
}
