#ifndef GAME_OV002_DIALOG_TEXT_H_
#define GAME_OV002_DIALOG_TEXT_H_

/* Values below 0x20000 are dialogue numbers. Larger values point to text. */
#define DIALOG_ADDRESS_MASK 0xfffe0000

extern char *DialogText_Get(int index);
void Ov002_AppendDialogText(char *destination, unsigned int text);
void Ov002_AppendDialogNumber(char *destination, int value);

#endif /* GAME_OV002_DIALOG_TEXT_H_ */
