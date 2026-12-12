#include "legacy_files.h"
#include "stage_resources.h"
#include "linkage.h"

DATA_SECTION const char *itemFiles[71] = {
#include "item_paths.inl"
};

DATA_SECTION const char *equipmentFiles[36] = {
#include "equipment_paths.inl"
};

DATA_SECTION const char *legacyFiles[LegacyFileCount] = {
#include "item_paths.inl"
#include "equipment_paths.inl"
    "ST00\\taru1.msh",
    "ST00\\taru2.msh",
    "ST00\\tubo2.msh",
    // 110
    "ST00\\tubo1.msh",
    "ST00\\tubo3.msh",
    "ST04\\ishi1.msh",
    "ST04\\tubo1.msh",
    "ST04\\tubo2.msh",
    "ST04\\tubo3.msh",
    "ST29\\taru1.msh",
    "ST29\\tubo1.msh",
    "ST29\\tubo2.msh",
    "ST30\\taru1.msh",
    // 120
    "ST30\\tubo1.msh",
    "ST30\\tubo2.msh",
    "ST00\\k_taru1.msh",
    "ST00\\k_taru2.msh",
    "ST00\\k_taru3.msh",
    "ST00\\k_taru4.msh",
    "ST00\\k_taru5.msh",
    "ST00\\k_tubo1.msh",
    "ST00\\k_tubo2.msh",
    "ST00\\k_tubo3.msh",
    // 130
    "ST00\\k_tubo4.msh",
    "ST00\\k_tubo5.msh",
    "ST04\\k_tubo1.msh",
    "ST04\\k_tubo2.msh",
    "ST04\\k_tubo3.msh",
    "ST04\\k_tubo4.msh",
    "ST04\\k_tubo5.msh",
    "ST29\\k_taru1.msh",
    "ST29\\k_taru2.msh",
    "ST29\\k_taru3.msh",
    // 140
    "ST29\\k_taru4.msh",
    "ST29\\k_taru5.msh",
    "ST29\\k_tubo1.msh",
    "ST29\\k_tubo2.msh",
    "ST29\\k_tubo3.msh",
    "ST29\\k_tubo4.msh",
    "ST29\\k_tubo5.msh",
    "ST30\\k_taru1.msh",
    "ST30\\k_taru2.msh",
    "ST30\\k_taru3.msh",
    // 150
    "ST30\\k_taru4.msh",
    "ST30\\k_taru5.msh",
    "ST30\\k_tubo1.msh",
    "ST30\\k_tubo2.msh",
    "ST30\\k_tubo3.msh",
    "ST30\\k_tubo4.msh",
    "ST30\\k_tubo5.msh",
    "ST00\\ie7_to.msh",
    "ST00\\ie1_to.msh",
    "ST00\\ieb_to.msh",
    // 160
    "ST00\\iec_to.msh",
    "ST00\\fukiya.msh",
    "ST00\\f_ya.msh",
    "ST00\\koban.msh",
    "ST00\\hari.msh",
    "ST00\\furosiki.msh",
    "ST00\\kasa.msh",
    "ST00\\happa.msh",
    "ST00\\area10_to_03.msh",
    "ST00\\area10_to_04.msh",
    // 170
    "ST01\\take1_1.msh",
    "ST01\\take1_2.msh",
    "ST01\\take1_3.msh",
    "ST01\\take1_4.msh",
    "ST01\\take1_5.msh",
    "ST01\\take1_6.msh",
    "ST01\\take2_1.msh",
    "ST01\\take2_2.msh",
    "ST01\\take2_3.msh",
    "ST01\\take2_4.msh",
    // 180
    "ST01\\take2_5.msh",
    "ST01\\take2_6.msh",
    "ST01\\take3_1.msh",
    "ST01\\take3_2.msh",
    "ST01\\take3_3.msh",
    "ST01\\take3_4.msh",
    "ST01\\take3_5.msh",
    "ST01\\take3_6.msh",
    "ST01\\take4_1.msh",
    "ST01\\take4_2.msh",
    // 190
    "ST01\\take4_3.msh",
    "ST01\\take4_4.msh",
    "ST01\\take4_5.msh",
    "ST01\\take4_6.msh",
    "ST01\\take5_1.msh",
    "ST01\\take5_2.msh",
    "ST01\\take5_3.msh",
    "ST01\\take5_4.msh",
    "ST01\\take5_5.msh",
    "ST01\\take5_6.msh",
    // 200
    "ST01\\take6_1.msh",
    "ST01\\take6_2.msh",
    "ST01\\take6_3.msh",
    "ST01\\take6_4.msh",
    "ST01\\take6_5.msh",
    "ST01\\take6_6.msh",
    "ST01\\to1.msh",
    "ST01\\to2.msh",
    "ST01\\to3.msh",
    "ST01\\to4.msh",
    // 210
    "ST01\\kunai.msh",
    "ST01\\kuroheya.msh",
    "ST01\\rousoku.msh",
    "ST01\\ofuda.msh",
    "ST01\\card1.msh",
    "ST01\\card2.msh",
    "ST02\\1d_a.msh",
    "ST02\\1d_b.msh",
    "ST02\\1d_c.msh",
    "ST02\\1d_d.msh",
    // 220
    "ST02\\1d_e.msh",
    "ST02\\1d_f.msh",
    "ST02\\1d_g.msh",
    "ST02\\1d_h.msh",
    "ST02\\1d_i.msh",
    "ST02\\1d_j.msh",
    "ST02\\2d_a.msh",
    "ST02\\2d_b.msh",
    "ST02\\2d_c.msh",
    "ST02\\2d_d.msh",
    // 230
    "ST02\\2d_e.msh",
    "ST02\\door02.msh",
    "ST02\\door05.msh",
    "ST02\\06komono.msh",
    "ST02\\joumae2.msh",
    "ST02\\kunai.msh",
    "ST02\\husuma1.msh",
    "ST02\\husuma2.msh",
    "ST02\\husuma2_U.msh",
    "ST02\\husuma2_D.msh",
    // 240
    "ST02\\hari.msh",
    "ST02\\kunaiS.msh",
    "ST03\\chotin.msh",
    "ST03\\joumae.msh",
    "ST03\\joumae2.msh",
    "ST03\\joumae3.msh",
    "ST03\\kuroheya.msh",
    "ST03\\koban_dai.msh",
    "ST03\\koban_siro.msh",
    "ST03\\ti_01.msh",
    // 250
    "ST03\\ti_02.msh",
    "ST03\\hougyoku.msh",
    "ST03\\hougyoku_dai.msh",
    "ST03\\kura_to_01.msh",
    "ST03\\kura_to_02.msh",
    "ST03\\turi_andon.msh",
    "ST03\\turi_andon_10.msh",
    "ST03\\turi_andon_10a.msh",
    "ST03\\turi_andon_12.msh",
    "ST03\\06_furin_ryoumen.msh",
    // 260
    "ST03\\06_ita.msh",
    "ST03\\06_it2.msh",
    "ST03\\08_ita.msh",
    "ST03\\09_ita1.msh",
    "ST03\\00_to.msh",
    "ST03\\area02_to_03.msh",
    "ST03\\area02_to_04.msh",
    "ST03\\area02_to_05.msh",
    "ST03\\area02_to_03a.msh",
    "ST03\\area02_to_04a.msh",
    // 270
    "ST03\\area02_to_05a.msh",
    "ST03\\area08_to_01.msh",
    "ST03\\area08_to_02.msh",
    "ST03\\area08_to_03.msh",
    "ST03\\area08_to_04.msh",
    "ST03\\area08_to_05.msh",
    "ST03\\area08_to_01a.msh",
    "ST03\\area08_to_02a.msh",
    "ST03\\area08_to_03a.msh",
    "ST03\\area08_to_04a.msh",
    // 280
    "ST03\\area08_to_05a.msh",
    "ST03\\area09_to_01a.msh",
    "ST03\\area09_to_02a.msh",
    "ST03\\area09_to_03a.msh",
    "ST03\\area09_to_01.msh",
    "ST03\\area09_to_02.msh",
    "ST03\\area09_to_03.msh",
    "ST03\\area10_to_01a.msh",
    "ST03\\area10_to_02a.msh",
    "ST03\\area10_to_01.msh",
    // 290
    "ST03\\area10_to_02.msh",
    "ST03\\area11_to_01a.msh",
    "ST03\\area11_to_02a.msh",
    "ST03\\area11_to_03a.msh",
    "ST03\\area11_to_01.msh",
    "ST03\\area11_to_02.msh",
    "ST03\\area11_to_03.msh",
    "ST03\\area12_to_01.msh",
    "ST03\\area12_to_02.msh",
    "ST03\\area12_to_03.msh",
    // 300
    "ST03\\area12_to_01a.msh",
    "ST03\\area12_to_02a.msh",
    "ST03\\area12_to_03a.msh",
    "ST03\\area13_to_01.msh",
    "ST03\\area13_to_02.msh",
    "ST03\\area13_to_03.msh",
    "ST03\\area13_to_04.msh",
    "ST03\\area13_to_01a.msh",
    "ST03\\area13_to_02a.msh",
    "ST03\\area13_to_03a.msh",
    // 310
    "ST03\\area13_to_04a.msh",
    "ST03\\area14_to_02.msh",
    "ST03\\area14_to_02a.msh",
    "ST03\\area14_nakato.msh",
    "ST03\\area14_nakato1.msh",
    "ST03\\area14_nakato2.msh",
    "ST03\\area14_nakato3.msh",
    "ST03\\area14_nakato4.msh",
    "ST03\\area14_nakato5.msh",
    "ST03\\area14_nakato6.msh",
    // 320
    "ST03\\area14_nakato7.msh",
    "ST03\\area14_nakato8.msh",
    "ST03\\area14_kousi_1.msh",
    "ST04\\lite.msh",
    "ST04\\1wa_2.msh",
    "ST04\\roug.msh",
    "ST04\\oni_mask.msh",
    "ST04\\sitisitou.msh",
    "ST04\\kunai.msh",
    "ST04\\k.msh",
    // 330
    "ST04\\k2.msh",
    "ST04\\suzu1.msh",
    "ST04\\ofuda.msh",
    "ST04\\tobira.msh",
    "ST04\\kagi.msh",
    "ST04\\hari.msh",
    "ST04\\joumae.msh",
    "ST04\\rout.msh",
    "ST04\\iw1.msh",
    "ST04\\iw2.msh",
    // 340
    "ST04\\iw3.msh",
    "ST04\\iw4.msh",
    "ST04\\iw5.msh",
    "ST04\\iw6.msh",
    "ST04\\iw7.msh",
    "ST04\\iw8.msh",
    "ST05\\r_door_zai.msh",
    "ST05\\r_door_retu.msh",
    "ST05\\r_door_kai.msh",
    "ST05\\r_door_hyou.msh",
    // 350
    "ST05\\a_door_tou.msh",
    "ST05\\a_door_sya.msh",
    "ST05\\a_door_tin.msh",
    "ST05\\a_door_rin.msh",
    "ST05\\bird.msh",
    "ST05\\bell.msh",
    "ST05\\huuinnisi.msh",
    "ST05\\sitisitou.msh",
    "ST05\\muramasa.msh",
    "ST05\\kanshaku.msh",
    // 360
    "ST05\\DMG_izayoi.msh",
    "ST06\\09andn2.msh",
    "ST06\\09andn1.msh",
    "ST06\\tomeita.msh",
    "ST06\\kamen.msh",
    "ST06\\ofuda.msh",
    "ST06\\rousoku.msh",
    "ST06\\r_kuroheya.msh",
    "ST06\\hougyoku.msh",
    "ST06\\r_kuroheya.msh",
    // 370
    "ST06\\kunai.msh",
    "ST06\\choujaku.msh",
    "ST07\\DMG_izayoi.msh",
    "ST07\\kuroheya.msh",
    "ST07\\rousoku.msh",
    "ST07\\kr00_gr_y1p.msh",
    "ST07\\kr00_gr_y2n.msh",
    "ST07\\kr00_gr_y3p.msh",
    "ST07\\kr00_gr_y6p.msh",
    "ST07\\kr00_gr_y7n.msh",
    // 380
    "ST07\\kr00_gr_y10n.msh",
    "ST07\\kr00_gr_x2n.msh",
    "ST07\\kr00_gr_x3p.msh",
    "ST07\\kr00_gr_x4n.msh",
    "ST07\\kr00_gr_x5p.msh",
    "ST07\\kr_gr01.msh",
    "ST07\\kr_gr_01_01.msh",
    "ST07\\kr_gr02_01.msh",
    "ST07\\kr03_gr_B01.msh",
    "ST07\\kr03_gr_B02.msh",
    // 390
    "ST07\\kr03_gr_B03.msh",
    "ST07\\kr03_gr_B04.msh",
    "ST07\\kr1_oto01.msh",
    "ST07\\kr1_oto02.msh",
    "ST07\\kr1_oto03.msh",
    "ST07\\kr1_oto04.msh",
    "ST07\\kr1_oto05.msh",
    "ST07\\kr1_oto06.msh",
    "ST07\\kr2_oto1.msh",
    "ST07\\kr2_oto2.msh",
    // 400
    "ST07\\kr2_oto5.msh",
    "ST07\\kr2_oto6.msh",
    "ST07\\kr2_don1.msh",
    "ST07\\kr2_don2.msh",
    "ST07\\kr2_don3.msh",
    "ST07\\kr2_don4.msh",
    "ST07\\kr2_don5.msh",
    "ST07\\kr2_don6.msh",
    "ST07\\kr2_don7.msh",
    "ST07\\kr3_don1.msh",
    // 410
    "ST07\\kr3_don2.msh",
    "ST07\\kr3_don3.msh",
    "ST07\\kr3_oto1.msh",
    "ST07\\kr3_oto2.msh",
    "ST07\\kr3_oto3.msh",
    "ST07\\kr3_oto4.msh",
    "ST07\\kr3_oto5.msh",
    "ST07\\kr3_oto6.msh",
    "ST07\\kr3_giro.msh",
    "ST07\\kr3_ten.msh",
    // 420
    "ST07\\kr3_R_mon.msh",
    "ST07\\kr3_L_mon.msh",
    "ST07\\kr4_mon_B1.msh",
    "ST07\\kr4_mon.msh",
    "ST07\\kr4_dai.msh",
    "ST08\\saku_1.msh",
    "ST08\\saku_2.msh",
    "ST08\\saku_3.msh",
    "ST09\\saketen1.msh",
    "ST09\\saketen2.msh",
    // 430
    "ST09\\rousoku.msh",
    "ST09\\hougyoku.msh",
    "ST09\\ls_obj6.msh",
    "ST09\\kayaku.msh",
    "ST09\\suzu1.msh",
    "ST09\\suzu2.msh",
    "ST09\\kanshaku.msh",
    "ST09\\tue.msh",
    "ST09\\saku_1.msh",
    "ST09\\saku_2.msh",
    // 440
    "ST09\\saku_3.msh",
    "ST09\\iwa.msh",
    "ST09\\iwa1.msh",
    "ST09\\iwa2.msh",
    "ST09\\iwa3.msh",
    "ST09\\iwa4.msh",
    "ST09\\iwa5.msh",
    "ST09\\iwa6.msh",
    "ST09\\ls_obj1.msh",
    "ST09\\ls_obj2.msh",
    // 450
    "ST09\\LS_OBJ3.msh",
    "ST09\\LS_OBJ4.msh",
    "ST09\\LS_OBJ5.msh",
    "ST17\\boss_door_l.msh",
    "ST17\\boss_door_r.msh",
    "ST26\\kusa6.msh",
    "ST26\\kusa5.msh",
    "ST26\\kusa4.msh",
    "ST26\\kusa3.msh",
    "ST26\\kusa2.msh",
    // 460
    "ST26\\kusa1.msh",
    "ST26\\rakuseki.msh",
    "ST26\\sitisitou.msh",
    "ST26\\k.msh",
    "ST26\\k2.msh",
    "ST29\\turi_andon.msh",
    "ST29\\toa.msh",
    "ST29\\to1a.msh",
    "ST29\\to2a.msh",
    "ST29\\to.msh",
    // 470
    "ST29\\to1.msh",
    "ST29\\to2.msh",
    "ST29\\to_kire_ue.msh",
    "ST29\\to_kire_sita.msh",
    "ST30\\huurin.msh",
    "ST30\\kane02.msh",
    "ST30\\teruteru.msh",
    "ST30\\nise_hou.msh",
    "ST30\\nise_hou_1.msh",
    "ST30\\nise_hou_2.msh",
    // 480
    "ST30\\kunai.msh",
    "ST30\\kuroheya.msh",
    "ST30\\rousoku.msh",
    "ST30\\koto.msh",
    "ST30\\koto1.msh",
    "ST30\\to.msh",
    "ST30\\to1.msh",
    "monzenbarai\\tobira_L.msh",
    "monzenbarai\\tobira_R.msh",
    "gameover1\\GOver.msh",
    // 490
    "gameover2\\sakura.msh",
    "gameover2\\sakuraBig.msh",
    "gameover3\\TGOhane.msh",
    "charselect\\kami_l.msh",
    "charselect\\kami_r.msh",
    "charselect\\shouji_l.msh",
    "charselect\\shouji_r.msh",
    "charselect\\waku.msh",
    "charselect\\ts_kage.msh",
    "itemselect\\s_kuminawa.msh",
    // 500
    "itemselect\\s_tetubisi.msh",
    "itemselect\\s_sinmeitan.msh",
    "itemselect\\s_dokumeitan.msh",
    "item\\shuriken.msh",
    "itemselect\\s_nagebari.msh",
    "itemselect\\s_fukiya.msh",
    "itemselect\\s_makibisi.msh",
    "itemselect\\s_kansyakudama.msh",
    "itemselect\\s_jirai.msh",
    "itemselect\\s_kemuridama.msh",
    // 510
    "itemselect\\s_dango.msh",
    "itemselect\\s_gosikimai.msh",
    "itemselect\\s_rikimeitan.msh",
    "itemselect\\s_makimono.msh",
    "itemselect\\s_hiya.msh",
    "itemselect\\s_yoroi.msh",
    "itemselect\\s_happousyuriken.msh",
    "itemselect\\s_ninken.msh",
    "itemselect\\s_syunga.msh",
    "itemselect\\s_takedeppou.msh",
    // 520
    "itemselect\\s_happoubari.msh",
    "itemselect\\s_hensougu.msh",
    "itemselect\\s_kazaguruma.msh",
    "itemselect\\s_muramasa.msh",
    "itemselect\\s_fugaku.msh",
    "itemselect\\s_kasumi.msh",
    "itemselect\\s_oboro.msh",
    "itemselect\\s_torabasami.msh",
    "itemselect\\s_hanabi.msh",
    "itemselect\\s_fuda.msh",
    // 530
    "itemselect\\s_manebue.msh",
    "itemselect\\s_chikara.msh",
    "itemselect\\ki1.msh",
    "itemselect\\ki2.msh",
    "itemselect\\ki3.msh",
    "itemselect\\ki4.msh",
    "cloth\\03BGCloth.nu",
    "cloth\\kr_are11_BGCloth.nu",
    "cloth\\manome01_BGCloth.nu",
    "cloth\\st01bgcloth.nu",
    // 540
    "cloth\\st03fundoshi.nu",
    "cloth\\st06_06_BGCloth.nu",
    "cloth\\st06_09_BGCloth.nu",
};

DATA_SECTION int legacyNormalIds[] = {
    368, 431, 477, 478, 479, 491, -1,
};

DATA_SECTION int props00[] = {
    107, 108, 109, 110, 111, 122, 123, 124, 125, 126, 127, 128,
    129, 130, 131, 157, 158, 159, 160, 161, 163, 164, 165, 166,
    167, 168, 169, -1,
};

DATA_SECTION int props01[] = {
    170, 171, 172, 173, 174, 175, 176, 177, 178, 179, 180, 181,
    182, 183, 184, 185, 186, 187, 188, 189, 190, 191, 192, 193,
    194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 204, 205,
    206, 207, 208, 209, 210, 211, 212, 213, 214, 215, -1,
};

DATA_SECTION int props02[] = {
    216, 217, 218, 219, 220, 221, 222, 223, 224, 225, 226, 227,
    228, 229, 230, 231, 232, 233, 234, 235, 236, 237, 238, 239,
    240, 241, -1,
};

DATA_SECTION int props03[] = {
    242, 243, 244, 245, 246, 247, 248, 249, 250, 251, 252, 253,
    254, 255, 256, 257, 258, 259, 260, 261, 262, 263, 264, 265,
    266, 267, 268, 269, 270, 271, 272, 273, 274, 275, 276, 277,
    278, 279, 280, 281, 282, 283, 284, 285, 286, 287, 288, 289,
    290, 291, 292, 293, 294, 295, 296, 297, 298, 299, 300, 301,
    302, 303, 304, 305, 306, 307, 308, 309, 310, 311, 312, 313,
    314, 315, 316, 317, 318, 319, 320, 321, 322, -1,
};

DATA_SECTION int props04[] = {
    112, 113, 114, 115, 132, 133, 134, 135, 136, 323, 324, 325,
    326, 327, 328, 329, 330, 331, 332, 333, 334, 335, 336, 337,
    338, 339, 340, 341, 342, 343, 344, 345, -1,
};

DATA_SECTION int props05[] = {
    346, 347, 348, 349, 350, 351, 352, 353, 354, 355, 356, 357,
    358, 359, 360, -1,
};

DATA_SECTION int props06[] = {
    361, 362, 363, 364, 365, 366, 367, 368, 369, 370, 371, -1,
};

DATA_SECTION int props07[] = {
    372, 373, 374, 375, 376, 377, 378, 379, 380, 381, 382, 383,
    384, 385, 386, 387, 388, 389, 390, 391, 392, 393, 394, 395,
    396, 397, 398, 399, 400, 401, 402, 403, 404, 405, 406, 407,
    408, 409, 410, 411, 412, 413, 414, 415, 416, 417, 418, 419,
    420, 421, 422, 423, 424, -1,
};

DATA_SECTION int props08[] = {
    425, 426, 427, -1,
};

DATA_SECTION int props09[] = {
    428, 429, 430, 431, 432, 433, 434, 435, 436, 437, 438, 439,
    440, 441, 442, 443, 444, 445, 446, 447, 448, 449, 450, 451,
    452, -1,
};

DATA_SECTION int props17[] = {
    453, 454, -1,
};

DATA_SECTION int props26[] = {
    455, 456, 457, 458, 459, 460, 461, 462, 463, 464, -1,
};

DATA_SECTION int props29[] = {
    116, 117, 118, 137, 138, 139, 140, 141, 142, 143, 144, 145,
    146, 465, 466, 467, 468, 469, 470, 471, 472, 473, -1,
};

DATA_SECTION int props30[] = {
    119, 120, 121, 147, 148, 149, 150, 151, 152, 153, 154, 155,
    156, 474, 475, 476, 477, 478, 479, 480, 481, 482, 483, 484,
    485, 486, -1,
};

DATA_SECTION int props31[] = {
    487, 488, -1,
};

DATA_SECTION int props32[] = {
    489, 490, 491, 492, -1,
};

DATA_SECTION int props33[] = {
    493, 494, 495, 496, 497, 498, -1,
};

DATA_SECTION int props34[] = {
    499, 500, 501, 502, 503, 504, 505, 506, 507, 508, 509, 510,
    511, 512, 513, 514, 515, 516, 517, 518, 519, 520, 521, 522,
    523, 524, 525, 526, 527, 528, 529, 530, 531, 532, 533, 534,
    535, -1,
};

DATA_SECTION int *legacyStageLists[35] = {
    props00, props01, props02, props03, props04,
    props05, props06, props07, props08, props09,
    0, 0, 0, 0, 0,
    0, props00, props17, 0, 0,
    0, 0, 0, 0, 0,
    0, props26, 0, props00, props29,
    props30, props31, props32, props33, props34,
};

DATA_SECTION int cloth00[] = {
    538, -1,
};

DATA_SECTION int cloth01[] = {
    539, -1,
};

DATA_SECTION int cloth03[] = {
    540, -1,
};

DATA_SECTION int cloth06[] = {
    541, 542, -1,
};

DATA_SECTION int cloth07[] = {
    537, -1,
};

DATA_SECTION int cloth30[] = {
    536, -1,
};

DATA_SECTION int *stageClothLists[32] = {
    cloth00, cloth01, 0, cloth03, 0,
    0, cloth06, cloth07, 0, 0,
    0, 0, 0, 0, 0,
    0, cloth00, 0, 0, 0,
    0, 0, 0, 0, 0,
    0, 0, 0, cloth00, 0,
    cloth30, 0,
};
