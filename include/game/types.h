/* Use int for the 32-bit types to agree with the game headers. A typedef using long would clash
 * even though both types have the same width. */
#ifndef GAME_TYPES_H_
#define GAME_TYPES_H_

typedef unsigned char  u8;
typedef unsigned short u16;
typedef unsigned int   u32;
typedef signed char    s8;
typedef signed int     s32;
typedef s32            fx32;
typedef int            BOOL;


#endif /* GAME_TYPES_H_ */
