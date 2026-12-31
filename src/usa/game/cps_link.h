#ifndef GAME_CPS_LINK_H_
#define GAME_CPS_LINK_H_

extern unsigned char gOwnMacAddress[6]; /* the console's own MAC address */
/* is the link up */
extern int (*gCpsLinkIsOnFunc)(void);     /* 0 when the wireless link is down */

extern void (*gCpsScavengerCallback)(void);

#endif /* GAME_CPS_LINK_H_ */
