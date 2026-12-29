#ifndef GAME_SHOP_STOCK_H_
#define GAME_SHOP_STOCK_H_

/* Plan pack deliveries and update the shop stock. */

extern unsigned int PackShop_GetPacksOnSale(void);
extern void PackShop_PlanDelivery(void);
extern void PackShop_SellSome(void);
extern void PackShop_TakeDelivery(void);
extern int Store_GetClerk(void);
extern int Store_GetCollectedPacks(void);
extern int Store_GetPresentCount(void);
extern int Store_TakeNewPackMarks(void);

#endif /* GAME_SHOP_STOCK_H_ */
