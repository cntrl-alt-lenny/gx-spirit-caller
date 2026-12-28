struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int a0, int r1, int r2, int r3);
extern char *GameText_Get(int id);
extern void Ov016_OpenDialog(void *a, int b, char *c);
extern struct StateA { char pad[152]; unsigned short flags; } gOv016_Menu;
extern char gOv016_Dialog[];
extern struct StateB { char pad[476]; int position, x, unused, y, unused2, active; } gOv016_FriendInfo;
extern struct StateC { char pad[216]; unsigned short active; } data_ov016_021bb264;
int Ov016_DoRosterAction(int *p, int state) {
    unsigned int field;
    switch (state) {
    case 0:
        field = (*(volatile unsigned int *)0x04001000 & 0x1f00) >> 8;
        *(volatile unsigned int *)0x04001000 = (*(volatile unsigned int *)0x04001000 & ~0x1f00) | ((field & ~0x10) << 8);
        Sound_PlayEffect(0x42, -1, 0, 1);
        p[0] = 2;
        gOv016_FriendInfo.active = 1;
        break;
    case 1:
        gOv016_Menu.flags |= 2;
        Ov016_OpenDialog(gOv016_Dialog, 0x12, GameText_Get(0x6b4));
        Sound_PlayEffect(0x43, -1, 0, 1);
        break;
    case 2:
        gOv016_FriendInfo.position = p[3] + p[4];
        data_ov016_021bb264.active = 1;
        gOv016_FriendInfo.x = -128;
        gOv016_FriendInfo.y = -184;
        break;
    }
    return 0;
}



