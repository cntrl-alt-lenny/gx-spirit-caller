extern char gKeys[];
extern char gOv004_Scene[];
extern void Touch_GetPoint(int *, int *);
extern unsigned int Touch_IsReleased(void);
extern void *Touch_IsHeldRaw(void);
struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int, int, int, int);

typedef struct { int state, hover, choice, height, y, timer, mode; } Dialog;
int Ov004_UpdateDialog(Dialog *p) {
    int top = (192 - p->height) / 2 - 8;
    int travel = p->height + (192 - p->height) / 2 - 8;
    unsigned short keys = *(unsigned short *)(gKeys + 0x54);
    int x, y;
    switch (p->state) {
    case 1:
        p->timer++;
        *(volatile unsigned int *)0x04001010 = ((p->height - travel * p->timer / 8) << 16) & 0x01ff0000;
        *(volatile unsigned int *)0x04001014 = ((p->height - travel * p->timer / 8) << 16) & 0x01ff0000;
        if (p->timer >= 8) p->state = 2;
        break;
    case 2:
        if ((p->mode & 15) <= 1) break;
        if (keys) {
            if ((p->mode & 15) == 3) {
                if (keys & 2) {
                    if (*(int *)(gOv004_Scene + 0x44) == 0) Sound_PlayEffect(67, -1, 0, 1);
                    p->state = 3;
                }
            } else if (keys & 1) {
                if (*(int *)(gOv004_Scene + 0x44) == 0) Sound_PlayEffect(58, -1, 0, 1);
                p->state = 3;
            } else if ((p->mode & 15) != 2) {
                if (keys & 2) {
                    if (*(int *)(gOv004_Scene + 0x44) == 0) Sound_PlayEffect(67, -1, 0, 1);
                    p->choice = 1;
                    p->state = 3;
                } else if (keys & 48) {
                    Sound_PlayEffect(56, -1, 0, 1);
                    p->choice = 1 - p->choice;
                }
            }
        } else if (Touch_IsHeldRaw() || Touch_IsReleased()) {
            if ((unsigned int)((p->mode & 15) - 2) <= 1) {
                int bottom = p->y + top + 5;
                Touch_GetPoint(&x, &y);
                if (x >= 104 && y >= bottom && x < 152 && y < bottom + 18) {
                    p->hover = 1;
                    p->choice = 0;
                } else p->hover = 0;
            } else {
                int bottom = p->y + top + 5;
                Touch_GetPoint(&x, &y);
                if (x >= 48 && y >= bottom && x < 96 && y < bottom + 18) {
                    p->hover = 1;
                    p->choice = 0;
                } else if (x >= 160 && y >= bottom && x < 208 && y < bottom + 18) {
                    p->hover = 1;
                    p->choice = 1;
                } else p->hover = 0;
            }
            if (Touch_IsReleased() && p->hover) {
                if (*(int *)(gOv004_Scene + 0x44) == 0) Sound_PlayEffect(58, -1, 0, 1);
                p->state = 3;
            }
        } else p->hover = 0;
        break;
    case 3:
        p->timer--;
        *(volatile unsigned int *)0x04001010 = ((p->height - travel * p->timer / 8) << 16) & 0x01ff0000;
        *(volatile unsigned int *)0x04001014 = ((p->height - travel * p->timer / 8) << 16) & 0x01ff0000;
        if (p->timer <= 0) { p->state = 0; return 1; }
        break;
    }
    return 0;
}

