#ifndef GAME_MAIL_TABLES_H_
#define GAME_MAIL_TABLES_H_

typedef struct {
    unsigned short entries[12];
} SpecialMailTable;

typedef struct {
    unsigned short mailIds[87];
} MailTable;

extern const SpecialMailTable gSpecialMailIds, gSpecialMailDuelists;
extern const MailTable gMailThirtyDuelsIds, gPersonMailIds;

extern const unsigned int gMailInitialOpenMask[4];

extern void Mail_Add(int id, int value);
extern void Mail_CheckThirtyDuels(int duelist);
extern void Mail_ClearDayMarks(void);
extern void Mail_ResetOpen(void);
extern void Mail_SendAfterThirtyDuels(int duelist);
extern void Mail_SendFromDuelist(int duelist);

#endif
