#include "../../game/script_objects.h"

extern char gPath_effect_duel_win_j_narc[];
extern char gFile_duel_win_j_mdl_bin[];
extern char gFile_duel_win_j_mdlanm_bin[];
extern char gFile_duel_win_j_texanm_bin[];
extern char gPath_effect_duel_lose_j_narc[];
extern char gFile_duel_lose_j_mdl_bin[];
extern char gFile_duel_lose_j_mdlanm_bin[];
extern char gFile_duel_lose_j_texanm_bin[];
extern char gPath_effect_duel_draw_j_narc[];
extern char gFile_duel_draw_j_mdl_bin[];
extern char gFile_duel_draw_j_mdlanm_bin[];
extern char gFile_duel_draw_j_texanm_bin[];
extern char gPath_effect_duel_win_e_narc[];
extern char gFile_duel_win_e_mdl_bin[];
extern char gFile_duel_win_e_mdlanm_bin[];
extern char gFile_duel_win_e_texanm_bin[];
extern char gPath_effect_duel_lose_e_narc[];
extern char gFile_duel_lose_e_mdl_bin[];
extern char gFile_duel_lose_e_mdlanm_bin[];
extern char gFile_duel_lose_e_texanm_bin[];
extern char gPath_effect_duel_draw_e_narc[];
extern char gFile_duel_draw_e_mdl_bin[];
extern char gFile_duel_draw_e_mdlanm_bin[];
extern char gFile_duel_draw_e_texanm_bin[];
extern char gPath_effect_duel_win_g_narc[];
extern char gFile_duel_win_g_mdl_bin[];
extern char gFile_duel_win_g_mdlanm_bin[];
extern char gFile_duel_win_g_texanm_bin[];
extern char gPath_effect_duel_lose_g_narc[];
extern char gFile_duel_lose_g_mdl_bin[];
extern char gFile_duel_lose_g_mdlanm_bin[];
extern char gFile_duel_lose_g_texanm_bin[];
extern char gPath_effect_duel_draw_g_narc[];
extern char gFile_duel_draw_g_mdl_bin[];
extern char gFile_duel_draw_g_mdlanm_bin[];
extern char gFile_duel_draw_g_texanm_bin[];
extern char gPath_effect_duel_win_f_narc[];
extern char gFile_duel_win_f_mdl_bin[];
extern char gFile_duel_win_f_mdlanm_bin[];
extern char gFile_duel_win_f_texanm_bin[];
extern char gPath_effect_duel_lose_f_narc[];
extern char gFile_duel_lose_f_mdl_bin[];
extern char gFile_duel_lose_f_mdlanm_bin[];
extern char gFile_duel_lose_f_texanm_bin[];
extern char gPath_effect_duel_draw_f_narc[];
extern char gFile_duel_draw_f_mdl_bin[];
extern char gFile_duel_draw_f_mdlanm_bin[];
extern char gFile_duel_draw_f_texanm_bin[];
extern char gPath_effect_duel_win_i_narc[];
extern char gFile_duel_win_i_mdl_bin[];
extern char gFile_duel_win_i_mdlanm_bin[];
extern char gFile_duel_win_i_texanm_bin[];
extern char gPath_effect_duel_lose_i_narc[];
extern char gFile_duel_lose_i_mdl_bin[];
extern char gFile_duel_lose_i_mdlanm_bin[];
extern char gFile_duel_lose_i_texanm_bin[];
extern char gPath_effect_duel_draw_i_narc[];
extern char gFile_duel_draw_i_mdl_bin[];
extern char gFile_duel_draw_i_mdlanm_bin[];
extern char gFile_duel_draw_i_texanm_bin[];
extern char gPath_effect_duel_win_s_narc[];
extern char gFile_duel_win_s_mdl_bin[];
extern char gFile_duel_win_s_mdlanm_bin[];
extern char gFile_duel_win_s_texanm_bin[];
extern char gPath_effect_duel_lose_s_narc[];
extern char gFile_duel_lose_s_mdl_bin[];
extern char gFile_duel_lose_s_mdlanm_bin[];
extern char gFile_duel_lose_s_texanm_bin[];
extern char gPath_effect_duel_draw_s_narc[];
extern char gFile_duel_draw_s_mdl_bin[];
extern char gFile_duel_draw_s_mdlanm_bin[];
extern char gFile_duel_draw_s_texanm_bin[];

ScriptModelData gDuelResultModelData[] = {
    { gPath_effect_duel_win_j_narc, gFile_duel_win_j_mdl_bin, gFile_duel_win_j_mdlanm_bin, 0,
      gFile_duel_win_j_texanm_bin, 0, 0, { 0, 0, 0 }, 1 },
    { gPath_effect_duel_lose_j_narc, gFile_duel_lose_j_mdl_bin, gFile_duel_lose_j_mdlanm_bin, 0,
      gFile_duel_lose_j_texanm_bin, 0, 0, { 0, 0, 0 }, 1 },
    { gPath_effect_duel_draw_j_narc, gFile_duel_draw_j_mdl_bin, gFile_duel_draw_j_mdlanm_bin, 0,
      gFile_duel_draw_j_texanm_bin, 0, 0, { 0, 0, 0 }, 1 },
    { gPath_effect_duel_win_e_narc, gFile_duel_win_e_mdl_bin, gFile_duel_win_e_mdlanm_bin, 0,
      gFile_duel_win_e_texanm_bin, 0, 0, { 0, 0, 0 }, 1 },
    { gPath_effect_duel_lose_e_narc, gFile_duel_lose_e_mdl_bin, gFile_duel_lose_e_mdlanm_bin, 0,
      gFile_duel_lose_e_texanm_bin, 0, 0, { 0, 0, 0 }, 1 },
    { gPath_effect_duel_draw_e_narc, gFile_duel_draw_e_mdl_bin, gFile_duel_draw_e_mdlanm_bin, 0,
      gFile_duel_draw_e_texanm_bin, 0, 0, { 0, 0, 0 }, 1 },
    { gPath_effect_duel_win_g_narc, gFile_duel_win_g_mdl_bin, gFile_duel_win_g_mdlanm_bin, 0,
      gFile_duel_win_g_texanm_bin, 0, 0, { 0, 0, 0 }, 1 },
    { gPath_effect_duel_lose_g_narc, gFile_duel_lose_g_mdl_bin, gFile_duel_lose_g_mdlanm_bin, 0,
      gFile_duel_lose_g_texanm_bin, 0, 0, { 0, 0, 0 }, 1 },
    { gPath_effect_duel_draw_g_narc, gFile_duel_draw_g_mdl_bin, gFile_duel_draw_g_mdlanm_bin, 0,
      gFile_duel_draw_g_texanm_bin, 0, 0, { 0, 0, 0 }, 1 },
    { gPath_effect_duel_win_f_narc, gFile_duel_win_f_mdl_bin, gFile_duel_win_f_mdlanm_bin, 0,
      gFile_duel_win_f_texanm_bin, 0, 0, { 0, 0, 0 }, 1 },
    { gPath_effect_duel_lose_f_narc, gFile_duel_lose_f_mdl_bin, gFile_duel_lose_f_mdlanm_bin, 0,
      gFile_duel_lose_f_texanm_bin, 0, 0, { 0, 0, 0 }, 1 },
    { gPath_effect_duel_draw_f_narc, gFile_duel_draw_f_mdl_bin, gFile_duel_draw_f_mdlanm_bin, 0,
      gFile_duel_draw_f_texanm_bin, 0, 0, { 0, 0, 0 }, 1 },
    { gPath_effect_duel_win_i_narc, gFile_duel_win_i_mdl_bin, gFile_duel_win_i_mdlanm_bin, 0,
      gFile_duel_win_i_texanm_bin, 0, 0, { 0, 0, 0 }, 1 },
    { gPath_effect_duel_lose_i_narc, gFile_duel_lose_i_mdl_bin, gFile_duel_lose_i_mdlanm_bin, 0,
      gFile_duel_lose_i_texanm_bin, 0, 0, { 0, 0, 0 }, 1 },
    { gPath_effect_duel_draw_i_narc, gFile_duel_draw_i_mdl_bin, gFile_duel_draw_i_mdlanm_bin, 0,
      gFile_duel_draw_i_texanm_bin, 0, 0, { 0, 0, 0 }, 1 },
    { gPath_effect_duel_win_s_narc, gFile_duel_win_s_mdl_bin, gFile_duel_win_s_mdlanm_bin, 0,
      gFile_duel_win_s_texanm_bin, 0, 0, { 0, 0, 0 }, 1 },
    { gPath_effect_duel_lose_s_narc, gFile_duel_lose_s_mdl_bin, gFile_duel_lose_s_mdlanm_bin, 0,
      gFile_duel_lose_s_texanm_bin, 0, 0, { 0, 0, 0 }, 1 },
    { gPath_effect_duel_draw_s_narc, gFile_duel_draw_s_mdl_bin, gFile_duel_draw_s_mdlanm_bin, 0,
      gFile_duel_draw_s_texanm_bin, 0, 0, { 0, 0, 0 }, 1 },
};
