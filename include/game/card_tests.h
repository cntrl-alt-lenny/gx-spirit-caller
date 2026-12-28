#ifndef GAME_CARD_TESTS_H_
#define GAME_CARD_TESTS_H_

typedef int (*CardTest)(int cardId);
enum { TEST_COUNT = 35 };
extern const CardTest gCardLinkGroupTests[TEST_COUNT];

#endif
