#ifndef GAME_SHOP_STOCK_H_
#define GAME_SHOP_STOCK_H_

/* Plan pack deliveries and update the shop stock. */

/* Packs are numbered from 1; Save.packs and the masks of packs start at pack 1. */
enum { PACK_COUNT = 26, PACK_FULL_STOCK = 50 };
#define PACK_BIT(pack) (1 << ((pack) - 1))

/* The pack at base, for loops that step the address of the save itself by one pack. */
#define PACK_AT(base) ((SavedPack *)((base) + (u32)&((Save *)0)->packs))

/* Store_ChooseScripts gives a bit for each script that has to run in the store. */
enum {
    STORE_CLOSED = 1,               /* no clerk */
    STORE_FIRST_SEIKO = 2,          /* Seiko is there for the first time */
    STORE_WEDNESDAY = 4,
    STORE_NEW_PACKS = 8,
    STORE_FIRST_SHIP = 16, STORE_SECOND_SHIP = 32,
    STORE_NOTHING_NEW = 64,
    STORE_PACKS_COLLECTED = 128,    /* SCRIPT_PRE_LIST in ov013_core.h */
    STORE_PRESENT = 256,            /* SCRIPT_PRE_CARD there */
    STORE_LEAVE = 512
};

/* A clerk has a present for the player for every so many points spent. */
#define POINTS_PER_PRESENT 5000U

extern unsigned int PackShop_GetPacksOnSale(void);
extern void PackShop_PlanDelivery(void);
extern void PackShop_SellSome(void);
extern void PackShop_TakeDelivery(void);
extern int Store_GetClerk(void);
extern int Store_GetCollectedPacks(void);
extern int Store_GetPresentCount(void);
extern int Store_TakeNewPackMarks(void);

#endif /* GAME_SHOP_STOCK_H_ */
