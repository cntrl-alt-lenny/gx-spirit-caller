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

#endif
