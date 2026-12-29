#ifndef GAME_OV005_WIDGETS_H_
#define GAME_OV005_WIDGETS_H_

/* Construct and release menu widgets and run the keyboard. */

extern void Ov005_ConstructDialog(void *unused0);
extern void Ov005_ConstructKeyboard(void *unused0);
extern void Ov005_ConstructScrollBar(void *unused0);
extern void Ov005_ConstructTree(void *unused0);
extern void Ov005_ConstructTreeList(void *unused0);
extern void Ov005_DestructDialog(void *unused);
extern void Ov005_DestructKeyboard(void *unused);
extern void Ov005_DestructScrollBar(void *unused);
extern void Ov005_DestructTree(void *unused);
extern void Ov005_DestructTreeList(void *unused);
extern int Ov005_FinishKeyboard(void);
extern int Ov005_InitKeyboard(void);
extern int Ov005_UpdateKeyboard(void);

#endif /* GAME_OV005_WIDGETS_H_ */
