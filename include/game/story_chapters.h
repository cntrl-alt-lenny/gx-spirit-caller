#ifndef GAME_STORY_CHAPTERS_H_
#define GAME_STORY_CHAPTERS_H_

#include "game/system_work.h"

/* Read and advance the story and dispatch individual chapters. */

extern void Story_Advance(u32 parts);
extern void Story_DispatchChapter(StoryRequest *event);
extern int Story_GetChapter(void);
extern unsigned int Story_GetChapterPartLimit(int chapter);     /* its last part */
extern int Story_GetPart(void);
extern void Story_HandleChapter1(StoryRequest *event);
extern void Story_HandleChapter2(StoryRequest *event);
extern void Story_HandleChapter3(StoryRequest *event);
extern void Story_HandleChapter4(StoryRequest *event);
extern void Story_HandleChapter5(StoryRequest *event);
extern void Story_HandleChapter6(StoryRequest *event);
extern void Story_HandleChapter7(StoryRequest *event);
extern void Story_HandleChapter8(StoryRequest *event);
extern void Story_HandleChapter9(StoryRequest *event);
extern void Story_HandleChapter10(StoryRequest *event);
extern void Story_HandleChapter11(StoryRequest *event);
extern void Story_HandleChapter12(StoryRequest *event);
extern void Story_HandleChapter13(StoryRequest *event);
extern void Story_HandleChapter14(StoryRequest *event);
extern void Story_HandleChapter15(StoryRequest *event);
extern void Story_HandleChapter16(StoryRequest *event);
extern void Story_HandleChapter17(StoryRequest *event);
extern void Story_HandleChapter18(StoryRequest *event);
extern void Story_HandleChapter19(StoryRequest *event);
extern void Story_HandleChapter20(StoryRequest *event);
extern void Story_HandleChapter21(StoryRequest *event);
extern void Story_HandleChapter22(StoryRequest *event);
extern void Story_HandleChapter23(StoryRequest *event);
extern void Story_HandleChapter24(StoryRequest *event);
extern void Story_HandleChapter25(StoryRequest *event);
extern void Story_HandleChapter26(StoryRequest *event);
extern void Story_HandleChapter27(StoryRequest *event);
extern void Story_HandleChapter28(StoryRequest *event);
extern void Story_HandleChapter29(StoryRequest *event);
extern void Story_HandleChapter30(StoryRequest *event);
extern void Story_HandleChapter31(StoryRequest *event);
extern void Story_HandleChapter32(StoryRequest *event);
extern void Story_HandleChapter33(StoryRequest *event);
extern void Story_HandleChapter34(StoryRequest *event);
extern void Story_HandleChapter35(StoryRequest *event);
extern void Story_HandleChapter36(StoryRequest *event);
extern void Story_HandleChapter37(StoryRequest *event);
extern void Story_HandleChapter38(StoryRequest *event);
extern void Story_HandleChapter39(StoryRequest *event);
extern void Story_HandleChapter40(StoryRequest *event);
extern void Story_HandleChapter41(StoryRequest *event);
extern void Story_HandleChapter42(StoryRequest *event);
extern void Story_HandleChapter43(StoryRequest *event);
extern void Story_HandleChapter44(StoryRequest *event);
extern void Story_HandleChapter45(StoryRequest *event);

#endif /* GAME_STORY_CHAPTERS_H_ */
