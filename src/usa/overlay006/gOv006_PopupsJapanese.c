#include "../game/ov006_tables.h"

/* icons, helpPlace, isJump, unk5, columns, rows, anchorColumn, anchorRow, column, row, items and
 * texts: only MENU_JUMP_LETTER is another menu than in gOv006_Popups. */
PopupMenu gOv006_PopupsJapanese[MENUS] = {
    /* MENU_MOVE */
    { ICONS_CARD, HELP_ABOVE, 0, 0, 3, 1, 0, 0, 0, 0,
        gOv006_MoveItems, gOv006_MoveTexts },
    /* MENU_TRUNK_CARD */
    { ICONS_CARD, HELP_ABOVE, 0, 0, 2, 1, 0, 0, 0, 0,
        gOv006_TrunkCardItems, gOv006_TrunkCardTexts },
    /* MENU_TRUNK_FUSION_CARD */
    { ICONS_CARD, HELP_ABOVE, 0, 0, 1, 1, 0, 0, 0, 0,
        gOv006_TrunkFusionCardItems, gOv006_TrunkFusionCardTexts },
    /* MENU_MISSING_CARD */
    { ICONS_CARD, HELP_ABOVE, 0, 0, 0, 1, 0, 0, 0, 0,
        gOv006_MissingCardItems, gOv006_MissingCardTexts },
    /* MENU_DECK_CARD */
    { ICONS_CARD, HELP_ABOVE, 0, 0, 2, 1, 0, 0, 0, 0,
        gOv006_DeckCardItems, gOv006_DeckCardTexts },
    /* MENU_SIDE_CARD */
    { ICONS_CARD, HELP_ABOVE, 0, 0, 2, 1, 0, 0, 1, 0,
        gOv006_SideCardItems, gOv006_SideCardTexts },
    /* MENU_FUSION_CARD */
    { ICONS_CARD, HELP_ABOVE, 0, 0, 1, 1, 0, 0, 0, 0,
        gOv006_FusionCardItems, gOv006_FusionCardTexts },
    /* MENU_RELATED_CARD */
    { ICONS_CARD, HELP_ABOVE, 0, 0, 3, 3, 0, 2, 1, 0,
        gOv006_RelatedCardItems, gOv006_RelatedCardTexts },
    /* MENU_RELATED_FUSION_CARD */
    { ICONS_CARD, HELP_ABOVE, 0, 0, 2, 2, 0, 1, 1, 0,
        gOv006_RelatedFusionCardItems, gOv006_RelatedFusionCardTexts },
    /* MENU_EXCHANGE_DECK_CARD */
    { ICONS_CARD, HELP_ABOVE, 0, 0, 1, 1, 0, 0, 0, 0,
        gOv006_ExchangeDeckCardItems, gOv006_ExchangeDeckCardTexts },
    /* MENU_EXCHANGE_SIDE_CARD */
    { ICONS_CARD, HELP_ABOVE, 0, 0, 1, 1, 0, 0, 0, 0,
        gOv006_ExchangeSideCardItems, gOv006_ExchangeSideCardTexts },
    /* MENU_TRUNK_TRADE_CARD */
    { ICONS_CARD, HELP_ABOVE, 0, 0, 1, 1, 0, 0, 0, 0,
        gOv006_TrunkTradeCardItems, gOv006_TrunkTradeCardTexts },
    /* MENU_TRADE_CARD */
    { ICONS_CARD, HELP_ABOVE, 0, 0, 1, 1, 0, 0, 0, 0,
        gOv006_TradeCardItems, gOv006_TradeCardTexts },
    /* MENU_SORT */
    { ICONS_SORT, HELP_RIGHT, 0, 0, 2, 5, 0, 0, 0, 0,
        gOv006_SortItems, gOv006_SortTexts },
    /* MENU_MARK */
    { ICONS_MARK, HELP_LEFT, 0, 0, 1, 3, 0, 0, 0, 0,
        gOv006_MarkItems, gOv006_MarkTexts },
    /* MENU_FRAME */
    { ICONS_FRAME, HELP_LEFT, 0, 0, 2, 5, 0, 0, 0, 0,
        gOv006_FrameItems, gOv006_FrameTexts },
    /* MENU_LEVEL */
    { ICONS_LEVEL, HELP_LEFT, 0, 0, 1, 4, 0, 0, 0, 0,
        gOv006_LevelItems, gOv006_LevelTexts },
    /* MENU_ATTRIBUTE */
    { ICONS_ATTRIBUTE, HELP_LEFT, 0, 0, 1, 7, 0, 0, 0, 0,
        gOv006_AttributeItems, gOv006_AttributeTexts },
    /* MENU_TYPE */
    { ICONS_TYPE, HELP_LEFT, 0, 0, 3, 7, 0, 0, 0, 0,
        gOv006_TypeItems, gOv006_TypeTexts },
    /* MENU_ICON */
    { ICONS_ICON, HELP_LEFT, 0, 0, 3, 4, 0, 0, 0, 0,
        gOv006_SpellTrapItems, gOv006_SpellTrapTexts },
    /* MENU_GENRE */
    { ICONS_GENRE, HELP_LEFT, 0, 0, 5, 7, 4, 0, 4, 0,
        gOv006_GenreItems, gOv006_GenreTexts },
    /* MENU_JUMP_LETTER */
    { NO_ICONS, HELP_BELOW, 1, 1, 10, 5, 3, 0, 0, 0,
        0, 0 },
    /* MENU_JUMP_FRAME */
    { ICONS_FRAME, HELP_BELOW, 1, 1, 1, 6, 0, 0, 0, 0,
        gOv006_FrameJumpItems, 0 },
    /* MENU_JUMP_POINTS */
    { NO_ICONS, HELP_BELOW, 1, 1, 6, 5, 3, 0, 3, 0,
        0, 0 },
    /* MENU_JUMP_LEVEL */
    { ICONS_SORT, HELP_BELOW, 1, 1, 3, 4, 0, 0, 0, 0,
        gOv006_LevelJumpItems, 0 },
    /* MENU_JUMP_ATTRIBUTE */
    { ICONS_ATTRIBUTE, HELP_BELOW, 1, 1, 1, 6, 0, 0, 0, 0,
        gOv006_AttributeJumpItems, 0 },
    /* MENU_JUMP_TYPE */
    { ICONS_TYPE, HELP_BELOW, 1, 1, 3, 7, 0, 0, 0, 0,
        gOv006_TypeJumpItems, 0 },
    /* MENU_JUMP_ICON */
    { ICONS_ICON, HELP_BELOW, 1, 1, 3, 3, 0, 0, 0, 0,
        gOv006_SpellTrapJumpItems, 0 },
    /* MENU_JUMP_LIMIT */
    { ICONS_LIMIT, HELP_BELOW, 1, 1, 1, 4, 0, 0, 0, 0,
        gOv006_LimitJumpItems, 0 },
    /* MENU_JUMP_NEW */
    { ICONS_LIMIT, HELP_BELOW, 1, 1, 1, 2, 0, 0, 0, 0,
        gOv006_NewJumpItems, 0 },
};
