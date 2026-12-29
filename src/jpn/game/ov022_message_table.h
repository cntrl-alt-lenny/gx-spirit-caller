/* The two consecutive labels of the game over messages. */
#ifndef GAME_OV022_MESSAGE_TABLE_H_
#define GAME_OV022_MESSAGE_TABLE_H_

#include "game/ov022_message.h"

extern const short gOv022_Messages[MESSAGE_LETTERS];
extern const MessageTail gOv022_MessageLengths;

/* Each column uses its own label and the same 28-byte stride. Branching
 * on the first language adds a second address to the letter readers. */
#define MESSAGE_LETTERS_AT(language) \
    ((const short *)((const char *)gOv022_Messages + (language) * sizeof(Message)))
#define MESSAGE_LENGTH_AT(language) \
    (*(const short *)((const char *)&gOv022_MessageLengths + (language) * sizeof(Message)))

#endif
