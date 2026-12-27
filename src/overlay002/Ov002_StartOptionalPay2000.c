typedef unsigned short u16;
struct Self {
    u16 id;
    u16 side:1;
    u16 pad1:13;
    u16 flip:1;
    u16 pad2:1;
    u16 pad3:6;
    u16 index:9;
    u16 pad6[3];
    u16 result;
};
extern struct { char pad[0x5b4]; int state; } data_ov002_022ce288;
extern char data_ov002_022cf16c[];
extern int data_ov002_022cd744[];
extern char data_ov002_022d016c[];
extern int Ov002_AiAnswerEffectPrompt(struct Self *effect);
extern int Ov002_AskYesNoAboutCard(int question, int copy);
extern void Ov002_QueueLoseLifePointsAsCost(int player, int amount);
int Ov002_StartOptionalPay2000(struct Self *self) {
    int player = self->side ^ self->flip;
    switch (data_ov002_022ce288.state) {
    case 0:
        if (*(int *)(data_ov002_022cf16c + (player & 1) * 0x868) <= 2000) return 1;
        if (data_ov002_022cd744[player] == 1) {
            *(int *)(data_ov002_022d016c + 0xd44) = Ov002_AiAnswerEffectPrompt(self);
        } else {
            Ov002_AskYesNoAboutCard(250, self->index);
        }
        ++data_ov002_022ce288.state;
        return 0;
    case 1:
        if (*(int *)(data_ov002_022d016c + 0xd44) != 0) {
            Ov002_QueueLoseLifePointsAsCost(player, 2000);
        }
        self->result = *(int *)(data_ov002_022d016c + 0xd44);
        return 1;
    }
    return 1;
}

