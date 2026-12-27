typedef unsigned short u16;
typedef unsigned int u32;
extern char data_ov002_022cf0c4[], data_ov002_022cf0c6[], data_ov002_022d0570[];
struct Node { u16 val; u16 kind:4; u16 mode:4; u16 pad:8; u16 unused; u16 next; };
struct Card { u32 id:13; u32 half:1; u32 unused:8; u32 level:8; u32 pad:2; u32 rest[4]; };
struct Player { char pad[48]; struct Card cards[11]; char tail[1884]; };
extern struct Player data_ov002_022cf08c[];
struct Info { int a[11]; };
struct Event { u16 id; u16 player:1; u16 slot:5; u16 pad:6; u16 type:2; u16 pad2:2; u16 pad3:6; u16 level:9; u16 pad4:1; u16 rest[7]; u32 tail; };
extern unsigned int Card_GetType(int id);
extern u16 Ov002_FindLinkSourceById(int side,int slot,int sourceId,int requireActive);
extern u16 Ov002_FindActiveLinkSourceByFlag5(int side,int slot,int sourceId,int flag5);
extern int Ov002_GetSlotCardId(int player,int slot);
extern int Ov002_CountActiveCardsOf(int player,int id,int except);
extern void Ov002_ComputeCardStats(int player,int slot,struct Info *ctx);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
extern void Ov002_QueueRemoveSlotEffectByPair(int,int,int,int);
extern void func_ov002_021d6168(int player,int slot);
extern void func_ov002_021d8814(int player,int area,int copy);
extern int Ov002_DestroySlotByCardId(int,int,int,int);
extern void Ov002_QueueSetSlotFlag(int player,int slot,int bit,int enabled);
extern int Ov002_MeetsEquipRules(struct Event *self,int player,int idx);
int Ov002_RecheckSlotLinks(int player,int slot) {
    struct Node *node;
    int hi, id, lo;
    int found, count, other;
    struct Info info;

    int packed;
    char *self;
    int next;
    char *active = data_ov002_022cf0c4 + (player & 1) * 0x868;
    int idx = slot * 20;

    if (*(u16 *)(active + idx) == 0) {
        func_ov002_021d6168(player,slot);
    } else {
    found = Ov002_FindLinkSourceById(player,slot,0x1660,1);
    count = Ov002_CountActiveCardsOf(player,0x14ca,-1);
    other = Ov002_FindActiveLinkSourceByFlag5(player,slot,0x184b,0);
    Ov002_ComputeCardStats(player,slot,&info);
    next = *(u16 *)(data_ov002_022cf0c6 + (player & 1) * 0x868 + idx);
    if (next != 0) {
    self = (char *)data_ov002_022cf08c + (player & 1) * 0x868 + idx;
    do {
        packed = *(u16 *)(data_ov002_022d0570 + next * 8);
        node = (struct Node *)(data_ov002_022d0570 + next * 8);
        next = node->next;
        lo = packed & 0xff;
        hi = (packed >> 8) & 0xff;
        if (node->kind >= 6) {
            id = data_ov002_022cf08c[lo & 1].cards[hi].id;
            if ((node->kind >= 10 || node->mode != 0) && hi >= 5 && Card_GetType(id) != 0x17) {
                if (found != 0xffff && found != packed) {
                    func_ov002_021d8814(lo,hi,data_ov002_022cf08c[lo & 1].cards[hi].half + (data_ov002_022cf08c[lo & 1].cards[hi].level << 1));
                    Ov002_QueueSetSlotFlag(lo,hi,7,1);
                    Ov002_DestroySlotByCardId(lo,hi,(found & 0xff) != lo,0x1660);
                    return 1;
                }
                if (count != 0 && info.a[1] == 15) {
                    func_ov002_021d8814(lo,hi,data_ov002_022cf08c[lo & 1].cards[hi].half + (data_ov002_022cf08c[lo & 1].cards[hi].level << 1));
                    Ov002_QueueSetSlotFlag(lo,hi,7,1);
                    Ov002_DestroySlotByCardId(lo,hi,player != lo,0x14ca);
                    return 1;
                }
                if (other != 0xffff && info.a[1] == 7) {
                    func_ov002_021d8814(lo,hi,data_ov002_022cf08c[lo & 1].cards[hi].half + (data_ov002_022cf08c[lo & 1].cards[hi].level << 1));
                    Ov002_QueueAddSlotEffect(lo,hi,0x17c2,5,0);
                    Ov002_QueueSetSlotFlag(other & 0xff,((u16)other >> 8) & 0xff,5,1);
                    return 1;
                }
            }
            {
                u32 flags = *(u32 *)(self + 0x40);
                if ((*(u16 *)(self + 0x38) & ~((flags >> 6) & 1)) & ~(((flags >> 1) | (flags >> 2)) & 1)) {
                    switch (Ov002_GetSlotCardId(player,slot)) {
                    case 0x14c4: case 0x14c7:
                        if ((node->kind >= 10 || node->mode != 0) && hi >= 5 && Card_GetType(id) != 0x17) {
                            int diff;
                            func_ov002_021d8814(lo,hi,data_ov002_022cf08c[lo & 1].cards[hi].half + (data_ov002_022cf08c[lo & 1].cards[hi].level << 1));
                            Ov002_QueueSetSlotFlag(lo,hi,7,1);
                            diff = player != lo;
                            Ov002_DestroySlotByCardId(lo,hi,diff,Ov002_GetSlotCardId(player,slot));
                            return 1;
                        }
                        break;
                    case 0x14d5: case 0x14da: case 0x1ab9:
                        if ((node->kind >= 10 || node->mode != 0) && hi >= 5 && Card_GetType(id) == 0x17) {
                            func_ov002_021d8814(lo,hi,data_ov002_022cf08c[lo & 1].cards[hi].half + (data_ov002_022cf08c[lo & 1].cards[hi].level << 1));
                            Ov002_QueueSetSlotFlag(lo,hi,7,1);
                            Ov002_DestroySlotByCardId(lo,hi,player != lo,0x14da);
                            return 1;
                        }
                        break;
                    }
                }
            }
            switch (node->kind) {
            case 10: case 11: {
                struct Event event = {0};
                event.player = (u16)lo;
                event.slot = (u16)hi;
                event.type = 1;
                event.level = (u16)(data_ov002_022cf08c[lo & 1].cards[hi].half + (data_ov002_022cf08c[lo & 1].cards[hi].level << 1));
                event.id = id;
                if (Ov002_MeetsEquipRules(&event,player,slot) == 0) {
                    Ov002_DestroySlotByCardId(lo,hi,0,0);
                    return 1;
                }
                break;
            }
            case 6:
                switch (data_ov002_022cf08c[lo & 1].cards[hi].id) { case 0x14fc: case 0x19ed:
                  if (Ov002_GetSlotCardId(player,slot) == 0x1a74) {
                    Ov002_DestroySlotByCardId(lo,hi,0,0);
                    return 1;
                }
                }
                break;
            case 13:
                if (Ov002_GetSlotCardId(player,slot) == 0x1a74) {
                    Ov002_DestroySlotByCardId(lo,hi,0,0);
                    return 1;
                }
                break;
            case 7:
                if (id == 0x184b && info.a[1] != 7) {
                    Ov002_QueueRemoveSlotEffectByPair(player,slot,packed,1);
                    return 1;
                }
                break;
            }
        }
    } while (next != 0);
    }
    }
    return 0;
}
