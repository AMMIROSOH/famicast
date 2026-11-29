/* Generated from MAME mame0289 neogeo.cpp. */
#include "roms.h"

#define N(a) (sizeof(a) / sizeof((a)[0]))
static const RomLoad chips_neogeo_mainbios[] = {
    {"sp-s2.sp1", 0x9036d879, 131072, 0, 0, 131072, ROM_SWAP16, 1},
    {"sp-s.sp1", 0xc7f2fa45, 131072, 0, 0, 131072, ROM_SWAP16, 2},
    {"sp-45.sp1", 0x03cc9f6a, 524288, 0, 0, 524288, ROM_SWAP16, 3},
    {"sp-s3.sp1", 0x91b64be3, 131072, 0, 0, 131072, ROM_SWAP16, 4},
    {"sp-u2.sp1", 0xe72943de, 131072, 0, 0, 131072, ROM_SWAP16, 5},
    {"sp-e.sp1", 0x2723a5b5, 131072, 0, 0, 131072, ROM_SWAP16, 6},
    {"sp1-u2", 0x62f021f4, 131072, 0, 0, 131072, ROM_SWAP16, 7},
    {"sp1-u4.bin", 0x1179a30f, 131072, 0, 0, 131072, ROM_SWAP16, 8},
    {"sp1-u3.bin", 0x2025b7a2, 131072, 0, 0, 131072, ROM_SWAP16, 9},
    {"vs-bios.rom", 0xf0e8f27d, 131072, 0, 0, 131072, ROM_SWAP16, 10},
    {"sp-j2.sp1", 0xacede59c, 131072, 0, 0, 131072, ROM_SWAP16, 11},
    {"sp1.jipan.1024", 0x9fb0abe4, 131072, 0, 0, 131072, ROM_SWAP16, 12},
    {"japan-j3.bin", 0xdff6d41f, 131072, 0, 0, 131072, ROM_SWAP16, 13},
    {"sp1-j3.bin", 0xfbc6d469, 131072, 0, 0, 131072, ROM_SWAP16, 14},
    {"sp-j3.sp1", 0x486cb450, 524288, 0, 0, 524288, ROM_SWAP16, 15},
    {"sp-1v1_3db8c.bin", 0x162f0ebe, 131072, 0, 0, 131072, ROM_SWAP16, 16},
    {"uni-bios_4_0.rom", 0xa7aab458, 131072, 0, 0, 131072, ROM_SWAP16, 17},
    {"uni-bios_3_3.rom", 0x24858466, 131072, 0, 0, 131072, ROM_SWAP16, 18},
    {"uni-bios_3_2.rom", 0xa4e8b9b3, 131072, 0, 0, 131072, ROM_SWAP16, 19},
    {"uni-bios_3_1.rom", 0x0c58093f, 131072, 0, 0, 131072, ROM_SWAP16, 20},
    {"uni-bios_3_0.rom", 0xa97c89a9, 131072, 0, 0, 131072, ROM_SWAP16, 21},
    {"uni-bios_2_3.rom", 0x27664eb5, 131072, 0, 0, 131072, ROM_SWAP16, 22},
    {"uni-bios_2_3o.rom", 0x601720ae, 131072, 0, 0, 131072, ROM_SWAP16, 23},
    {"uni-bios_2_2.rom", 0x2d50996a, 131072, 0, 0, 131072, ROM_SWAP16, 24},
    {"uni-bios_2_1.rom", 0x8dabf76b, 131072, 0, 0, 131072, ROM_SWAP16, 25},
    {"uni-bios_2_0.rom", 0x0c12c2ad, 131072, 0, 0, 131072, ROM_SWAP16, 26},
    {"uni-bios_1_3.rom", 0xb24b44a0, 131072, 0, 0, 131072, ROM_SWAP16, 27},
    {"uni-bios_1_2.rom", 0x4fa698e9, 131072, 0, 0, 131072, ROM_SWAP16, 28},
    {"uni-bios_1_2o.rom", 0xe19d3ce9, 131072, 0, 0, 131072, ROM_SWAP16, 29},
    {"uni-bios_1_1.rom", 0x5dda0d84, 131072, 0, 0, 131072, ROM_SWAP16, 30},
    {"uni-bios_1_0.rom", 0x0ce453a0, 131072, 0, 0, 131072, ROM_SWAP16, 31},
};
static const RomLoad chips_neogeo_audiobios[] = {
    {"sm1.sm1", 0x94416d67, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_neogeo_spritegen_zoomy[] = {
    {"000-lo.lo", 0x5a86cff2, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_neogeo_fixedbios[] = {
    {"sfix.sfix", 0xc2ea0cfd, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomRegion regions_neogeo[] = {
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"maincpu", 1048576, 255, NULL, 0},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"audiocpu", 327680, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"fixed", 131072, 255, NULL, 0},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"sprites", 1048576, 255, NULL, 0},
};
static const char *const bios_neogeo[] = {
    "euro",
    "euro-s1",
    "asia-mv1c",
    "asia-mv1b",
    "us",
    "us-e",
    "us-v2",
    "us-u4",
    "us-u3",
    "japan",
    "japan-s2",
    "japan-s1",
    "japan-mv1b",
    "japan-j3a",
    "japan-mv1c",
    "japan-hotel",
    "unibios40",
    "unibios33",
    "unibios32",
    "unibios31",
    "unibios30",
    "unibios23",
    "unibios23o",
    "unibios22",
    "unibios21",
    "unibios20",
    "unibios13",
    "unibios12",
    "unibios12o",
    "unibios11",
    "unibios10",
};
static const RomLoad chips_aes_mainbios[] = {
    {"neo-epo.bin", 0xd27a71f1, 131072, 0, 0, 131072, ROM_SWAP16, 1},
    {"neo-po.bin", 0x16d0c132, 131072, 0, 0, 131072, ROM_SWAP16, 2},
    {"neodebug.rom", 0x698ebb7d, 131072, 0, 0, 131072, ROM_SWAP16, 3},
    {"uni-bios_4_0.rom", 0xa7aab458, 131072, 0, 0, 131072, ROM_SWAP16, 4},
    {"uni-bios_3_3.rom", 0x24858466, 131072, 0, 0, 131072, ROM_SWAP16, 5},
    {"uni-bios_3_2.rom", 0xa4e8b9b3, 131072, 0, 0, 131072, ROM_SWAP16, 6},
    {"uni-bios_3_1.rom", 0x0c58093f, 131072, 0, 0, 131072, ROM_SWAP16, 7},
    {"uni-bios_3_0.rom", 0xa97c89a9, 131072, 0, 0, 131072, ROM_SWAP16, 8},
    {"uni-bios_2_3.rom", 0x27664eb5, 131072, 0, 0, 131072, ROM_SWAP16, 9},
    {"uni-bios_2_3o.rom", 0x601720ae, 131072, 0, 0, 131072, ROM_SWAP16, 10},
    {"uni-bios_2_2.rom", 0x2d50996a, 131072, 0, 0, 131072, ROM_SWAP16, 11},
    {"uni-bios_2_1.rom", 0x8dabf76b, 131072, 0, 0, 131072, ROM_SWAP16, 12},
    {"uni-bios_2_0.rom", 0x0c12c2ad, 131072, 0, 0, 131072, ROM_SWAP16, 13},
    {"uni-bios_1_3.rom", 0xb24b44a0, 131072, 0, 0, 131072, ROM_SWAP16, 14},
};
static const RomRegion regions_aes[] = {
    {"mainbios", 131072, 0, chips_aes_mainbios, N(chips_aes_mainbios)},
    {"maincpu", 2097152, 255, NULL, 0},
    {"audiocpu", 589824, 255, NULL, 0},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"fixed", 131072, 255, NULL, 0},
    {"sprites", 9437184, 255, NULL, 0},
};
static const char *const bios_aes[] = {
    "asia",
    "japan",
    "devel",
    "unibios40",
    "unibios33",
    "unibios32",
    "unibios31",
    "unibios30",
    "unibios23",
    "unibios23o",
    "unibios22",
    "unibios21",
    "unibios20",
    "unibios13",
};
static const RomLoad chips_nam1975_cslot1_maincpu[] = {
    {"001-p1.p1", 0xcc9fc951, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_nam1975_cslot1_fixed[] = {
    {"001-s1.s1", 0x7988ba51, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_nam1975_cslot1_audiocpu[] = {
    {"001-m1.m1", 0xba874463, 262144, 0, 0, 262144, ROM_LINEAR, 0},
    {"001-m1.m1", 0xba874463, 262144, 0, 65536, 262144, ROM_LINEAR, 0},
};
static const RomLoad chips_nam1975_cslot1_ymsnd_adpcma[] = {
    {"001-v11.v11", 0xa7c3d5e5, 524288, 0, 0, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_nam1975_cslot1_ymsnd_adpcmb[] = {
    {"001-v21.v21", 0x55e670b3, 524288, 0, 0, 524288, ROM_LINEAR, 0},
    {"001-v22.v22", 0xab0d8368, 524288, 0, 524288, 524288, ROM_LINEAR, 0},
    {"001-v23.v23", 0xdf468e28, 524288, 0, 1048576, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_nam1975_cslot1_sprites[] = {
    {"001-c1.c1", 0x32ea98e1, 524288, 0, 0, 524288, ROM_BYTE16, 0},
    {"001-c2.c2", 0xcbc4064c, 524288, 0, 1, 524288, ROM_BYTE16, 0},
    {"001-c3.c3", 0x0151054c, 524288, 0, 1048576, 524288, ROM_BYTE16, 0},
    {"001-c4.c4", 0x0a32570d, 524288, 0, 1048577, 524288, ROM_BYTE16, 0},
    {"001-c5.c5", 0x90b74cc2, 524288, 0, 2097152, 524288, ROM_BYTE16, 0},
    {"001-c6.c6", 0xe62bed58, 524288, 0, 2097153, 524288, ROM_BYTE16, 0},
};
static const RomRegion regions_nam1975[] = {
    {"cslot1:maincpu", 1048576, 0, chips_nam1975_cslot1_maincpu, N(chips_nam1975_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_nam1975_cslot1_fixed, N(chips_nam1975_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 327680, 0, chips_nam1975_cslot1_audiocpu, N(chips_nam1975_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 524288, 0, chips_nam1975_cslot1_ymsnd_adpcma, N(chips_nam1975_cslot1_ymsnd_adpcma)},
    {"cslot1:ymsnd:adpcmb", 1572864, 0, chips_nam1975_cslot1_ymsnd_adpcmb, N(chips_nam1975_cslot1_ymsnd_adpcmb)},
    {"cslot1:sprites", 3145728, 0, chips_nam1975_cslot1_sprites, N(chips_nam1975_cslot1_sprites)},
};
static const RomLoad chips_bstars_cslot1_maincpu[] = {
    {"002-pg.p1", 0xc100b5f5, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_bstars_cslot1_fixed[] = {
    {"002-s1.s1", 0x1a7fd0c6, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_bstars_cslot1_audiocpu[] = {
    {"002-m1.m1", 0x4ecaa4ee, 262144, 0, 0, 262144, ROM_LINEAR, 0},
    {"002-m1.m1", 0x4ecaa4ee, 262144, 0, 65536, 262144, ROM_LINEAR, 0},
};
static const RomLoad chips_bstars_cslot1_ymsnd_adpcma[] = {
    {"002-v11.v11", 0xb7b925bd, 524288, 0, 0, 524288, ROM_LINEAR, 0},
    {"002-v12.v12", 0x329f26fc, 524288, 0, 524288, 524288, ROM_LINEAR, 0},
    {"002-v13.v13", 0x0c39f3c8, 524288, 0, 1048576, 524288, ROM_LINEAR, 0},
    {"002-v14.v14", 0xc7e11c38, 524288, 0, 1572864, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_bstars_cslot1_ymsnd_adpcmb[] = {
    {"002-v21.v21", 0x04a733d1, 524288, 0, 0, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_bstars_cslot1_sprites[] = {
    {"002-c1.c1", 0xaaff2a45, 524288, 0, 0, 524288, ROM_BYTE16, 0},
    {"002-c2.c2", 0x3ba0f7e4, 524288, 0, 1, 524288, ROM_BYTE16, 0},
    {"002-c3.c3", 0x96f0fdfa, 524288, 0, 1048576, 524288, ROM_BYTE16, 0},
    {"002-c4.c4", 0x5fd87f2f, 524288, 0, 1048577, 524288, ROM_BYTE16, 0},
    {"002-c5.c5", 0x807ed83b, 524288, 0, 2097152, 524288, ROM_BYTE16, 0},
    {"002-c6.c6", 0x5a3cad41, 524288, 0, 2097153, 524288, ROM_BYTE16, 0},
};
static const RomRegion regions_bstars[] = {
    {"cslot1:maincpu", 1048576, 0, chips_bstars_cslot1_maincpu, N(chips_bstars_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_bstars_cslot1_fixed, N(chips_bstars_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 327680, 0, chips_bstars_cslot1_audiocpu, N(chips_bstars_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_bstars_cslot1_ymsnd_adpcma, N(chips_bstars_cslot1_ymsnd_adpcma)},
    {"cslot1:ymsnd:adpcmb", 524288, 0, chips_bstars_cslot1_ymsnd_adpcmb, N(chips_bstars_cslot1_ymsnd_adpcmb)},
    {"cslot1:sprites", 3145728, 0, chips_bstars_cslot1_sprites, N(chips_bstars_cslot1_sprites)},
};
static const RomLoad chips_bstarsh_cslot1_maincpu[] = {
    {"002-p1.p1", 0x3bc7790e, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomRegion regions_bstarsh[] = {
    {"cslot1:maincpu", 1048576, 0, chips_bstarsh_cslot1_maincpu, N(chips_bstarsh_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_bstars_cslot1_fixed, N(chips_bstars_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 327680, 0, chips_bstars_cslot1_audiocpu, N(chips_bstars_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_bstars_cslot1_ymsnd_adpcma, N(chips_bstars_cslot1_ymsnd_adpcma)},
    {"cslot1:ymsnd:adpcmb", 524288, 0, chips_bstars_cslot1_ymsnd_adpcmb, N(chips_bstars_cslot1_ymsnd_adpcmb)},
    {"cslot1:sprites", 3145728, 0, chips_bstars_cslot1_sprites, N(chips_bstars_cslot1_sprites)},
};
static const RomLoad chips_tpgolf_cslot1_maincpu[] = {
    {"003-p1.p1", 0xf75549ba, 524288, 0, 0, 524288, ROM_SWAP16, 0},
    {"003-p2.p2", 0xb7809a8f, 524288, 0, 524288, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_tpgolf_cslot1_fixed[] = {
    {"003-s1.s1", 0x7b3eb9b1, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_tpgolf_cslot1_audiocpu[] = {
    {"003-m1.m1", 0x4cc545e6, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"003-m1.m1", 0x4cc545e6, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_tpgolf_cslot1_ymsnd_adpcma[] = {
    {"003-v11.v11", 0xff97f1cb, 524288, 0, 0, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_tpgolf_cslot1_ymsnd_adpcmb[] = {
    {"003-v21.v21", 0xd34960c6, 524288, 0, 0, 524288, ROM_LINEAR, 0},
    {"003-v22.v22", 0x9a5f58d4, 524288, 0, 524288, 524288, ROM_LINEAR, 0},
    {"003-v23.v23", 0x30f53e54, 524288, 0, 1048576, 524288, ROM_LINEAR, 0},
    {"003-v24.v24", 0x5ba0f501, 524288, 0, 1572864, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_tpgolf_cslot1_sprites[] = {
    {"003-c1.c1", 0x0315fbaf, 524288, 0, 0, 524288, ROM_BYTE16, 0},
    {"003-c2.c2", 0xb4c15d59, 524288, 0, 1, 524288, ROM_BYTE16, 0},
    {"003-c3.c3", 0x8ce3e8da, 524288, 0, 1048576, 524288, ROM_BYTE16, 0},
    {"003-c4.c4", 0x29725969, 524288, 0, 1048577, 524288, ROM_BYTE16, 0},
    {"003-c5.c5", 0x9a7146da, 524288, 0, 2097152, 524288, ROM_BYTE16, 0},
    {"003-c6.c6", 0x1e63411a, 524288, 0, 2097153, 524288, ROM_BYTE16, 0},
    {"003-c7.c7", 0x2886710c, 524288, 0, 3145728, 524288, ROM_BYTE16, 0},
    {"003-c8.c8", 0x422af22d, 524288, 0, 3145729, 524288, ROM_BYTE16, 0},
};
static const RomRegion regions_tpgolf[] = {
    {"cslot1:maincpu", 1048576, 0, chips_tpgolf_cslot1_maincpu, N(chips_tpgolf_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_tpgolf_cslot1_fixed, N(chips_tpgolf_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_tpgolf_cslot1_audiocpu, N(chips_tpgolf_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 524288, 0, chips_tpgolf_cslot1_ymsnd_adpcma, N(chips_tpgolf_cslot1_ymsnd_adpcma)},
    {"cslot1:ymsnd:adpcmb", 2097152, 0, chips_tpgolf_cslot1_ymsnd_adpcmb, N(chips_tpgolf_cslot1_ymsnd_adpcmb)},
    {"cslot1:sprites", 4194304, 0, chips_tpgolf_cslot1_sprites, N(chips_tpgolf_cslot1_sprites)},
};
static const RomLoad chips_mahretsu_cslot1_maincpu[] = {
    {"004-p1.p1", 0xfc6f53db, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_mahretsu_cslot1_fixed[] = {
    {"004-s1.s1", 0x2bd05a06, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_mahretsu_cslot1_audiocpu[] = {
    {"004-m1.m1", 0xc71fbb3b, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"004-m1.m1", 0xc71fbb3b, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_mahretsu_cslot1_ymsnd_adpcma[] = {
    {"004-v11.v11", 0xb2fb2153, 524288, 0, 0, 524288, ROM_LINEAR, 0},
    {"004-v12.v12", 0x8503317b, 524288, 0, 524288, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_mahretsu_cslot1_ymsnd_adpcmb[] = {
    {"004-v21.v21", 0x4999fb27, 524288, 0, 0, 524288, ROM_LINEAR, 0},
    {"004-v22.v22", 0x776fa2a2, 524288, 0, 524288, 524288, ROM_LINEAR, 0},
    {"004-v23.v23", 0xb3e7eeea, 524288, 0, 1048576, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_mahretsu_cslot1_sprites[] = {
    {"004-c1.c1", 0xf1ae16bc, 524288, 0, 0, 524288, ROM_BYTE16, 0},
    {"004-c2.c2", 0xbdc13520, 524288, 0, 1, 524288, ROM_BYTE16, 0},
    {"004-c3.c3", 0x9c571a37, 524288, 0, 1048576, 524288, ROM_BYTE16, 0},
    {"004-c4.c4", 0x7e81cb29, 524288, 0, 1048577, 524288, ROM_BYTE16, 0},
};
static const RomRegion regions_mahretsu[] = {
    {"cslot1:maincpu", 1048576, 0, chips_mahretsu_cslot1_maincpu, N(chips_mahretsu_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_mahretsu_cslot1_fixed, N(chips_mahretsu_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_mahretsu_cslot1_audiocpu, N(chips_mahretsu_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 1048576, 0, chips_mahretsu_cslot1_ymsnd_adpcma, N(chips_mahretsu_cslot1_ymsnd_adpcma)},
    {"cslot1:ymsnd:adpcmb", 1572864, 0, chips_mahretsu_cslot1_ymsnd_adpcmb, N(chips_mahretsu_cslot1_ymsnd_adpcmb)},
    {"cslot1:sprites", 2097152, 0, chips_mahretsu_cslot1_sprites, N(chips_mahretsu_cslot1_sprites)},
};
static const RomLoad chips_ridhero_cslot1_maincpu[] = {
    {"006-p1.p1", 0xd4aaf597, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_ridhero_mcu[] = {
    {"hd6301v1p_k78.com", 0xe5cd6306, 8192, 0, 0, 8192, ROM_LINEAR, 0},
};
static const RomLoad chips_ridhero_cslot1_fixed[] = {
    {"006-s1.s1", 0xeb5189f0, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_ridhero_cslot1_audiocpu[] = {
    {"006-m1.m1", 0x92e7b4fe, 262144, 0, 0, 262144, ROM_LINEAR, 0},
    {"006-m1.m1", 0x92e7b4fe, 262144, 0, 65536, 262144, ROM_LINEAR, 0},
};
static const RomLoad chips_ridhero_cslot1_ymsnd_adpcma[] = {
    {"006-v11.v11", 0xcdf74a42, 524288, 0, 0, 524288, ROM_LINEAR, 0},
    {"006-v12.v12", 0xe2fd2371, 524288, 0, 524288, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_ridhero_cslot1_ymsnd_adpcmb[] = {
    {"006-v21.v21", 0x94092bce, 524288, 0, 0, 524288, ROM_LINEAR, 0},
    {"006-v22.v22", 0x4e2cd7c3, 524288, 0, 524288, 524288, ROM_LINEAR, 0},
    {"006-v23.v23", 0x069c71ed, 524288, 0, 1048576, 524288, ROM_LINEAR, 0},
    {"006-v24.v24", 0x89fbb825, 524288, 0, 1572864, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_ridhero_cslot1_sprites[] = {
    {"006-c1.c1", 0x4a5c7f78, 524288, 0, 0, 524288, ROM_BYTE16, 0},
    {"006-c2.c2", 0xe0b70ece, 524288, 0, 1, 524288, ROM_BYTE16, 0},
    {"006-c3.c3", 0x8acff765, 524288, 0, 1048576, 524288, ROM_BYTE16, 0},
    {"006-c4.c4", 0x205e3208, 524288, 0, 1048577, 524288, ROM_BYTE16, 0},
};
static const RomRegion regions_ridhero[] = {
    {"cslot1:maincpu", 1048576, 0, chips_ridhero_cslot1_maincpu, N(chips_ridhero_cslot1_maincpu)},
    {"mcu", 8192, 0, chips_ridhero_mcu, N(chips_ridhero_mcu)},
    {"cslot1:fixed", 131072, 0, chips_ridhero_cslot1_fixed, N(chips_ridhero_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 327680, 0, chips_ridhero_cslot1_audiocpu, N(chips_ridhero_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 1048576, 0, chips_ridhero_cslot1_ymsnd_adpcma, N(chips_ridhero_cslot1_ymsnd_adpcma)},
    {"cslot1:ymsnd:adpcmb", 2097152, 0, chips_ridhero_cslot1_ymsnd_adpcmb, N(chips_ridhero_cslot1_ymsnd_adpcmb)},
    {"cslot1:sprites", 2097152, 0, chips_ridhero_cslot1_sprites, N(chips_ridhero_cslot1_sprites)},
};
static const RomLoad chips_ridheroh_cslot1_maincpu[] = {
    {"006-pg1.p1", 0x52445646, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomRegion regions_ridheroh[] = {
    {"cslot1:maincpu", 1048576, 0, chips_ridheroh_cslot1_maincpu, N(chips_ridheroh_cslot1_maincpu)},
    {"mcu", 8192, 0, chips_ridhero_mcu, N(chips_ridhero_mcu)},
    {"cslot1:fixed", 131072, 0, chips_ridhero_cslot1_fixed, N(chips_ridhero_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 327680, 0, chips_ridhero_cslot1_audiocpu, N(chips_ridhero_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 1048576, 0, chips_ridhero_cslot1_ymsnd_adpcma, N(chips_ridhero_cslot1_ymsnd_adpcma)},
    {"cslot1:ymsnd:adpcmb", 2097152, 0, chips_ridhero_cslot1_ymsnd_adpcmb, N(chips_ridhero_cslot1_ymsnd_adpcmb)},
    {"cslot1:sprites", 2097152, 0, chips_ridhero_cslot1_sprites, N(chips_ridhero_cslot1_sprites)},
};
static const RomLoad chips_alpham2_cslot1_maincpu[] = {
    {"007-p1.p1", 0x5b266f47, 524288, 0, 0, 524288, ROM_SWAP16, 0},
    {"007-p2.p2", 0xeb9c1044, 131072, 0, 524288, 131072, ROM_SWAP16, 0},
};
static const RomLoad chips_alpham2_cslot1_fixed[] = {
    {"007-s1.s1", 0x85ec9acf, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_alpham2_cslot1_audiocpu[] = {
    {"007-m1.m1", 0x28dfe2cd, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"007-m1.m1", 0x28dfe2cd, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_alpham2_cslot1_ymsnd_adpcma[] = {
    {"007-v1.v1", 0xcd5db931, 1048576, 0, 0, 1048576, ROM_LINEAR, 0},
    {"007-v2.v2", 0x63e9b574, 1048576, 0, 1048576, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_alpham2_cslot1_sprites[] = {
    {"007-c1.c1", 0x8fba8ff3, 1048576, 0, 0, 1048576, ROM_BYTE16, 0},
    {"007-c2.c2", 0x4dad2945, 1048576, 0, 1, 1048576, ROM_BYTE16, 0},
    {"007-c3.c3", 0x68c2994e, 524288, 0, 2097152, 524288, ROM_BYTE16, 0},
    {"007-c4.c4", 0x7d588349, 524288, 0, 2097153, 524288, ROM_BYTE16, 0},
};
static const RomRegion regions_alpham2[] = {
    {"cslot1:maincpu", 1048576, 0, chips_alpham2_cslot1_maincpu, N(chips_alpham2_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_alpham2_cslot1_fixed, N(chips_alpham2_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_alpham2_cslot1_audiocpu, N(chips_alpham2_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_alpham2_cslot1_ymsnd_adpcma, N(chips_alpham2_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 3145728, 0, chips_alpham2_cslot1_sprites, N(chips_alpham2_cslot1_sprites)},
};
static const RomLoad chips_alpham2p_cslot1_maincpu[] = {
    {"007_p1_faac.p1", 0xc763e52a, 524288, 0, 1, 524288, ROM_BYTE16, 0},
    {"007_p2_1813.p2", 0x7a0b435c, 524288, 0, 0, 524288, ROM_BYTE16, 0},
};
static const RomLoad chips_alpham2p_cslot1_fixed[] = {
    {"007_s1_36f1.s1", 0xefc9ae2e, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_alpham2p_cslot1_audiocpu[] = {
    {"007_m1_9384.m1", 0x5976b464, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"007_m1_9384.m1", 0x5976b464, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_alpham2p_cslot1_ymsnd_adpcma[] = {
    {"007_v11_1bb4.v11", 0x18eaa9e1, 524288, 0, 0, 524288, ROM_LINEAR, 0},
    {"007_v12_c8e8.v12", 0x2487d495, 524288, 0, 524288, 524288, ROM_LINEAR, 0},
    {"007_v13_09fa.v13", 0x25e60f25, 524288, 0, 1048576, 524288, ROM_LINEAR, 0},
    {"007_v21_28c2.v21", 0xac44b75a, 524288, 0, 1572864, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_alpham2p_cslot1_ymsnd_adpcmb[] = {
    {"cslot1:ymsnd:adpcma", 0, 0, 1572864, 0, 524288, ROM_COPY, 0},
};
static const RomLoad chips_alpham2p_cslot1_sprites[] = {
    {"007_c1_210e.c11", 0x24841639, 524288, 0, 0, 524288, ROM_BYTE32, 0},
    {"007_c2_29ae.c12", 0x912763ab, 524288, 0, 2, 524288, ROM_BYTE32, 0},
    {"007_c3_c873.c13", 0x0743bde2, 524288, 0, 1, 524288, ROM_BYTE32, 0},
    {"007_c4_2462.c14", 0x61240212, 524288, 0, 3, 524288, ROM_BYTE32, 0},
    {"007_c5_5f16.c15", 0xcf9f4c53, 524288, 0, 2097152, 524288, ROM_BYTE32, 0},
    {"007_c6_8abc.c16", 0x3d903b19, 524288, 0, 2097154, 524288, ROM_BYTE32, 0},
    {"007_c7_c983.c17", 0xe41e3875, 524288, 0, 2097153, 524288, ROM_BYTE32, 0},
    {"007_c8_b599.c18", 0x4483e2cf, 524288, 0, 2097155, 524288, ROM_BYTE32, 0},
};
static const RomRegion regions_alpham2p[] = {
    {"cslot1:maincpu", 1048576, 0, chips_alpham2p_cslot1_maincpu, N(chips_alpham2p_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_alpham2p_cslot1_fixed, N(chips_alpham2p_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_alpham2p_cslot1_audiocpu, N(chips_alpham2p_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_alpham2p_cslot1_ymsnd_adpcma, N(chips_alpham2p_cslot1_ymsnd_adpcma)},
    {"cslot1:ymsnd:adpcmb", 524288, 0, chips_alpham2p_cslot1_ymsnd_adpcmb, N(chips_alpham2p_cslot1_ymsnd_adpcmb)},
    {"cslot1:sprites", 4194304, 0, chips_alpham2p_cslot1_sprites, N(chips_alpham2p_cslot1_sprites)},
};
static const RomLoad chips_cyberlip_cslot1_maincpu[] = {
    {"010-p1.p1", 0x69a6b42d, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_cyberlip_cslot1_fixed[] = {
    {"010-s1.s1", 0x79a35264, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_cyberlip_cslot1_audiocpu[] = {
    {"010-m1.m1", 0x8be3a078, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"010-m1.m1", 0x8be3a078, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_cyberlip_cslot1_ymsnd_adpcma[] = {
    {"010-v11.v11", 0x90224d22, 524288, 0, 0, 524288, ROM_LINEAR, 0},
    {"010-v12.v12", 0xa0cf1834, 524288, 0, 524288, 524288, ROM_LINEAR, 0},
    {"010-v13.v13", 0xae38bc84, 524288, 0, 1048576, 524288, ROM_LINEAR, 0},
    {"010-v14.v14", 0x70899bd2, 524288, 0, 1572864, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_cyberlip_cslot1_ymsnd_adpcmb[] = {
    {"010-v21.v21", 0x586f4cb2, 524288, 0, 0, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_cyberlip_cslot1_sprites[] = {
    {"010-c1.c1", 0x8bba5113, 524288, 0, 0, 524288, ROM_BYTE16, 0},
    {"010-c2.c2", 0xcbf66432, 524288, 0, 1, 524288, ROM_BYTE16, 0},
    {"010-c3.c3", 0xe4f86efc, 524288, 0, 1048576, 524288, ROM_BYTE16, 0},
    {"010-c4.c4", 0xf7be4674, 524288, 0, 1048577, 524288, ROM_BYTE16, 0},
    {"010-c5.c5", 0xe8076da0, 524288, 0, 2097152, 524288, ROM_BYTE16, 0},
    {"010-c6.c6", 0xc495c567, 524288, 0, 2097153, 524288, ROM_BYTE16, 0},
};
static const RomRegion regions_cyberlip[] = {
    {"cslot1:maincpu", 1048576, 0, chips_cyberlip_cslot1_maincpu, N(chips_cyberlip_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_cyberlip_cslot1_fixed, N(chips_cyberlip_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_cyberlip_cslot1_audiocpu, N(chips_cyberlip_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_cyberlip_cslot1_ymsnd_adpcma, N(chips_cyberlip_cslot1_ymsnd_adpcma)},
    {"cslot1:ymsnd:adpcmb", 524288, 0, chips_cyberlip_cslot1_ymsnd_adpcmb, N(chips_cyberlip_cslot1_ymsnd_adpcmb)},
    {"cslot1:sprites", 3145728, 0, chips_cyberlip_cslot1_sprites, N(chips_cyberlip_cslot1_sprites)},
};
static const RomLoad chips_superspy_cslot1_maincpu[] = {
    {"011-p1.p1", 0xc7f944b5, 524288, 0, 0, 524288, ROM_SWAP16, 0},
    {"sp2.p2", 0x811a4faf, 131072, 0, 524288, 131072, ROM_SWAP16, 0},
};
static const RomLoad chips_superspy_cslot1_fixed[] = {
    {"011-s1.s1", 0xec5fdb96, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_superspy_cslot1_audiocpu[] = {
    {"011-m1.m1", 0xca661f1b, 262144, 0, 0, 262144, ROM_LINEAR, 0},
    {"011-m1.m1", 0xca661f1b, 262144, 0, 65536, 262144, ROM_LINEAR, 0},
};
static const RomLoad chips_superspy_cslot1_ymsnd_adpcma[] = {
    {"011-v11.v11", 0x5c674d5c, 1048576, 0, 0, 1048576, ROM_LINEAR, 0},
    {"011-v12.v12", 0x9f513d5a, 524288, 0, 1048576, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_superspy_cslot1_ymsnd_adpcmb[] = {
    {"011-v21.v21", 0x426cd040, 524288, 0, 0, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_superspy_cslot1_sprites[] = {
    {"011-c1.c1", 0xcae7be57, 1048576, 0, 0, 1048576, ROM_BYTE16, 0},
    {"011-c2.c2", 0x9e29d986, 1048576, 0, 1, 1048576, ROM_BYTE16, 0},
    {"011-c3.c3", 0x14832ff2, 1048576, 0, 2097152, 1048576, ROM_BYTE16, 0},
    {"011-c4.c4", 0xb7f63162, 1048576, 0, 2097153, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_superspy[] = {
    {"cslot1:maincpu", 1048576, 0, chips_superspy_cslot1_maincpu, N(chips_superspy_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_superspy_cslot1_fixed, N(chips_superspy_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 327680, 0, chips_superspy_cslot1_audiocpu, N(chips_superspy_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 1572864, 0, chips_superspy_cslot1_ymsnd_adpcma, N(chips_superspy_cslot1_ymsnd_adpcma)},
    {"cslot1:ymsnd:adpcmb", 524288, 0, chips_superspy_cslot1_ymsnd_adpcmb, N(chips_superspy_cslot1_ymsnd_adpcmb)},
    {"cslot1:sprites", 4194304, 0, chips_superspy_cslot1_sprites, N(chips_superspy_cslot1_sprites)},
};
static const RomLoad chips_mutnat_cslot1_maincpu[] = {
    {"014-p1.p1", 0x6f1699c8, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_mutnat_cslot1_fixed[] = {
    {"014-s1.s1", 0x99419733, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_mutnat_cslot1_audiocpu[] = {
    {"014-m1.m1", 0xb6683092, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"014-m1.m1", 0xb6683092, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_mutnat_cslot1_ymsnd_adpcma[] = {
    {"014-v1.v1", 0x25419296, 1048576, 0, 0, 1048576, ROM_LINEAR, 0},
    {"014-v2.v2", 0x0de53d5e, 1048576, 0, 1048576, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_mutnat_cslot1_sprites[] = {
    {"014-c1.c1", 0x5e4381bf, 1048576, 0, 0, 1048576, ROM_BYTE16, 0},
    {"014-c2.c2", 0x69ba4e18, 1048576, 0, 1, 1048576, ROM_BYTE16, 0},
    {"014-c3.c3", 0x890327d5, 1048576, 0, 2097152, 1048576, ROM_BYTE16, 0},
    {"014-c4.c4", 0xe4002651, 1048576, 0, 2097153, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_mutnat[] = {
    {"cslot1:maincpu", 1048576, 0, chips_mutnat_cslot1_maincpu, N(chips_mutnat_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_mutnat_cslot1_fixed, N(chips_mutnat_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_mutnat_cslot1_audiocpu, N(chips_mutnat_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_mutnat_cslot1_ymsnd_adpcma, N(chips_mutnat_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 4194304, 0, chips_mutnat_cslot1_sprites, N(chips_mutnat_cslot1_sprites)},
};
static const RomLoad chips_kotm_cslot1_maincpu[] = {
    {"016-p1.p1", 0x1b818731, 524288, 0, 0, 524288, ROM_SWAP16, 0},
    {"016-p2.p2", 0x12afdc2b, 131072, 0, 524288, 131072, ROM_SWAP16, 0},
};
static const RomLoad chips_kotm_cslot1_fixed[] = {
    {"016-s1.s1", 0x1a2eeeb3, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_kotm_cslot1_audiocpu[] = {
    {"016-m1.m1", 0x9da9ca10, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"016-m1.m1", 0x9da9ca10, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_kotm_cslot1_ymsnd_adpcma[] = {
    {"016-v1.v1", 0x86c0a502, 1048576, 0, 0, 1048576, ROM_LINEAR, 0},
    {"016-v2.v2", 0x5bc23ec5, 1048576, 0, 1048576, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_kotm_cslot1_sprites[] = {
    {"016-c1.c1", 0x71471c25, 1048576, 0, 0, 1048576, ROM_BYTE16, 0},
    {"016-c2.c2", 0x320db048, 1048576, 0, 1, 1048576, ROM_BYTE16, 0},
    {"016-c3.c3", 0x98de7995, 1048576, 0, 2097152, 1048576, ROM_BYTE16, 0},
    {"016-c4.c4", 0x070506e2, 1048576, 0, 2097153, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_kotm[] = {
    {"cslot1:maincpu", 1048576, 0, chips_kotm_cslot1_maincpu, N(chips_kotm_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kotm_cslot1_fixed, N(chips_kotm_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_kotm_cslot1_audiocpu, N(chips_kotm_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_kotm_cslot1_ymsnd_adpcma, N(chips_kotm_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 4194304, 0, chips_kotm_cslot1_sprites, N(chips_kotm_cslot1_sprites)},
};
static const RomLoad chips_kotmh_cslot1_maincpu[] = {
    {"016-hp1.p1", 0xb774621e, 524288, 0, 0, 524288, ROM_SWAP16, 0},
    {"016-p2.p2", 0x12afdc2b, 131072, 0, 524288, 131072, ROM_SWAP16, 0},
};
static const RomRegion regions_kotmh[] = {
    {"cslot1:maincpu", 1048576, 0, chips_kotmh_cslot1_maincpu, N(chips_kotmh_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kotm_cslot1_fixed, N(chips_kotm_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_kotm_cslot1_audiocpu, N(chips_kotm_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_kotm_cslot1_ymsnd_adpcma, N(chips_kotm_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 4194304, 0, chips_kotm_cslot1_sprites, N(chips_kotm_cslot1_sprites)},
};
static const RomLoad chips_sengoku_cslot1_maincpu[] = {
    {"017-p1.p1", 0xf8a63983, 524288, 0, 0, 524288, ROM_SWAP16, 0},
    {"017-p2.p2", 0x3024bbb3, 131072, 0, 524288, 131072, ROM_SWAP16, 0},
};
static const RomLoad chips_sengoku_cslot1_fixed[] = {
    {"017-s1.s1", 0xb246204d, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_sengoku_cslot1_audiocpu[] = {
    {"017-m1.m1", 0x9b4f34c6, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"017-m1.m1", 0x9b4f34c6, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_sengoku_cslot1_ymsnd_adpcma[] = {
    {"017-v1.v1", 0x23663295, 1048576, 0, 0, 1048576, ROM_LINEAR, 0},
    {"017-v2.v2", 0xf61e6765, 1048576, 0, 1048576, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_sengoku_cslot1_sprites[] = {
    {"017-c1.c1", 0xb4eb82a1, 1048576, 0, 0, 1048576, ROM_BYTE16, 0},
    {"017-c2.c2", 0xd55c550d, 1048576, 0, 1, 1048576, ROM_BYTE16, 0},
    {"017-c3.c3", 0xed51ef65, 1048576, 0, 2097152, 1048576, ROM_BYTE16, 0},
    {"017-c4.c4", 0xf4f3c9cb, 1048576, 0, 2097153, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_sengoku[] = {
    {"cslot1:maincpu", 1048576, 0, chips_sengoku_cslot1_maincpu, N(chips_sengoku_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_sengoku_cslot1_fixed, N(chips_sengoku_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_sengoku_cslot1_audiocpu, N(chips_sengoku_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_sengoku_cslot1_ymsnd_adpcma, N(chips_sengoku_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 4194304, 0, chips_sengoku_cslot1_sprites, N(chips_sengoku_cslot1_sprites)},
};
static const RomLoad chips_sengokuh_cslot1_maincpu[] = {
    {"017-hp1.p1", 0x33eccae0, 524288, 0, 0, 524288, ROM_SWAP16, 0},
    {"017-p2.p2", 0x3024bbb3, 131072, 0, 524288, 131072, ROM_SWAP16, 0},
};
static const RomRegion regions_sengokuh[] = {
    {"cslot1:maincpu", 1048576, 0, chips_sengokuh_cslot1_maincpu, N(chips_sengokuh_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_sengoku_cslot1_fixed, N(chips_sengoku_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_sengoku_cslot1_audiocpu, N(chips_sengoku_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_sengoku_cslot1_ymsnd_adpcma, N(chips_sengoku_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 4194304, 0, chips_sengoku_cslot1_sprites, N(chips_sengoku_cslot1_sprites)},
};
static const RomLoad chips_burningf_cslot1_maincpu[] = {
    {"018-p1.p1", 0x4092c8db, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_burningf_cslot1_fixed[] = {
    {"018-s1.s1", 0x6799ea0d, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_burningf_cslot1_audiocpu[] = {
    {"018-m1.m1", 0x0c939ee2, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"018-m1.m1", 0x0c939ee2, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_burningf_cslot1_ymsnd_adpcma[] = {
    {"018-v1.v1", 0x508c9ffc, 1048576, 0, 0, 1048576, ROM_LINEAR, 0},
    {"018-v2.v2", 0x854ef277, 1048576, 0, 1048576, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_burningf_cslot1_sprites[] = {
    {"018-c1.c1", 0x25a25e9b, 1048576, 0, 0, 1048576, ROM_BYTE16, 0},
    {"018-c2.c2", 0xd4378876, 1048576, 0, 1, 1048576, ROM_BYTE16, 0},
    {"018-c3.c3", 0x862b60da, 1048576, 0, 2097152, 1048576, ROM_BYTE16, 0},
    {"018-c4.c4", 0xe2e0aff7, 1048576, 0, 2097153, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_burningf[] = {
    {"cslot1:maincpu", 1048576, 0, chips_burningf_cslot1_maincpu, N(chips_burningf_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_burningf_cslot1_fixed, N(chips_burningf_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_burningf_cslot1_audiocpu, N(chips_burningf_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_burningf_cslot1_ymsnd_adpcma, N(chips_burningf_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 4194304, 0, chips_burningf_cslot1_sprites, N(chips_burningf_cslot1_sprites)},
};
static const RomLoad chips_burningfh_cslot1_maincpu[] = {
    {"018-hp1.p1", 0xddffcbf4, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomRegion regions_burningfh[] = {
    {"cslot1:maincpu", 1048576, 0, chips_burningfh_cslot1_maincpu, N(chips_burningfh_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_burningf_cslot1_fixed, N(chips_burningf_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_burningf_cslot1_audiocpu, N(chips_burningf_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_burningf_cslot1_ymsnd_adpcma, N(chips_burningf_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 4194304, 0, chips_burningf_cslot1_sprites, N(chips_burningf_cslot1_sprites)},
};
static const RomLoad chips_burningfpa_cslot1_maincpu[] = {
    {"018_p1_1f28.podd", 0xf7d15752, 524288, 0, 1, 524288, ROM_BYTE16, 0},
    {"018_p2_3217.peven", 0xffae22fb, 524288, 0, 0, 524288, ROM_BYTE16, 0},
};
static const RomLoad chips_burningfpa_cslot1_fixed[] = {
    {"018_s1_4491.s1", 0x6799ea0d, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_burningfpa_cslot1_audiocpu[] = {
    {"018_m1_d13e.m1", 0x2b0c0415, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"018_m1_d13e.m1", 0x2b0c0415, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_burningfpa_cslot1_ymsnd_adpcma[] = {
    {"018_v11_6c00.v11", 0xb55b9670, 524288, 0, 0, 524288, ROM_LINEAR, 0},
    {"018_v12_8146.v12", 0xa0bcf260, 524288, 0, 524288, 524288, ROM_LINEAR, 0},
    {"018_v13_b813.v13", 0x270f4707, 524288, 0, 1048576, 524288, ROM_LINEAR, 0},
    {"018_v24_22ee.v24", 0x924e3d69, 524288, 0, 1572864, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_burningfpa_cslot1_sprites[] = {
    {"018_c1_2505.c1", 0x3a441c6a, 524288, 0, 0, 524288, ROM_BYTE32, 0},
    {"018_c2_3f55.c2", 0xbb72404b, 524288, 0, 2, 524288, ROM_BYTE32, 0},
    {"018_c3_a20d.c3", 0x87bffd2f, 524288, 0, 1, 524288, ROM_BYTE32, 0},
    {"018_c4_c6e1.c4", 0x33803163, 524288, 0, 3, 524288, ROM_BYTE32, 0},
    {"018_c5_2cd1.c5", 0x74391952, 524288, 0, 2097152, 524288, ROM_BYTE32, 0},
    {"018_c6_8135.c6", 0x95e220e6, 524288, 0, 2097154, 524288, ROM_BYTE32, 0},
    {"018_c7_d009.c7", 0x41326c0d, 524288, 0, 2097153, 524288, ROM_BYTE32, 0},
    {"018_c8_dc63.c8", 0xed3b1f04, 524288, 0, 2097155, 524288, ROM_BYTE32, 0},
};
static const RomRegion regions_burningfpa[] = {
    {"cslot1:maincpu", 1048576, 0, chips_burningfpa_cslot1_maincpu, N(chips_burningfpa_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_burningfpa_cslot1_fixed, N(chips_burningfpa_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_burningfpa_cslot1_audiocpu, N(chips_burningfpa_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_burningfpa_cslot1_ymsnd_adpcma, N(chips_burningfpa_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 4194304, 0, chips_burningfpa_cslot1_sprites, N(chips_burningfpa_cslot1_sprites)},
};
static const RomLoad chips_burningfpb_cslot1_maincpu[] = {
    {"p1.bin", 0xf05ce157, 524288, 0, 1, 524288, ROM_BYTE16, 0},
    {"p2.bin", 0x768ddc90, 524288, 0, 0, 524288, ROM_BYTE16, 0},
};
static const RomLoad chips_burningfpb_cslot1_fixed[] = {
    {"s1.bin", 0x3effc183, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_burningfpb_cslot1_audiocpu[] = {
    {"m1.bin", 0x3031af09, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"m1.bin", 0x3031af09, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_burningfpb_cslot1_ymsnd_adpcma[] = {
    {"v11.bin", 0x20b40b70, 524288, 0, 0, 524288, ROM_LINEAR, 0},
    {"v12.bin", 0xa0bcf260, 524288, 0, 524288, 524288, ROM_LINEAR, 0},
    {"v13.bin", 0xa4e0e58a, 524288, 0, 1048576, 524288, ROM_LINEAR, 0},
    {"v24-bad.bin", 0x4389e65a, 524288, 0, 1572864, 524288, ROM_LINEAR, 0},
    {"018_v24_22ee.v24", 0x924e3d69, 524288, 0, 1572864, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_burningfpb_cslot1_sprites[] = {
    {"c1.bin", 0x8fd6a9bb, 524288, 0, 0, 524288, ROM_BYTE32, 0},
    {"c2.bin", 0x7c3464b8, 524288, 0, 2, 524288, ROM_BYTE32, 0},
    {"c3.bin", 0x0ac8f1be, 524288, 0, 1, 524288, ROM_BYTE32, 0},
    {"c4.bin", 0x3af6b235, 524288, 0, 3, 524288, ROM_BYTE32, 0},
    {"c5.bin", 0x707205ab, 524288, 0, 2097152, 524288, ROM_BYTE32, 0},
    {"c6.bin", 0x10d0d2cf, 524288, 0, 2097154, 524288, ROM_BYTE32, 0},
    {"c7.bin", 0xdef06900, 524288, 0, 2097153, 524288, ROM_BYTE32, 0},
    {"c8.bin", 0x6fdc1691, 524288, 0, 2097155, 524288, ROM_BYTE32, 0},
};
static const RomRegion regions_burningfpb[] = {
    {"cslot1:maincpu", 1048576, 0, chips_burningfpb_cslot1_maincpu, N(chips_burningfpb_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_burningfpb_cslot1_fixed, N(chips_burningfpb_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_burningfpb_cslot1_audiocpu, N(chips_burningfpb_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_burningfpb_cslot1_ymsnd_adpcma, N(chips_burningfpb_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 4194304, 0, chips_burningfpb_cslot1_sprites, N(chips_burningfpb_cslot1_sprites)},
};
static const RomLoad chips_burningfp_cslot1_maincpu[] = {
    {"018_p1_9397.p1", 0x5b4032e7, 524288, 0, 1, 524288, ROM_BYTE16, 0},
    {"018_p2_e335.p2", 0x78762f68, 524288, 0, 0, 524288, ROM_BYTE16, 0},
};
static const RomLoad chips_burningfp_cslot1_fixed[] = {
    {"018_s1_9899.s1", 0xf3d130e8, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_burningfp_cslot1_audiocpu[] = {
    {"018_m1_4586.m1", 0x470dd5d4, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"018_m1_4586.m1", 0x470dd5d4, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_burningfp_cslot1_ymsnd_adpcma[] = {
    {"018_v11_56ac.v11", 0xdc07ea3c, 524288, 0, 0, 524288, ROM_LINEAR, 0},
    {"018_v12_db95.v12", 0xf1ae637c, 524288, 0, 524288, 524288, ROM_LINEAR, 0},
    {"018_v21_98dd.v21", 0x9f3b4eda, 524288, 0, 1048576, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_burningfp_cslot1_ymsnd_adpcmb[] = {
    {"cslot1:ymsnd:adpcma", 0, 0, 1048576, 0, 524288, ROM_COPY, 0},
};
static const RomLoad chips_burningfp_cslot1_sprites[] = {
    {"018_c1_ba06.c11", 0x6569018b, 524288, 0, 0, 524288, ROM_BYTE32, 0},
    {"018_c2_d534.c12", 0x6949b501, 524288, 0, 2, 524288, ROM_BYTE32, 0},
    {"018_c3_9d70.c13", 0x410f653b, 524288, 0, 1, 524288, ROM_BYTE32, 0},
    {"018_c4_bf9d.c14", 0xd43bf2a5, 524288, 0, 3, 524288, ROM_BYTE32, 0},
    {"018_c5_ac9d.c15", 0x837d09d3, 524288, 0, 2097152, 524288, ROM_BYTE32, 0},
    {"018_c6_d2a5.c16", 0x5fee51e7, 524288, 0, 2097154, 524288, ROM_BYTE32, 0},
    {"018_c7_d568.c17", 0x0f3f0823, 524288, 0, 2097153, 524288, ROM_BYTE32, 0},
    {"018_c8_d256.c18", 0x67cc9e34, 524288, 0, 2097155, 524288, ROM_BYTE32, 0},
};
static const RomRegion regions_burningfp[] = {
    {"cslot1:maincpu", 1048576, 0, chips_burningfp_cslot1_maincpu, N(chips_burningfp_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_burningfp_cslot1_fixed, N(chips_burningfp_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_burningfp_cslot1_audiocpu, N(chips_burningfp_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_burningfp_cslot1_ymsnd_adpcma, N(chips_burningfp_cslot1_ymsnd_adpcma)},
    {"cslot1:ymsnd:adpcmb", 524288, 0, chips_burningfp_cslot1_ymsnd_adpcmb, N(chips_burningfp_cslot1_ymsnd_adpcmb)},
    {"cslot1:sprites", 4194304, 0, chips_burningfp_cslot1_sprites, N(chips_burningfp_cslot1_sprites)},
};
static const RomLoad chips_lbowling_cslot1_maincpu[] = {
    {"019-p1.p1", 0xa2de8445, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_lbowling_mcu[] = {
    {"hd6301v1p_k78.com", 0x0, 4096, 0, 0, 4096, ROM_UNDUMPED, 0},
};
static const RomLoad chips_lbowling_cslot1_fixed[] = {
    {"019-s1.s1", 0x5fcdc0ed, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_lbowling_cslot1_audiocpu[] = {
    {"019-m1.m1", 0xd568c17d, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"019-m1.m1", 0xd568c17d, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_lbowling_cslot1_ymsnd_adpcma[] = {
    {"019-v11.v11", 0x0fb74872, 524288, 0, 0, 524288, ROM_LINEAR, 0},
    {"019-v12.v12", 0x029faa57, 524288, 0, 524288, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_lbowling_cslot1_ymsnd_adpcmb[] = {
    {"019-v21.v21", 0x2efd5ada, 524288, 0, 0, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_lbowling_cslot1_sprites[] = {
    {"019-c1.c1", 0x4ccdef18, 524288, 0, 0, 524288, ROM_BYTE16, 0},
    {"019-c2.c2", 0xd4dd0802, 524288, 0, 1, 524288, ROM_BYTE16, 0},
};
static const RomRegion regions_lbowling[] = {
    {"cslot1:maincpu", 1048576, 0, chips_lbowling_cslot1_maincpu, N(chips_lbowling_cslot1_maincpu)},
    {"mcu", 4096, 0, chips_lbowling_mcu, N(chips_lbowling_mcu)},
    {"cslot1:fixed", 131072, 0, chips_lbowling_cslot1_fixed, N(chips_lbowling_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_lbowling_cslot1_audiocpu, N(chips_lbowling_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 1048576, 0, chips_lbowling_cslot1_ymsnd_adpcma, N(chips_lbowling_cslot1_ymsnd_adpcma)},
    {"cslot1:ymsnd:adpcmb", 524288, 0, chips_lbowling_cslot1_ymsnd_adpcmb, N(chips_lbowling_cslot1_ymsnd_adpcmb)},
    {"cslot1:sprites", 1048576, 0, chips_lbowling_cslot1_sprites, N(chips_lbowling_cslot1_sprites)},
};
static const RomLoad chips_gpilots_cslot1_maincpu[] = {
    {"020-p1.p1", 0xe6f2fe64, 524288, 0, 0, 524288, ROM_SWAP16, 0},
    {"020-p2.p2", 0xedcb22ac, 131072, 0, 524288, 131072, ROM_SWAP16, 0},
};
static const RomLoad chips_gpilots_cslot1_fixed[] = {
    {"020-s1.s1", 0xa6d83d53, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_gpilots_cslot1_audiocpu[] = {
    {"020-m1.m1", 0x48409377, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"020-m1.m1", 0x48409377, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_gpilots_cslot1_ymsnd_adpcma[] = {
    {"020-v11.v11", 0x1b526c8b, 1048576, 0, 0, 1048576, ROM_LINEAR, 0},
    {"020-v12.v12", 0x4a9e6f03, 524288, 0, 1048576, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_gpilots_cslot1_ymsnd_adpcmb[] = {
    {"020-v21.v21", 0x7abf113d, 524288, 0, 0, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_gpilots_cslot1_sprites[] = {
    {"020-c1.c1", 0xbd6fe78e, 1048576, 0, 0, 1048576, ROM_BYTE16, 0},
    {"020-c2.c2", 0x5f4a925c, 1048576, 0, 1, 1048576, ROM_BYTE16, 0},
    {"020-c3.c3", 0xd1e42fd0, 1048576, 0, 2097152, 1048576, ROM_BYTE16, 0},
    {"020-c4.c4", 0xedde439b, 1048576, 0, 2097153, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_gpilots[] = {
    {"cslot1:maincpu", 1048576, 0, chips_gpilots_cslot1_maincpu, N(chips_gpilots_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_gpilots_cslot1_fixed, N(chips_gpilots_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_gpilots_cslot1_audiocpu, N(chips_gpilots_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 1572864, 0, chips_gpilots_cslot1_ymsnd_adpcma, N(chips_gpilots_cslot1_ymsnd_adpcma)},
    {"cslot1:ymsnd:adpcmb", 524288, 0, chips_gpilots_cslot1_ymsnd_adpcmb, N(chips_gpilots_cslot1_ymsnd_adpcmb)},
    {"cslot1:sprites", 4194304, 0, chips_gpilots_cslot1_sprites, N(chips_gpilots_cslot1_sprites)},
};
static const RomLoad chips_gpilotsh_cslot1_maincpu[] = {
    {"020-hp1.p1", 0x7cdb01ce, 524288, 0, 0, 524288, ROM_SWAP16, 0},
    {"020-p2.p2", 0xedcb22ac, 131072, 0, 524288, 131072, ROM_SWAP16, 0},
};
static const RomRegion regions_gpilotsh[] = {
    {"cslot1:maincpu", 1048576, 0, chips_gpilotsh_cslot1_maincpu, N(chips_gpilotsh_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_gpilots_cslot1_fixed, N(chips_gpilots_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_gpilots_cslot1_audiocpu, N(chips_gpilots_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 1572864, 0, chips_gpilots_cslot1_ymsnd_adpcma, N(chips_gpilots_cslot1_ymsnd_adpcma)},
    {"cslot1:ymsnd:adpcmb", 524288, 0, chips_gpilots_cslot1_ymsnd_adpcmb, N(chips_gpilots_cslot1_ymsnd_adpcmb)},
    {"cslot1:sprites", 4194304, 0, chips_gpilots_cslot1_sprites, N(chips_gpilots_cslot1_sprites)},
};
static const RomLoad chips_gpilotsp_cslot1_maincpu[] = {
    {"p1", 0xc42125b4, 524288, 0, 1, 524288, ROM_BYTE16, 0},
    {"p2", 0x5a4db1f3, 524288, 0, 0, 524288, ROM_BYTE16, 0},
};
static const RomLoad chips_gpilotsp_cslot1_fixed[] = {
    {"s1", 0xa6d83d53, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_gpilotsp_cslot1_audiocpu[] = {
    {"m1", 0x32a108cf, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"m1", 0x32a108cf, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_gpilotsp_cslot1_ymsnd_adpcma[] = {
    {"v11", 0x8cc44140, 524288, 0, 0, 524288, ROM_LINEAR, 0},
    {"v12", 0x415c61cd, 524288, 0, 524288, 524288, ROM_LINEAR, 0},
    {"v13", 0x4a9e6f03, 524288, 0, 1048576, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_gpilotsp_cslot1_ymsnd_adpcmb[] = {
    {"v21", 0x7abf113d, 524288, 0, 0, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_gpilotsp_cslot1_sprites[] = {
    {"c11", 0x7a5158b3, 524288, 0, 0, 524288, ROM_BYTE32, 0},
    {"c12", 0x41e67a5a, 524288, 0, 2, 524288, ROM_BYTE32, 0},
    {"c13", 0x5f80c0d0, 524288, 0, 1, 524288, ROM_BYTE32, 0},
    {"c14", 0x61227b93, 524288, 0, 3, 524288, ROM_BYTE32, 0},
    {"c15", 0x96de9bb5, 524288, 0, 2097152, 524288, ROM_BYTE32, 0},
    {"c16", 0x2b904c85, 524288, 0, 2097154, 524288, ROM_BYTE32, 0},
    {"c17", 0xc0d7517d, 524288, 0, 2097153, 524288, ROM_BYTE32, 0},
    {"c18", 0x75569e35, 524288, 0, 2097155, 524288, ROM_BYTE32, 0},
};
static const RomRegion regions_gpilotsp[] = {
    {"cslot1:maincpu", 1048576, 0, chips_gpilotsp_cslot1_maincpu, N(chips_gpilotsp_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_gpilotsp_cslot1_fixed, N(chips_gpilotsp_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_gpilotsp_cslot1_audiocpu, N(chips_gpilotsp_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 1572864, 0, chips_gpilotsp_cslot1_ymsnd_adpcma, N(chips_gpilotsp_cslot1_ymsnd_adpcma)},
    {"cslot1:ymsnd:adpcmb", 524288, 0, chips_gpilotsp_cslot1_ymsnd_adpcmb, N(chips_gpilotsp_cslot1_ymsnd_adpcmb)},
    {"cslot1:sprites", 4194304, 0, chips_gpilotsp_cslot1_sprites, N(chips_gpilotsp_cslot1_sprites)},
};
static const RomLoad chips_joyjoy_cslot1_maincpu[] = {
    {"021-p1.p1", 0x39c3478f, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_joyjoy_cslot1_fixed[] = {
    {"021-s1.s1", 0x6956d778, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_joyjoy_cslot1_audiocpu[] = {
    {"021-m1.m1", 0x5a4be5e8, 262144, 0, 0, 262144, ROM_LINEAR, 0},
    {"021-m1.m1", 0x5a4be5e8, 262144, 0, 65536, 262144, ROM_LINEAR, 0},
};
static const RomLoad chips_joyjoy_cslot1_ymsnd_adpcma[] = {
    {"021-v11.v11", 0x66c1e5c4, 524288, 0, 0, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_joyjoy_cslot1_ymsnd_adpcmb[] = {
    {"021-v21.v21", 0x8ed20a86, 524288, 0, 0, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_joyjoy_cslot1_sprites[] = {
    {"021-c1.c1", 0x509250ec, 524288, 0, 0, 524288, ROM_BYTE16, 0},
    {"021-c2.c2", 0x09ed5258, 524288, 0, 1, 524288, ROM_BYTE16, 0},
};
static const RomRegion regions_joyjoy[] = {
    {"cslot1:maincpu", 1048576, 0, chips_joyjoy_cslot1_maincpu, N(chips_joyjoy_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_joyjoy_cslot1_fixed, N(chips_joyjoy_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 327680, 0, chips_joyjoy_cslot1_audiocpu, N(chips_joyjoy_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 524288, 0, chips_joyjoy_cslot1_ymsnd_adpcma, N(chips_joyjoy_cslot1_ymsnd_adpcma)},
    {"cslot1:ymsnd:adpcmb", 524288, 0, chips_joyjoy_cslot1_ymsnd_adpcmb, N(chips_joyjoy_cslot1_ymsnd_adpcmb)},
    {"cslot1:sprites", 1048576, 0, chips_joyjoy_cslot1_sprites, N(chips_joyjoy_cslot1_sprites)},
};
static const RomLoad chips_quizdais_cslot1_maincpu[] = {
    {"023-p1.p1", 0xc488fda3, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_quizdais_cslot1_fixed[] = {
    {"023-s1.s1", 0xac31818a, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_quizdais_cslot1_audiocpu[] = {
    {"023-m1.m1", 0x2a2105e0, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"023-m1.m1", 0x2a2105e0, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_quizdais_cslot1_ymsnd_adpcma[] = {
    {"023-v1.v1", 0xa53e5bd3, 1048576, 0, 0, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_quizdais_cslot1_sprites[] = {
    {"023-c1.c1", 0x2999535a, 1048576, 0, 0, 1048576, ROM_BYTE16, 0},
    {"023-c2.c2", 0x876a99e6, 1048576, 0, 1, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_quizdais[] = {
    {"cslot1:maincpu", 1048576, 0, chips_quizdais_cslot1_maincpu, N(chips_quizdais_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_quizdais_cslot1_fixed, N(chips_quizdais_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_quizdais_cslot1_audiocpu, N(chips_quizdais_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 1048576, 0, chips_quizdais_cslot1_ymsnd_adpcma, N(chips_quizdais_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 2097152, 0, chips_quizdais_cslot1_sprites, N(chips_quizdais_cslot1_sprites)},
};
static const RomLoad chips_quizdaisk_cslot1_maincpu[] = {
    {"123-p1.p1", 0xa6f35eae, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_quizdaisk_cslot1_fixed[] = {
    {"123-s1.s1", 0x53de938a, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_quizdaisk_cslot1_audiocpu[] = {
    {"123-m1.m1", 0xd67f53f9, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"123-m1.m1", 0xd67f53f9, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_quizdaisk_cslot1_ymsnd_adpcma[] = {
    {"123-v1.v1", 0x986f4af9, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_quizdaisk_cslot1_sprites[] = {
    {"123-c1.c1", 0xe579a606, 1048576, 0, 0, 1048576, ROM_BYTE16, 0},
    {"123-c2.c2", 0xe182c837, 1048576, 0, 1, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_quizdaisk[] = {
    {"cslot1:maincpu", 1048576, 0, chips_quizdaisk_cslot1_maincpu, N(chips_quizdaisk_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_quizdaisk_cslot1_fixed, N(chips_quizdaisk_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_quizdaisk_cslot1_audiocpu, N(chips_quizdaisk_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_quizdaisk_cslot1_ymsnd_adpcma, N(chips_quizdaisk_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 2097152, 0, chips_quizdaisk_cslot1_sprites, N(chips_quizdaisk_cslot1_sprites)},
};
static const RomLoad chips_lresort_cslot1_maincpu[] = {
    {"024-p1.p1", 0x89c4ab97, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_lresort_cslot1_fixed[] = {
    {"024-s1.s1", 0x5cef5cc6, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_lresort_cslot1_audiocpu[] = {
    {"024-m1.m1", 0xcec19742, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"024-m1.m1", 0xcec19742, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_lresort_cslot1_ymsnd_adpcma[] = {
    {"024-v1.v1", 0xefdfa063, 1048576, 0, 0, 1048576, ROM_LINEAR, 0},
    {"024-v2.v2", 0x3c7997c0, 1048576, 0, 1048576, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_lresort_cslot1_sprites[] = {
    {"024-c1.c1", 0x3617c2dc, 1048576, 0, 0, 1048576, ROM_BYTE16, 0},
    {"024-c2.c2", 0x3f0a7fd8, 1048576, 0, 1, 1048576, ROM_BYTE16, 0},
    {"024-c3.c3", 0xe9f745f8, 524288, 0, 2097152, 524288, ROM_BYTE16, 0},
    {"024-c4.c4", 0x7382fefb, 524288, 0, 2097153, 524288, ROM_BYTE16, 0},
};
static const RomRegion regions_lresort[] = {
    {"cslot1:maincpu", 1048576, 0, chips_lresort_cslot1_maincpu, N(chips_lresort_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_lresort_cslot1_fixed, N(chips_lresort_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_lresort_cslot1_audiocpu, N(chips_lresort_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_lresort_cslot1_ymsnd_adpcma, N(chips_lresort_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 3145728, 0, chips_lresort_cslot1_sprites, N(chips_lresort_cslot1_sprites)},
};
static const RomLoad chips_lresortp_cslot1_maincpu[] = {
    {"024_p1_5937.podd", 0x8e6008ee, 524288, 0, 1, 524288, ROM_BYTE16, 0},
    {"024_p2_8d37.peven", 0x6d9ee90f, 524288, 0, 0, 524288, ROM_BYTE16, 0},
};
static const RomLoad chips_lresortp_cslot1_fixed[] = {
    {"024_s1_22fe.s1", 0x5cef5cc6, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_lresortp_cslot1_audiocpu[] = {
    {"024_m1_fc7a.m1", 0x22122875, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"024_m1_fc7a.m1", 0x22122875, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_lresortp_cslot1_ymsnd_adpcma[] = {
    {"024_v11_b085.v11", 0x0722da38, 524288, 0, 0, 524288, ROM_LINEAR, 0},
    {"024_v12_d3b7.v12", 0x670ce3ec, 524288, 0, 524288, 524288, ROM_LINEAR, 0},
    {"024_v13_a31e.v13", 0x2e39462b, 524288, 0, 1048576, 524288, ROM_LINEAR, 0},
    {"024_v24_2f0f.v24", 0x7944754f, 524288, 0, 1572864, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_lresortp_cslot1_sprites[] = {
    {"024_c1_b764.c1", 0x677749ec, 524288, 0, 0, 524288, ROM_BYTE32, 0},
    {"024_c2_1951.c2", 0x104d7b59, 524288, 0, 2, 524288, ROM_BYTE32, 0},
    {"024_c3_0f63.c3", 0xb0965a74, 524288, 0, 1, 524288, ROM_BYTE32, 0},
    {"024_c4_c5b5.c4", 0xdcfc3860, 524288, 0, 3, 524288, ROM_BYTE32, 0},
    {"024_c5_dd03.c5", 0x50322397, 524288, 0, 2097152, 524288, ROM_BYTE32, 0},
    {"024_c6_c81a.c6", 0xc3c93894, 524288, 0, 2097154, 524288, ROM_BYTE32, 0},
    {"024_c7_5edc.c7", 0x21faf72b, 524288, 0, 2097153, 524288, ROM_BYTE32, 0},
    {"024_c8_0850.c8", 0xfb57217b, 524288, 0, 2097155, 524288, ROM_BYTE32, 0},
};
static const RomRegion regions_lresortp[] = {
    {"cslot1:maincpu", 1048576, 0, chips_lresortp_cslot1_maincpu, N(chips_lresortp_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_lresortp_cslot1_fixed, N(chips_lresortp_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_lresortp_cslot1_audiocpu, N(chips_lresortp_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_lresortp_cslot1_ymsnd_adpcma, N(chips_lresortp_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 4194304, 0, chips_lresortp_cslot1_sprites, N(chips_lresortp_cslot1_sprites)},
};
static const RomLoad chips_eightman_cslot1_maincpu[] = {
    {"025-p1.p1", 0x43344cb0, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_eightman_cslot1_fixed[] = {
    {"025-s1.s1", 0xa402202b, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_eightman_cslot1_audiocpu[] = {
    {"025-m1.m1", 0x9927034c, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"025-m1.m1", 0x9927034c, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_eightman_cslot1_ymsnd_adpcma[] = {
    {"025-v1.v1", 0x4558558a, 1048576, 0, 0, 1048576, ROM_LINEAR, 0},
    {"025-v2.v2", 0xc5e052e9, 1048576, 0, 1048576, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_eightman_cslot1_sprites[] = {
    {"025-c1.c1", 0x555e16a4, 1048576, 0, 0, 1048576, ROM_BYTE16, 0},
    {"025-c2.c2", 0xe1ee51c3, 1048576, 0, 1, 1048576, ROM_BYTE16, 0},
    {"025-c3.c3", 0x0923d5b0, 524288, 0, 2097152, 524288, ROM_BYTE16, 0},
    {"025-c4.c4", 0xe3eca67b, 524288, 0, 2097153, 524288, ROM_BYTE16, 0},
};
static const RomRegion regions_eightman[] = {
    {"cslot1:maincpu", 1048576, 0, chips_eightman_cslot1_maincpu, N(chips_eightman_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_eightman_cslot1_fixed, N(chips_eightman_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_eightman_cslot1_audiocpu, N(chips_eightman_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_eightman_cslot1_ymsnd_adpcma, N(chips_eightman_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 3145728, 0, chips_eightman_cslot1_sprites, N(chips_eightman_cslot1_sprites)},
};
static const RomLoad chips_legendos_cslot1_maincpu[] = {
    {"029-p1.p1", 0x9d563f19, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_legendos_cslot1_fixed[] = {
    {"029-s1.s1", 0xbcd502f0, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_legendos_cslot1_audiocpu[] = {
    {"029-m1.m1", 0x6f2843f0, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"029-m1.m1", 0x6f2843f0, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_legendos_cslot1_ymsnd_adpcma[] = {
    {"029-v1.v1", 0x85065452, 1048576, 0, 0, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_legendos_cslot1_sprites[] = {
    {"029-c1.c1", 0x2f5ab875, 1048576, 0, 0, 1048576, ROM_BYTE16, 0},
    {"029-c2.c2", 0x318b2711, 1048576, 0, 1, 1048576, ROM_BYTE16, 0},
    {"029-c3.c3", 0x6bc52cb2, 1048576, 0, 2097152, 1048576, ROM_BYTE16, 0},
    {"029-c4.c4", 0x37ef298c, 1048576, 0, 2097153, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_legendos[] = {
    {"cslot1:maincpu", 1048576, 0, chips_legendos_cslot1_maincpu, N(chips_legendos_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_legendos_cslot1_fixed, N(chips_legendos_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_legendos_cslot1_audiocpu, N(chips_legendos_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 1048576, 0, chips_legendos_cslot1_ymsnd_adpcma, N(chips_legendos_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 4194304, 0, chips_legendos_cslot1_sprites, N(chips_legendos_cslot1_sprites)},
};
static const RomLoad chips_2020bb_cslot1_maincpu[] = {
    {"030-p1.p1", 0xd396c9cb, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_2020bb_cslot1_fixed[] = {
    {"030-s1.s1", 0x7015b8fc, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_2020bb_cslot1_audiocpu[] = {
    {"030-m1.m1", 0x4cf466ec, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"030-m1.m1", 0x4cf466ec, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_2020bb_cslot1_ymsnd_adpcma[] = {
    {"030-v1.v1", 0xd4ca364e, 1048576, 0, 0, 1048576, ROM_LINEAR, 0},
    {"030-v2.v2", 0x54994455, 1048576, 0, 1048576, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_2020bb_cslot1_sprites[] = {
    {"030-c1.c1", 0x4f5e19bd, 1048576, 0, 0, 1048576, ROM_BYTE16, 0},
    {"030-c2.c2", 0xd6314bf0, 1048576, 0, 1, 1048576, ROM_BYTE16, 0},
    {"030-c3.c3", 0x47fddfee, 1048576, 0, 2097152, 1048576, ROM_BYTE16, 0},
    {"030-c4.c4", 0x780d1c4e, 1048576, 0, 2097153, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_2020bb[] = {
    {"cslot1:maincpu", 1048576, 0, chips_2020bb_cslot1_maincpu, N(chips_2020bb_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_2020bb_cslot1_fixed, N(chips_2020bb_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_2020bb_cslot1_audiocpu, N(chips_2020bb_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_2020bb_cslot1_ymsnd_adpcma, N(chips_2020bb_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 4194304, 0, chips_2020bb_cslot1_sprites, N(chips_2020bb_cslot1_sprites)},
};
static const RomLoad chips_2020bba_cslot1_maincpu[] = {
    {"030-epr.p1", 0xc59be3dd, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomRegion regions_2020bba[] = {
    {"cslot1:maincpu", 1048576, 0, chips_2020bba_cslot1_maincpu, N(chips_2020bba_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_2020bb_cslot1_fixed, N(chips_2020bb_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_2020bb_cslot1_audiocpu, N(chips_2020bb_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_2020bb_cslot1_ymsnd_adpcma, N(chips_2020bb_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 4194304, 0, chips_2020bb_cslot1_sprites, N(chips_2020bb_cslot1_sprites)},
};
static const RomLoad chips_2020bbh_cslot1_maincpu[] = {
    {"030-pg1.p1", 0x12d048d7, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomRegion regions_2020bbh[] = {
    {"cslot1:maincpu", 1048576, 0, chips_2020bbh_cslot1_maincpu, N(chips_2020bbh_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_2020bb_cslot1_fixed, N(chips_2020bb_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_2020bb_cslot1_audiocpu, N(chips_2020bb_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_2020bb_cslot1_ymsnd_adpcma, N(chips_2020bb_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 4194304, 0, chips_2020bb_cslot1_sprites, N(chips_2020bb_cslot1_sprites)},
};
static const RomLoad chips_socbrawl_cslot1_maincpu[] = {
    {"031-pg1.p1", 0x17f034a7, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_socbrawl_cslot1_fixed[] = {
    {"031-s1.s1", 0x4c117174, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_socbrawl_cslot1_audiocpu[] = {
    {"031-m1.m1", 0xcb37427c, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"031-m1.m1", 0xcb37427c, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_socbrawl_cslot1_ymsnd_adpcma[] = {
    {"031-v1.v1", 0xcc78497e, 1048576, 0, 0, 1048576, ROM_LINEAR, 0},
    {"031-v2.v2", 0xdda043c6, 1048576, 0, 1048576, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_socbrawl_cslot1_sprites[] = {
    {"031-c1.c1", 0xbd0a4eb8, 1048576, 0, 0, 1048576, ROM_BYTE16, 0},
    {"031-c2.c2", 0xefde5382, 1048576, 0, 1, 1048576, ROM_BYTE16, 0},
    {"031-c3.c3", 0x580f7f33, 524288, 0, 2097152, 524288, ROM_BYTE16, 0},
    {"031-c4.c4", 0xed297de8, 524288, 0, 2097153, 524288, ROM_BYTE16, 0},
};
static const RomRegion regions_socbrawl[] = {
    {"cslot1:maincpu", 1048576, 0, chips_socbrawl_cslot1_maincpu, N(chips_socbrawl_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_socbrawl_cslot1_fixed, N(chips_socbrawl_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_socbrawl_cslot1_audiocpu, N(chips_socbrawl_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_socbrawl_cslot1_ymsnd_adpcma, N(chips_socbrawl_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 3145728, 0, chips_socbrawl_cslot1_sprites, N(chips_socbrawl_cslot1_sprites)},
};
static const RomLoad chips_socbrawlh_cslot1_maincpu[] = {
    {"031-p1.p1", 0xa2801c24, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomRegion regions_socbrawlh[] = {
    {"cslot1:maincpu", 1048576, 0, chips_socbrawlh_cslot1_maincpu, N(chips_socbrawlh_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_socbrawl_cslot1_fixed, N(chips_socbrawl_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_socbrawl_cslot1_audiocpu, N(chips_socbrawl_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_socbrawl_cslot1_ymsnd_adpcma, N(chips_socbrawl_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 3145728, 0, chips_socbrawl_cslot1_sprites, N(chips_socbrawl_cslot1_sprites)},
};
static const RomLoad chips_fatfury1_cslot1_maincpu[] = {
    {"033-p1.p1", 0x47ebdc2f, 524288, 0, 0, 524288, ROM_SWAP16, 0},
    {"033-p2.p2", 0xc473af1c, 131072, 0, 524288, 131072, ROM_SWAP16, 0},
};
static const RomLoad chips_fatfury1_cslot1_fixed[] = {
    {"033-s1.s1", 0x3c3bdf8c, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_fatfury1_cslot1_audiocpu[] = {
    {"033-m1.m1", 0x5be10ffd, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"033-m1.m1", 0x5be10ffd, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_fatfury1_cslot1_ymsnd_adpcma[] = {
    {"033-v1.v1", 0x212fd20d, 1048576, 0, 0, 1048576, ROM_LINEAR, 0},
    {"033-v2.v2", 0xfa2ae47f, 1048576, 0, 1048576, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_fatfury1_cslot1_sprites[] = {
    {"033-c1.c1", 0x74317e54, 1048576, 0, 0, 1048576, ROM_BYTE16, 0},
    {"033-c2.c2", 0x5bb952f3, 1048576, 0, 1, 1048576, ROM_BYTE16, 0},
    {"033-c3.c3", 0x9b714a7c, 1048576, 0, 2097152, 1048576, ROM_BYTE16, 0},
    {"033-c4.c4", 0x9397476a, 1048576, 0, 2097153, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_fatfury1[] = {
    {"cslot1:maincpu", 1048576, 0, chips_fatfury1_cslot1_maincpu, N(chips_fatfury1_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_fatfury1_cslot1_fixed, N(chips_fatfury1_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_fatfury1_cslot1_audiocpu, N(chips_fatfury1_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_fatfury1_cslot1_ymsnd_adpcma, N(chips_fatfury1_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 4194304, 0, chips_fatfury1_cslot1_sprites, N(chips_fatfury1_cslot1_sprites)},
};
static const RomLoad chips_roboarmy_cslot1_maincpu[] = {
    {"032-p1.p1", 0xcd11cbd4, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_roboarmy_cslot1_fixed[] = {
    {"032-s1.s1", 0xac0daa1b, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_roboarmy_cslot1_audiocpu[] = {
    {"032-m1.m1", 0x35ec952d, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"032-m1.m1", 0x35ec952d, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_roboarmy_cslot1_ymsnd_adpcma[] = {
    {"032-v1.v1", 0x63791533, 1048576, 0, 0, 1048576, ROM_LINEAR, 0},
    {"032-v2.v2", 0xeb95de70, 1048576, 0, 1048576, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_roboarmy_cslot1_sprites[] = {
    {"032-c1.c1", 0x97984c6c, 1048576, 0, 0, 1048576, ROM_BYTE16, 0},
    {"032-c2.c2", 0x65773122, 1048576, 0, 1, 1048576, ROM_BYTE16, 0},
    {"032-c3.c3", 0x40adfccd, 524288, 0, 2097152, 524288, ROM_BYTE16, 0},
    {"032-c4.c4", 0x462571de, 524288, 0, 2097153, 524288, ROM_BYTE16, 0},
};
static const RomRegion regions_roboarmy[] = {
    {"cslot1:maincpu", 1048576, 0, chips_roboarmy_cslot1_maincpu, N(chips_roboarmy_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_roboarmy_cslot1_fixed, N(chips_roboarmy_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_roboarmy_cslot1_audiocpu, N(chips_roboarmy_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_roboarmy_cslot1_ymsnd_adpcma, N(chips_roboarmy_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 3145728, 0, chips_roboarmy_cslot1_sprites, N(chips_roboarmy_cslot1_sprites)},
};
static const RomLoad chips_roboarmya_cslot1_maincpu[] = {
    {"032-epr.p1", 0x27c773cb, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomRegion regions_roboarmya[] = {
    {"cslot1:maincpu", 1048576, 0, chips_roboarmya_cslot1_maincpu, N(chips_roboarmya_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_roboarmy_cslot1_fixed, N(chips_roboarmy_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_roboarmy_cslot1_audiocpu, N(chips_roboarmy_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_roboarmy_cslot1_ymsnd_adpcma, N(chips_roboarmy_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 3145728, 0, chips_roboarmy_cslot1_sprites, N(chips_roboarmy_cslot1_sprites)},
};
static const RomLoad chips_fbfrenzy_cslot1_maincpu[] = {
    {"034-p1.p1", 0xcdef6b19, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_fbfrenzy_cslot1_fixed[] = {
    {"034-s1.s1", 0x8472ed44, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_fbfrenzy_cslot1_audiocpu[] = {
    {"034-m1.m1", 0xf41b16b8, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"034-m1.m1", 0xf41b16b8, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_fbfrenzy_cslot1_ymsnd_adpcma[] = {
    {"034-v1.v1", 0x50c9d0dd, 1048576, 0, 0, 1048576, ROM_LINEAR, 0},
    {"034-v2.v2", 0x5aa15686, 1048576, 0, 1048576, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_fbfrenzy_cslot1_sprites[] = {
    {"034-c1.c1", 0x91c56e78, 1048576, 0, 0, 1048576, ROM_BYTE16, 0},
    {"034-c2.c2", 0x9743ea2f, 1048576, 0, 1, 1048576, ROM_BYTE16, 0},
    {"034-c3.c3", 0xe5aa65f5, 524288, 0, 2097152, 524288, ROM_BYTE16, 0},
    {"034-c4.c4", 0x0eb138cc, 524288, 0, 2097153, 524288, ROM_BYTE16, 0},
};
static const RomRegion regions_fbfrenzy[] = {
    {"cslot1:maincpu", 1048576, 0, chips_fbfrenzy_cslot1_maincpu, N(chips_fbfrenzy_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_fbfrenzy_cslot1_fixed, N(chips_fbfrenzy_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_fbfrenzy_cslot1_audiocpu, N(chips_fbfrenzy_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_fbfrenzy_cslot1_ymsnd_adpcma, N(chips_fbfrenzy_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 3145728, 0, chips_fbfrenzy_cslot1_sprites, N(chips_fbfrenzy_cslot1_sprites)},
};
static const RomLoad chips_kotm2_cslot1_maincpu[] = {
    {"039-p1.p1", 0xb372d54c, 524288, 0, 0, 524288, ROM_SWAP16, 0},
    {"039-p2.p2", 0x28661afe, 524288, 0, 524288, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_kotm2_cslot1_fixed[] = {
    {"039-s1.s1", 0x63ee053a, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_kotm2_cslot1_audiocpu[] = {
    {"039-m1.m1", 0x0c5b2ad5, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"039-m1.m1", 0x0c5b2ad5, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_kotm2_cslot1_ymsnd_adpcma[] = {
    {"039-v2.v2", 0x86d34b25, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"039-v4.v4", 0x8fa62a0b, 1048576, 0, 2097152, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_kotm2_cslot1_sprites[] = {
    {"039-c1.c1", 0x6d1c4aa9, 2097152, 0, 0, 1048576, ROM_BYTE16, 0},
    {"039-c1.c1", 0x6d1c4aa9, 2097152, 1048576, 4194304, 1048576, ROM_BYTE16, 0},
    {"039-c2.c2", 0xf7b75337, 2097152, 0, 1, 1048576, ROM_BYTE16, 0},
    {"039-c2.c2", 0xf7b75337, 2097152, 1048576, 4194305, 1048576, ROM_BYTE16, 0},
    {"039-c3.c3", 0xbfc4f0b2, 524288, 0, 2097152, 524288, ROM_BYTE16, 0},
    {"039-c4.c4", 0x81c9c250, 524288, 0, 2097153, 524288, ROM_BYTE16, 0},
};
static const RomRegion regions_kotm2[] = {
    {"cslot1:maincpu", 1048576, 0, chips_kotm2_cslot1_maincpu, N(chips_kotm2_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kotm2_cslot1_fixed, N(chips_kotm2_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_kotm2_cslot1_audiocpu, N(chips_kotm2_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 3145728, 0, chips_kotm2_cslot1_ymsnd_adpcma, N(chips_kotm2_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 6291456, 0, chips_kotm2_cslot1_sprites, N(chips_kotm2_cslot1_sprites)},
};
static const RomLoad chips_kotm2a_cslot1_maincpu[] = {
    {"039_p1.p1", 0x8d186638, 524288, 0, 0, 524288, ROM_SWAP16, 0},
    {"039-p2.p2", 0x28661afe, 524288, 0, 524288, 524288, ROM_SWAP16, 0},
};
static const RomRegion regions_kotm2a[] = {
    {"cslot1:maincpu", 1048576, 0, chips_kotm2a_cslot1_maincpu, N(chips_kotm2a_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kotm2_cslot1_fixed, N(chips_kotm2_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_kotm2_cslot1_audiocpu, N(chips_kotm2_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 3145728, 0, chips_kotm2_cslot1_ymsnd_adpcma, N(chips_kotm2_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 6291456, 0, chips_kotm2_cslot1_sprites, N(chips_kotm2_cslot1_sprites)},
};
static const RomLoad chips_kotm2p_cslot1_maincpu[] = {
    {"proto_039-p1.p1", 0x3c1d17e7, 524288, 0, 1, 524288, ROM_BYTE16, 0},
    {"proto_039-p2.p2", 0xbc9691f0, 524288, 0, 0, 524288, ROM_BYTE16, 0},
};
static const RomLoad chips_kotm2p_cslot1_ymsnd_adpcma[] = {
    {"proto_039-v1.v1", 0xdd3566f1, 524288, 0, 0, 524288, ROM_LINEAR, 0},
    {"proto_039-v2.v2", 0x57f60274, 524288, 0, 524288, 524288, ROM_LINEAR, 0},
    {"proto_039-v3.v3", 0x0f008a07, 524288, 0, 1048576, 524288, ROM_LINEAR, 0},
    {"proto_039-v4.v4", 0x1943d0fe, 524288, 0, 1572864, 524288, ROM_LINEAR, 0},
    {"proto_039-v5.v5", 0x13be045b, 524288, 0, 2097152, 524288, ROM_LINEAR, 0},
    {"proto_039-v6.v6", 0xd1dd3fd6, 524288, 0, 2621440, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_kotm2p_cslot1_sprites[] = {
    {"proto_039-c1.c1", 0x7192a787, 1048576, 0, 0, 1048576, ROM_BYTE32, 0},
    {"proto_039-c2.c2", 0x7157eca1, 1048576, 0, 2, 1048576, ROM_BYTE32, 0},
    {"proto_039-c3.c3", 0x11d75727, 1048576, 0, 1, 1048576, ROM_BYTE32, 0},
    {"proto_039-c4.c4", 0x7ad48b28, 1048576, 0, 3, 1048576, ROM_BYTE32, 0},
    {"proto_039-c5.c5", 0x5bdaf9ca, 524288, 0, 4194304, 524288, ROM_BYTE32, 0},
    {"proto_039-c6.c6", 0x21d4be8c, 524288, 0, 4194306, 524288, ROM_BYTE32, 0},
    {"proto_039-c7.c7", 0xda55fd00, 524288, 0, 4194305, 524288, ROM_BYTE32, 0},
    {"proto_039-c8.c8", 0x592e9267, 524288, 0, 4194307, 524288, ROM_BYTE32, 0},
};
static const RomRegion regions_kotm2p[] = {
    {"cslot1:maincpu", 1048576, 0, chips_kotm2p_cslot1_maincpu, N(chips_kotm2p_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kotm2_cslot1_fixed, N(chips_kotm2_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_kotm2_cslot1_audiocpu, N(chips_kotm2_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 3145728, 0, chips_kotm2p_cslot1_ymsnd_adpcma, N(chips_kotm2p_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 6291456, 0, chips_kotm2p_cslot1_sprites, N(chips_kotm2p_cslot1_sprites)},
};
static const RomLoad chips_sengoku2_cslot1_maincpu[] = {
    {"040-p1.p1", 0x6dde02c2, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_sengoku2_cslot1_fixed[] = {
    {"040-s1.s1", 0xcd9802a3, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_sengoku2_cslot1_audiocpu[] = {
    {"040-m1.m1", 0xd4de4bca, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"040-m1.m1", 0xd4de4bca, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_sengoku2_cslot1_ymsnd_adpcma[] = {
    {"040-v1.v1", 0x71cb4b5d, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"040-v2.v2", 0xc5cece01, 1048576, 0, 2097152, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_sengoku2_cslot1_sprites[] = {
    {"040-c1.c1", 0xfaa8ea99, 2097152, 0, 0, 1048576, ROM_BYTE16, 0},
    {"040-c1.c1", 0xfaa8ea99, 2097152, 1048576, 4194304, 1048576, ROM_BYTE16, 0},
    {"040-c2.c2", 0x87d0ec65, 2097152, 0, 1, 1048576, ROM_BYTE16, 0},
    {"040-c2.c2", 0x87d0ec65, 2097152, 1048576, 4194305, 1048576, ROM_BYTE16, 0},
    {"040-c3.c3", 0x24b5ba80, 524288, 0, 2097152, 524288, ROM_BYTE16, 0},
    {"040-c4.c4", 0x1c9e9930, 524288, 0, 2097153, 524288, ROM_BYTE16, 0},
};
static const RomRegion regions_sengoku2[] = {
    {"cslot1:maincpu", 1048576, 0, chips_sengoku2_cslot1_maincpu, N(chips_sengoku2_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_sengoku2_cslot1_fixed, N(chips_sengoku2_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_sengoku2_cslot1_audiocpu, N(chips_sengoku2_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 3145728, 0, chips_sengoku2_cslot1_ymsnd_adpcma, N(chips_sengoku2_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 6291456, 0, chips_sengoku2_cslot1_sprites, N(chips_sengoku2_cslot1_sprites)},
};
static const RomLoad chips_bstars2_cslot1_maincpu[] = {
    {"041-p1.p1", 0x523567fd, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_bstars2_cslot1_fixed[] = {
    {"041-s1.s1", 0x015c5c94, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_bstars2_cslot1_audiocpu[] = {
    {"041-m1.m1", 0x15c177a6, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"041-m1.m1", 0x15c177a6, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_bstars2_cslot1_ymsnd_adpcma[] = {
    {"041-v1.v1", 0xcb1da093, 1048576, 0, 0, 1048576, ROM_LINEAR, 0},
    {"041-v2.v2", 0x1c954a9d, 1048576, 0, 1048576, 1048576, ROM_LINEAR, 0},
    {"041-v3.v3", 0xafaa0180, 524288, 0, 2097152, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_bstars2_cslot1_sprites[] = {
    {"041-c1.c1", 0xb39a12e1, 1048576, 0, 0, 1048576, ROM_BYTE16, 0},
    {"041-c2.c2", 0x766cfc2f, 1048576, 0, 1, 1048576, ROM_BYTE16, 0},
    {"041-c3.c3", 0xfb31339d, 1048576, 0, 2097152, 1048576, ROM_BYTE16, 0},
    {"041-c4.c4", 0x70457a0c, 1048576, 0, 2097153, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_bstars2[] = {
    {"cslot1:maincpu", 1048576, 0, chips_bstars2_cslot1_maincpu, N(chips_bstars2_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_bstars2_cslot1_fixed, N(chips_bstars2_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_bstars2_cslot1_audiocpu, N(chips_bstars2_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2621440, 0, chips_bstars2_cslot1_ymsnd_adpcma, N(chips_bstars2_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 4194304, 0, chips_bstars2_cslot1_sprites, N(chips_bstars2_cslot1_sprites)},
};
static const RomLoad chips_quizdai2_cslot1_maincpu[] = {
    {"042-p1.p1", 0xed719dcf, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_quizdai2_cslot1_fixed[] = {
    {"042-s1.s1", 0x164fd6e6, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_quizdai2_cslot1_audiocpu[] = {
    {"042-m1.m1", 0xbb19995d, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"042-m1.m1", 0xbb19995d, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_quizdai2_cslot1_ymsnd_adpcma[] = {
    {"042-v1.v1", 0xaf7f8247, 1048576, 0, 0, 1048576, ROM_LINEAR, 0},
    {"042-v2.v2", 0xc6474b59, 1048576, 0, 1048576, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_quizdai2_cslot1_sprites[] = {
    {"042-c1.c1", 0xcb5809a1, 1048576, 0, 0, 1048576, ROM_BYTE16, 0},
    {"042-c2.c2", 0x1436dfeb, 1048576, 0, 1, 1048576, ROM_BYTE16, 0},
    {"042-c3.c3", 0xbcd4a518, 524288, 0, 2097152, 524288, ROM_BYTE16, 0},
    {"042-c4.c4", 0xd602219b, 524288, 0, 2097153, 524288, ROM_BYTE16, 0},
};
static const RomRegion regions_quizdai2[] = {
    {"cslot1:maincpu", 1048576, 0, chips_quizdai2_cslot1_maincpu, N(chips_quizdai2_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_quizdai2_cslot1_fixed, N(chips_quizdai2_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_quizdai2_cslot1_audiocpu, N(chips_quizdai2_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_quizdai2_cslot1_ymsnd_adpcma, N(chips_quizdai2_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 3145728, 0, chips_quizdai2_cslot1_sprites, N(chips_quizdai2_cslot1_sprites)},
};
static const RomLoad chips_3countb_cslot1_maincpu[] = {
    {"043-p1.p1", 0xffbdd928, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_3countb_cslot1_fixed[] = {
    {"043-s1.s1", 0xc362d484, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_3countb_cslot1_audiocpu[] = {
    {"043-m1.m1", 0x7eab59cb, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"043-m1.m1", 0x7eab59cb, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_3countb_cslot1_ymsnd_adpcma[] = {
    {"043-v1.v1", 0x63688ce8, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"043-v2.v2", 0xc69a827b, 2097152, 0, 2097152, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_3countb_cslot1_sprites[] = {
    {"043-c1.c1", 0xbad2d67f, 2097152, 0, 0, 1048576, ROM_BYTE16, 0},
    {"043-c1.c1", 0xbad2d67f, 2097152, 1048576, 4194304, 1048576, ROM_BYTE16, 0},
    {"043-c2.c2", 0xa7fbda95, 2097152, 0, 1, 1048576, ROM_BYTE16, 0},
    {"043-c2.c2", 0xa7fbda95, 2097152, 1048576, 4194305, 1048576, ROM_BYTE16, 0},
    {"043-c3.c3", 0xf00be011, 2097152, 0, 2097152, 1048576, ROM_BYTE16, 0},
    {"043-c3.c3", 0xf00be011, 2097152, 1048576, 6291456, 1048576, ROM_BYTE16, 0},
    {"043-c4.c4", 0x1887e5c0, 2097152, 0, 2097153, 1048576, ROM_BYTE16, 0},
    {"043-c4.c4", 0x1887e5c0, 2097152, 1048576, 6291457, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_3countb[] = {
    {"cslot1:maincpu", 1048576, 0, chips_3countb_cslot1_maincpu, N(chips_3countb_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_3countb_cslot1_fixed, N(chips_3countb_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_3countb_cslot1_audiocpu, N(chips_3countb_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 4194304, 0, chips_3countb_cslot1_ymsnd_adpcma, N(chips_3countb_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 8388608, 0, chips_3countb_cslot1_sprites, N(chips_3countb_cslot1_sprites)},
};
static const RomLoad chips_aof_cslot1_maincpu[] = {
    {"044-p1.p1", 0xca9f7a6d, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_aof_cslot1_fixed[] = {
    {"044-s1.s1", 0x89903f39, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_aof_cslot1_audiocpu[] = {
    {"044-m1.m1", 0x0987e4bb, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"044-m1.m1", 0x0987e4bb, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_aof_cslot1_ymsnd_adpcma[] = {
    {"044-v2.v2", 0x3ec632ea, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"044-v4.v4", 0x4b0f8e23, 2097152, 0, 2097152, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_aof_cslot1_sprites[] = {
    {"044-c1.c1", 0xddab98a7, 2097152, 0, 0, 1048576, ROM_BYTE16, 0},
    {"044-c1.c1", 0xddab98a7, 2097152, 1048576, 4194304, 1048576, ROM_BYTE16, 0},
    {"044-c2.c2", 0xd8ccd575, 2097152, 0, 1, 1048576, ROM_BYTE16, 0},
    {"044-c2.c2", 0xd8ccd575, 2097152, 1048576, 4194305, 1048576, ROM_BYTE16, 0},
    {"044-c3.c3", 0x403e898a, 2097152, 0, 2097152, 1048576, ROM_BYTE16, 0},
    {"044-c3.c3", 0x403e898a, 2097152, 1048576, 6291456, 1048576, ROM_BYTE16, 0},
    {"044-c4.c4", 0x6235fbaa, 2097152, 0, 2097153, 1048576, ROM_BYTE16, 0},
    {"044-c4.c4", 0x6235fbaa, 2097152, 1048576, 6291457, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_aof[] = {
    {"cslot1:maincpu", 1048576, 0, chips_aof_cslot1_maincpu, N(chips_aof_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_aof_cslot1_fixed, N(chips_aof_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_aof_cslot1_audiocpu, N(chips_aof_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 4194304, 0, chips_aof_cslot1_ymsnd_adpcma, N(chips_aof_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 8388608, 0, chips_aof_cslot1_sprites, N(chips_aof_cslot1_sprites)},
};
static const RomLoad chips_samsho_cslot1_maincpu[] = {
    {"045-p1.p1", 0xdfe51bf0, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"045-pg2.sp2", 0x46745b94, 1048576, 0, 1048576, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_samsho_cslot1_fixed[] = {
    {"045-s1.s1", 0x9142a4d3, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_samsho_cslot1_audiocpu[] = {
    {"045-m1.m1", 0x95170640, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"045-m1.m1", 0x95170640, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_samsho_cslot1_ymsnd_adpcma[] = {
    {"045-v1.v1", 0x37f78a9b, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"045-v2.v2", 0x568b20cf, 2097152, 0, 2097152, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_samsho_cslot1_sprites[] = {
    {"045-c1.c1", 0x2e5873a4, 2097152, 0, 0, 2097152, ROM_BYTE16, 0},
    {"045-c2.c2", 0x04febb10, 2097152, 0, 1, 2097152, ROM_BYTE16, 0},
    {"045-c3.c3", 0xf3dabd1e, 2097152, 0, 4194304, 2097152, ROM_BYTE16, 0},
    {"045-c4.c4", 0x935c62f0, 2097152, 0, 4194305, 2097152, ROM_BYTE16, 0},
    {"045-c51.c5", 0x81932894, 1048576, 0, 8388608, 1048576, ROM_BYTE16, 0},
    {"045-c61.c6", 0xbe30612e, 1048576, 0, 8388609, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_samsho[] = {
    {"cslot1:maincpu", 2097152, 0, chips_samsho_cslot1_maincpu, N(chips_samsho_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_samsho_cslot1_fixed, N(chips_samsho_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_samsho_cslot1_audiocpu, N(chips_samsho_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 4194304, 0, chips_samsho_cslot1_ymsnd_adpcma, N(chips_samsho_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 10485760, 0, chips_samsho_cslot1_sprites, N(chips_samsho_cslot1_sprites)},
};
static const RomLoad chips_samshoh_cslot1_maincpu[] = {
    {"045-p1.p1", 0xdfe51bf0, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"045-p2.sp2", 0x38ee9ba9, 524288, 0, 1048576, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_samshoh_cslot1_sprites[] = {
    {"045-c1.c1", 0x2e5873a4, 2097152, 0, 0, 2097152, ROM_BYTE16, 0},
    {"045-c2.c2", 0x04febb10, 2097152, 0, 1, 2097152, ROM_BYTE16, 0},
    {"045-c3.c3", 0xf3dabd1e, 2097152, 0, 4194304, 2097152, ROM_BYTE16, 0},
    {"045-c4.c4", 0x935c62f0, 2097152, 0, 4194305, 2097152, ROM_BYTE16, 0},
    {"045-c5.c5", 0xa2bb8284, 524288, 0, 8388608, 524288, ROM_BYTE16, 0},
    {"045-c6.c6", 0x4fa71252, 524288, 0, 8388609, 524288, ROM_BYTE16, 0},
};
static const RomRegion regions_samshoh[] = {
    {"cslot1:maincpu", 1572864, 0, chips_samshoh_cslot1_maincpu, N(chips_samshoh_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_samsho_cslot1_fixed, N(chips_samsho_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_samsho_cslot1_audiocpu, N(chips_samsho_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 4194304, 0, chips_samsho_cslot1_ymsnd_adpcma, N(chips_samsho_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 9437184, 0, chips_samshoh_cslot1_sprites, N(chips_samshoh_cslot1_sprites)},
};
static const RomLoad chips_tophuntr_cslot1_maincpu[] = {
    {"046-p1.p1", 0x69fa9e29, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"046-p2.sp2", 0xf182cb3e, 1048576, 0, 1048576, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_tophuntr_cslot1_fixed[] = {
    {"046-s1.s1", 0x14b01d7b, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_tophuntr_cslot1_audiocpu[] = {
    {"046-m1.m1", 0x3f84bb9f, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"046-m1.m1", 0x3f84bb9f, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_tophuntr_cslot1_ymsnd_adpcma[] = {
    {"046-v1.v1", 0xc1f9c2db, 1048576, 0, 0, 1048576, ROM_LINEAR, 0},
    {"046-v2.v2", 0x56254a64, 1048576, 0, 1048576, 1048576, ROM_LINEAR, 0},
    {"046-v3.v3", 0x58113fb1, 1048576, 0, 2097152, 1048576, ROM_LINEAR, 0},
    {"046-v4.v4", 0x4f54c187, 1048576, 0, 3145728, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_tophuntr_cslot1_sprites[] = {
    {"046-c1.c1", 0xfa720a4a, 1048576, 0, 0, 1048576, ROM_BYTE16, 0},
    {"046-c2.c2", 0xc900c205, 1048576, 0, 1, 1048576, ROM_BYTE16, 0},
    {"046-c3.c3", 0x880e3c25, 1048576, 0, 2097152, 1048576, ROM_BYTE16, 0},
    {"046-c4.c4", 0x7a2248aa, 1048576, 0, 2097153, 1048576, ROM_BYTE16, 0},
    {"046-c5.c5", 0x4b735e45, 1048576, 0, 4194304, 1048576, ROM_BYTE16, 0},
    {"046-c6.c6", 0x273171df, 1048576, 0, 4194305, 1048576, ROM_BYTE16, 0},
    {"046-c7.c7", 0x12829c4c, 1048576, 0, 6291456, 1048576, ROM_BYTE16, 0},
    {"046-c8.c8", 0xc944e03d, 1048576, 0, 6291457, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_tophuntr[] = {
    {"cslot1:maincpu", 2097152, 0, chips_tophuntr_cslot1_maincpu, N(chips_tophuntr_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_tophuntr_cslot1_fixed, N(chips_tophuntr_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_tophuntr_cslot1_audiocpu, N(chips_tophuntr_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 4194304, 0, chips_tophuntr_cslot1_ymsnd_adpcma, N(chips_tophuntr_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 8388608, 0, chips_tophuntr_cslot1_sprites, N(chips_tophuntr_cslot1_sprites)},
};
static const RomLoad chips_tophuntrh_cslot1_maincpu[] = {
    {"046-pg1.p1", 0x771e39bc, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"046-p2.sp2", 0xf182cb3e, 1048576, 0, 1048576, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_tophuntrh_cslot1_fixed[] = {
    {"046-sg1.s1", 0x92e9ac8c, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomRegion regions_tophuntrh[] = {
    {"cslot1:maincpu", 2097152, 0, chips_tophuntrh_cslot1_maincpu, N(chips_tophuntrh_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_tophuntrh_cslot1_fixed, N(chips_tophuntrh_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_tophuntr_cslot1_audiocpu, N(chips_tophuntr_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 4194304, 0, chips_tophuntr_cslot1_ymsnd_adpcma, N(chips_tophuntr_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 8388608, 0, chips_tophuntr_cslot1_sprites, N(chips_tophuntr_cslot1_sprites)},
};
static const RomLoad chips_fatfury2_cslot1_maincpu[] = {
    {"047-p1.p1", 0xecfdbb69, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_fatfury2_cslot1_fixed[] = {
    {"047-s1.s1", 0xd7dbbf39, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_fatfury2_cslot1_audiocpu[] = {
    {"047-m1.m1", 0x820b0ba7, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"047-m1.m1", 0x820b0ba7, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_fatfury2_cslot1_ymsnd_adpcma[] = {
    {"047-v1.v1", 0xd9d00784, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"047-v2.v2", 0x2c9a4b33, 2097152, 0, 2097152, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_fatfury2_cslot1_sprites[] = {
    {"047-c1.c1", 0xf72a939e, 2097152, 0, 0, 1048576, ROM_BYTE16, 0},
    {"047-c1.c1", 0xf72a939e, 2097152, 1048576, 4194304, 1048576, ROM_BYTE16, 0},
    {"047-c2.c2", 0x05119a0d, 2097152, 0, 1, 1048576, ROM_BYTE16, 0},
    {"047-c2.c2", 0x05119a0d, 2097152, 1048576, 4194305, 1048576, ROM_BYTE16, 0},
    {"047-c3.c3", 0x01e00738, 2097152, 0, 2097152, 1048576, ROM_BYTE16, 0},
    {"047-c3.c3", 0x01e00738, 2097152, 1048576, 6291456, 1048576, ROM_BYTE16, 0},
    {"047-c4.c4", 0x9fe27432, 2097152, 0, 2097153, 1048576, ROM_BYTE16, 0},
    {"047-c4.c4", 0x9fe27432, 2097152, 1048576, 6291457, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_fatfury2[] = {
    {"cslot1:maincpu", 1048576, 0, chips_fatfury2_cslot1_maincpu, N(chips_fatfury2_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_fatfury2_cslot1_fixed, N(chips_fatfury2_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_fatfury2_cslot1_audiocpu, N(chips_fatfury2_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 4194304, 0, chips_fatfury2_cslot1_ymsnd_adpcma, N(chips_fatfury2_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 8388608, 0, chips_fatfury2_cslot1_sprites, N(chips_fatfury2_cslot1_sprites)},
};
static const RomLoad chips_ssideki_cslot1_maincpu[] = {
    {"052-p1.p1", 0x9cd97256, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_ssideki_cslot1_fixed[] = {
    {"052-s1.s1", 0x97689804, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_ssideki_cslot1_audiocpu[] = {
    {"052-m1.m1", 0x49f17d2d, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"052-m1.m1", 0x49f17d2d, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_ssideki_cslot1_ymsnd_adpcma[] = {
    {"052-v1.v1", 0x22c097a5, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_ssideki_cslot1_sprites[] = {
    {"052-c1.c1", 0x53e1c002, 2097152, 0, 0, 1048576, ROM_BYTE16, 0},
    {"052-c1.c1", 0x53e1c002, 2097152, 1048576, 4194304, 1048576, ROM_BYTE16, 0},
    {"052-c2.c2", 0x776a2d1f, 2097152, 0, 1, 1048576, ROM_BYTE16, 0},
    {"052-c2.c2", 0x776a2d1f, 2097152, 1048576, 4194305, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_ssideki[] = {
    {"cslot1:maincpu", 1048576, 0, chips_ssideki_cslot1_maincpu, N(chips_ssideki_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_ssideki_cslot1_fixed, N(chips_ssideki_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_ssideki_cslot1_audiocpu, N(chips_ssideki_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_ssideki_cslot1_ymsnd_adpcma, N(chips_ssideki_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 6291456, 0, chips_ssideki_cslot1_sprites, N(chips_ssideki_cslot1_sprites)},
};
static const RomLoad chips_kof94_cslot1_maincpu[] = {
    {"055-p1.p1", 0xf10a2042, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"055-p1.p1", 0xf10a2042, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_kof94_cslot1_fixed[] = {
    {"055-s1.s1", 0x825976c1, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_kof94_cslot1_audiocpu[] = {
    {"055-m1.m1", 0xf6e77cf5, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"055-m1.m1", 0xf6e77cf5, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_kof94_cslot1_ymsnd_adpcma[] = {
    {"055-v1.v1", 0x8889596d, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"055-v2.v2", 0x25022b27, 2097152, 0, 2097152, 2097152, ROM_LINEAR, 0},
    {"055-v3.v3", 0x83cf32c0, 2097152, 0, 4194304, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_kof94_cslot1_sprites[] = {
    {"055-c1.c1", 0xb96ef460, 2097152, 0, 0, 2097152, ROM_BYTE16, 0},
    {"055-c2.c2", 0x15e096a7, 2097152, 0, 1, 2097152, ROM_BYTE16, 0},
    {"055-c3.c3", 0x54f66254, 2097152, 0, 4194304, 2097152, ROM_BYTE16, 0},
    {"055-c4.c4", 0x0b01765f, 2097152, 0, 4194305, 2097152, ROM_BYTE16, 0},
    {"055-c5.c5", 0xee759363, 2097152, 0, 8388608, 2097152, ROM_BYTE16, 0},
    {"055-c6.c6", 0x498da52c, 2097152, 0, 8388609, 2097152, ROM_BYTE16, 0},
    {"055-c7.c7", 0x62f66888, 2097152, 0, 12582912, 2097152, ROM_BYTE16, 0},
    {"055-c8.c8", 0xfe0a235d, 2097152, 0, 12582913, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_kof94[] = {
    {"cslot1:maincpu", 2097152, 0, chips_kof94_cslot1_maincpu, N(chips_kof94_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kof94_cslot1_fixed, N(chips_kof94_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_kof94_cslot1_audiocpu, N(chips_kof94_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 6291456, 0, chips_kof94_cslot1_ymsnd_adpcma, N(chips_kof94_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 16777216, 0, chips_kof94_cslot1_sprites, N(chips_kof94_cslot1_sprites)},
};
static const RomLoad chips_aof2_cslot1_maincpu[] = {
    {"056-p1.p1", 0xa3b1d021, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_aof2_cslot1_fixed[] = {
    {"056-s1.s1", 0x8b02638e, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_aof2_cslot1_audiocpu[] = {
    {"056-m1.m1", 0xf27e9d52, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"056-m1.m1", 0xf27e9d52, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_aof2_cslot1_ymsnd_adpcma[] = {
    {"056-v1.v1", 0x4628fde0, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"056-v2.v2", 0xb710e2f2, 2097152, 0, 2097152, 2097152, ROM_LINEAR, 0},
    {"056-v3.v3", 0xd168c301, 1048576, 0, 4194304, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_aof2_cslot1_sprites[] = {
    {"056-c1.c1", 0x17b9cbd2, 2097152, 0, 0, 2097152, ROM_BYTE16, 0},
    {"056-c2.c2", 0x5fd76b67, 2097152, 0, 1, 2097152, ROM_BYTE16, 0},
    {"056-c3.c3", 0xd2c88768, 2097152, 0, 4194304, 2097152, ROM_BYTE16, 0},
    {"056-c4.c4", 0xdb39b883, 2097152, 0, 4194305, 2097152, ROM_BYTE16, 0},
    {"056-c5.c5", 0xc3074137, 2097152, 0, 8388608, 2097152, ROM_BYTE16, 0},
    {"056-c6.c6", 0x31de68d3, 2097152, 0, 8388609, 2097152, ROM_BYTE16, 0},
    {"056-c7.c7", 0x3f36df57, 2097152, 0, 12582912, 2097152, ROM_BYTE16, 0},
    {"056-c8.c8", 0xe546d7a8, 2097152, 0, 12582913, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_aof2[] = {
    {"cslot1:maincpu", 1048576, 0, chips_aof2_cslot1_maincpu, N(chips_aof2_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_aof2_cslot1_fixed, N(chips_aof2_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_aof2_cslot1_audiocpu, N(chips_aof2_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 5242880, 0, chips_aof2_cslot1_ymsnd_adpcma, N(chips_aof2_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 16777216, 0, chips_aof2_cslot1_sprites, N(chips_aof2_cslot1_sprites)},
};
static const RomLoad chips_aof2a_cslot1_maincpu[] = {
    {"056-p1.p1", 0xa3b1d021, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"056-epr.ep1", 0x75d6301c, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomRegion regions_aof2a[] = {
    {"cslot1:maincpu", 1048576, 0, chips_aof2a_cslot1_maincpu, N(chips_aof2a_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_aof2_cslot1_fixed, N(chips_aof2_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_aof2_cslot1_audiocpu, N(chips_aof2_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 5242880, 0, chips_aof2_cslot1_ymsnd_adpcma, N(chips_aof2_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 16777216, 0, chips_aof2_cslot1_sprites, N(chips_aof2_cslot1_sprites)},
};
static const RomLoad chips_fatfursp_cslot1_maincpu[] = {
    {"058-p1.p1", 0x2f585ba2, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"058-p2.sp2", 0xd7c71a6b, 524288, 0, 1048576, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_fatfursp_cslot1_fixed[] = {
    {"058-s1.s1", 0x2df03197, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_fatfursp_cslot1_audiocpu[] = {
    {"058-m1.m1", 0xccc5186e, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"058-m1.m1", 0xccc5186e, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_fatfursp_cslot1_ymsnd_adpcma[] = {
    {"058-v1.v1", 0x55d7ce84, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"058-v2.v2", 0xee080b10, 2097152, 0, 2097152, 2097152, ROM_LINEAR, 0},
    {"058-v3.v3", 0xf9eb3d4a, 1048576, 0, 4194304, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_fatfursp_cslot1_sprites[] = {
    {"058-c1.c1", 0x044ab13c, 2097152, 0, 0, 2097152, ROM_BYTE16, 0},
    {"058-c2.c2", 0x11e6bf96, 2097152, 0, 1, 2097152, ROM_BYTE16, 0},
    {"058-c3.c3", 0x6f7938d5, 2097152, 0, 4194304, 2097152, ROM_BYTE16, 0},
    {"058-c4.c4", 0x4ad066ff, 2097152, 0, 4194305, 2097152, ROM_BYTE16, 0},
    {"058-c5.c5", 0x49c5e0bf, 2097152, 0, 8388608, 2097152, ROM_BYTE16, 0},
    {"058-c6.c6", 0x8ff1f43d, 2097152, 0, 8388609, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_fatfursp[] = {
    {"cslot1:maincpu", 1572864, 0, chips_fatfursp_cslot1_maincpu, N(chips_fatfursp_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_fatfursp_cslot1_fixed, N(chips_fatfursp_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_fatfursp_cslot1_audiocpu, N(chips_fatfursp_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 5242880, 0, chips_fatfursp_cslot1_ymsnd_adpcma, N(chips_fatfursp_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 12582912, 0, chips_fatfursp_cslot1_sprites, N(chips_fatfursp_cslot1_sprites)},
};
static const RomLoad chips_fatfurspa_cslot1_maincpu[] = {
    {"058-p1.p1", 0x2f585ba2, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"058-p2.sp2", 0xd7c71a6b, 524288, 0, 1048576, 524288, ROM_SWAP16, 0},
    {"058-epr.ep1", 0x9f0c1e1a, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomRegion regions_fatfurspa[] = {
    {"cslot1:maincpu", 1572864, 0, chips_fatfurspa_cslot1_maincpu, N(chips_fatfurspa_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_fatfursp_cslot1_fixed, N(chips_fatfursp_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_fatfursp_cslot1_audiocpu, N(chips_fatfursp_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 5242880, 0, chips_fatfursp_cslot1_ymsnd_adpcma, N(chips_fatfursp_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 12582912, 0, chips_fatfursp_cslot1_sprites, N(chips_fatfursp_cslot1_sprites)},
};
static const RomLoad chips_savagere_cslot1_maincpu[] = {
    {"059-p1.p1", 0x01d4e9c0, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"059-p1.p1", 0x01d4e9c0, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_savagere_cslot1_fixed[] = {
    {"059-s1.s1", 0xe08978ca, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_savagere_cslot1_audiocpu[] = {
    {"059-m1.m1", 0x29992eba, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"059-m1.m1", 0x29992eba, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_savagere_cslot1_ymsnd_adpcma[] = {
    {"059-v1.v1", 0x530c50fd, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"059-v2.v2", 0xeb6f1cdb, 2097152, 0, 2097152, 2097152, ROM_LINEAR, 0},
    {"059-v3.v3", 0x7038c2f9, 2097152, 0, 4194304, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_savagere_cslot1_sprites[] = {
    {"059-c1.c1", 0x763ba611, 2097152, 0, 0, 2097152, ROM_BYTE16, 0},
    {"059-c2.c2", 0xe05e8ca6, 2097152, 0, 1, 2097152, ROM_BYTE16, 0},
    {"059-c3.c3", 0x3e4eba4b, 2097152, 0, 4194304, 2097152, ROM_BYTE16, 0},
    {"059-c4.c4", 0x3c2a3808, 2097152, 0, 4194305, 2097152, ROM_BYTE16, 0},
    {"059-c5.c5", 0x59013f9e, 2097152, 0, 8388608, 2097152, ROM_BYTE16, 0},
    {"059-c6.c6", 0x1c8d5def, 2097152, 0, 8388609, 2097152, ROM_BYTE16, 0},
    {"059-c7.c7", 0xc88f7035, 2097152, 0, 12582912, 2097152, ROM_BYTE16, 0},
    {"059-c8.c8", 0x484ce3ba, 2097152, 0, 12582913, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_savagere[] = {
    {"cslot1:maincpu", 2097152, 0, chips_savagere_cslot1_maincpu, N(chips_savagere_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_savagere_cslot1_fixed, N(chips_savagere_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_savagere_cslot1_audiocpu, N(chips_savagere_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 6291456, 0, chips_savagere_cslot1_ymsnd_adpcma, N(chips_savagere_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 16777216, 0, chips_savagere_cslot1_sprites, N(chips_savagere_cslot1_sprites)},
};
static const RomLoad chips_ssideki2_cslot1_maincpu[] = {
    {"061-p1.p1", 0x5969e0dc, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_ssideki2_cslot1_fixed[] = {
    {"061-s1.s1", 0x226d1b68, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_ssideki2_cslot1_audiocpu[] = {
    {"061-m1.m1", 0x156f6951, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"061-m1.m1", 0x156f6951, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_ssideki2_cslot1_ymsnd_adpcma[] = {
    {"061-v1.v1", 0xf081c8d3, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"061-v2.v2", 0x7cd63302, 2097152, 0, 2097152, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_ssideki2_cslot1_sprites[] = {
    {"061-c1-16.c1", 0xa626474f, 2097152, 0, 0, 2097152, ROM_BYTE16, 0},
    {"061-c2-16.c2", 0xc3be42ae, 2097152, 0, 1, 2097152, ROM_BYTE16, 0},
    {"061-c3-16.c3", 0x2a7b98b9, 2097152, 0, 4194304, 2097152, ROM_BYTE16, 0},
    {"061-c4-16.c4", 0xc0be9a1f, 2097152, 0, 4194305, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_ssideki2[] = {
    {"cslot1:maincpu", 1048576, 0, chips_ssideki2_cslot1_maincpu, N(chips_ssideki2_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_ssideki2_cslot1_fixed, N(chips_ssideki2_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_ssideki2_cslot1_audiocpu, N(chips_ssideki2_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 4194304, 0, chips_ssideki2_cslot1_ymsnd_adpcma, N(chips_ssideki2_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 8388608, 0, chips_ssideki2_cslot1_sprites, N(chips_ssideki2_cslot1_sprites)},
};
static const RomLoad chips_samsho2_cslot1_maincpu[] = {
    {"063-p1.p1", 0x22368892, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"063-p1.p1", 0x22368892, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_samsho2_cslot1_fixed[] = {
    {"063-s1.s1", 0x64a5cd66, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_samsho2_cslot1_audiocpu[] = {
    {"063-m1.m1", 0x56675098, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"063-m1.m1", 0x56675098, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_samsho2_cslot1_ymsnd_adpcma[] = {
    {"063-v1.v1", 0x37703f91, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"063-v2.v2", 0x0142bde8, 2097152, 0, 2097152, 2097152, ROM_LINEAR, 0},
    {"063-v3.v3", 0xd07fa5ca, 2097152, 0, 4194304, 2097152, ROM_LINEAR, 0},
    {"063-v4.v4", 0x24aab4bb, 1048576, 0, 6291456, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_samsho2_cslot1_sprites[] = {
    {"063-c1.c1", 0x86cd307c, 2097152, 0, 0, 2097152, ROM_BYTE16, 0},
    {"063-c2.c2", 0xcdfcc4ca, 2097152, 0, 1, 2097152, ROM_BYTE16, 0},
    {"063-c3.c3", 0x7a63ccc7, 2097152, 0, 4194304, 2097152, ROM_BYTE16, 0},
    {"063-c4.c4", 0x751025ce, 2097152, 0, 4194305, 2097152, ROM_BYTE16, 0},
    {"063-c5.c5", 0x20d3a475, 2097152, 0, 8388608, 2097152, ROM_BYTE16, 0},
    {"063-c6.c6", 0xae4c0a88, 2097152, 0, 8388609, 2097152, ROM_BYTE16, 0},
    {"063-c7.c7", 0x2df3cbcf, 2097152, 0, 12582912, 2097152, ROM_BYTE16, 0},
    {"063-c8.c8", 0x1ffc6dfa, 2097152, 0, 12582913, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_samsho2[] = {
    {"cslot1:maincpu", 2097152, 0, chips_samsho2_cslot1_maincpu, N(chips_samsho2_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_samsho2_cslot1_fixed, N(chips_samsho2_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_samsho2_cslot1_audiocpu, N(chips_samsho2_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 7340032, 0, chips_samsho2_cslot1_ymsnd_adpcma, N(chips_samsho2_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 16777216, 0, chips_samsho2_cslot1_sprites, N(chips_samsho2_cslot1_sprites)},
};
static const RomLoad chips_samsho2k_cslot1_maincpu[] = {
    {"063-p1-kan.p1", 0x147cc6d7, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"063-p1-kan.p1", 0x147cc6d7, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
    {"063-ep1-kan.ep1", 0xfa32e2d8, 524288, 0, 0, 524288, ROM_SWAP16, 0},
    {"063-ep2-kan.ep2", 0x70b1a4d9, 524288, 0, 524288, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_samsho2k_cslot1_fixed[] = {
    {"063-s1-kan.s1", 0xff08f80b, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomRegion regions_samsho2k[] = {
    {"cslot1:maincpu", 2097152, 0, chips_samsho2k_cslot1_maincpu, N(chips_samsho2k_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_samsho2k_cslot1_fixed, N(chips_samsho2k_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_samsho2_cslot1_audiocpu, N(chips_samsho2_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 7340032, 0, chips_samsho2_cslot1_ymsnd_adpcma, N(chips_samsho2_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 16777216, 0, chips_samsho2_cslot1_sprites, N(chips_samsho2_cslot1_sprites)},
};
static const RomLoad chips_samsho2ka_cslot1_maincpu[] = {
    {"063-p1-kan.p1", 0x147cc6d7, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"063-p1-kan.p1", 0x147cc6d7, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomRegion regions_samsho2ka[] = {
    {"cslot1:maincpu", 2097152, 0, chips_samsho2ka_cslot1_maincpu, N(chips_samsho2ka_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_samsho2k_cslot1_fixed, N(chips_samsho2k_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_samsho2_cslot1_audiocpu, N(chips_samsho2_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 7340032, 0, chips_samsho2_cslot1_ymsnd_adpcma, N(chips_samsho2_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 16777216, 0, chips_samsho2_cslot1_sprites, N(chips_samsho2_cslot1_sprites)},
};
static const RomLoad chips_fatfury3_cslot1_maincpu[] = {
    {"069-p1.p1", 0xa8bcfbbc, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"069-sp2.sp2", 0xdbe963ed, 2097152, 0, 1048576, 2097152, ROM_SWAP16, 0},
};
static const RomLoad chips_fatfury3_cslot1_fixed[] = {
    {"069-s1.s1", 0x0b33a800, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_fatfury3_cslot1_audiocpu[] = {
    {"069-m1.m1", 0xfce72926, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"069-m1.m1", 0xfce72926, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_fatfury3_cslot1_ymsnd_adpcma[] = {
    {"069-v1.v1", 0x2bdbd4db, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"069-v2.v2", 0xa698a487, 4194304, 0, 4194304, 4194304, ROM_LINEAR, 0},
    {"069-v3.v3", 0x581c5304, 2097152, 0, 8388608, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_fatfury3_cslot1_sprites[] = {
    {"069-c1.c1", 0xe302f93c, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"069-c2.c2", 0x1053a455, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
    {"069-c3.c3", 0x1c0fde2f, 4194304, 0, 8388608, 4194304, ROM_BYTE16, 0},
    {"069-c4.c4", 0xa25fc3d0, 4194304, 0, 8388609, 4194304, ROM_BYTE16, 0},
    {"069-c5.c5", 0xb3ec6fa6, 2097152, 0, 16777216, 2097152, ROM_BYTE16, 0},
    {"069-c6.c6", 0x69210441, 2097152, 0, 16777217, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_fatfury3[] = {
    {"cslot1:maincpu", 3145728, 0, chips_fatfury3_cslot1_maincpu, N(chips_fatfury3_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_fatfury3_cslot1_fixed, N(chips_fatfury3_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_fatfury3_cslot1_audiocpu, N(chips_fatfury3_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 10485760, 0, chips_fatfury3_cslot1_ymsnd_adpcma, N(chips_fatfury3_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 20971520, 0, chips_fatfury3_cslot1_sprites, N(chips_fatfury3_cslot1_sprites)},
};
static const RomLoad chips_ssideki3_cslot1_maincpu[] = {
    {"081-p1.p1", 0x6bc27a3d, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"081-p1.p1", 0x6bc27a3d, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_ssideki3_cslot1_fixed[] = {
    {"081-s1.s1", 0x7626da34, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_ssideki3_cslot1_audiocpu[] = {
    {"081-m1.m1", 0x82fcd863, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"081-m1.m1", 0x82fcd863, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_ssideki3_cslot1_ymsnd_adpcma[] = {
    {"081-v1.v1", 0x201fa1e1, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"081-v2.v2", 0xacf29d96, 2097152, 0, 2097152, 2097152, ROM_LINEAR, 0},
    {"081-v3.v3", 0xe524e415, 2097152, 0, 4194304, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_ssideki3_cslot1_sprites[] = {
    {"081-c1.c1", 0x1fb68ebe, 2097152, 0, 0, 2097152, ROM_BYTE16, 0},
    {"081-c2.c2", 0xb28d928f, 2097152, 0, 1, 2097152, ROM_BYTE16, 0},
    {"081-c3.c3", 0x3b2572e8, 2097152, 0, 4194304, 2097152, ROM_BYTE16, 0},
    {"081-c4.c4", 0x47d26a7c, 2097152, 0, 4194305, 2097152, ROM_BYTE16, 0},
    {"081-c5.c5", 0x17d42f0d, 2097152, 0, 8388608, 2097152, ROM_BYTE16, 0},
    {"081-c6.c6", 0x6b53fb75, 2097152, 0, 8388609, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_ssideki3[] = {
    {"cslot1:maincpu", 2097152, 0, chips_ssideki3_cslot1_maincpu, N(chips_ssideki3_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_ssideki3_cslot1_fixed, N(chips_ssideki3_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_ssideki3_cslot1_audiocpu, N(chips_ssideki3_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 6291456, 0, chips_ssideki3_cslot1_ymsnd_adpcma, N(chips_ssideki3_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 12582912, 0, chips_ssideki3_cslot1_sprites, N(chips_ssideki3_cslot1_sprites)},
};
static const RomLoad chips_kof95_cslot1_maincpu[] = {
    {"084-p1.p1", 0x2cba2716, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"084-p1.p1", 0x2cba2716, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_kof95_cslot1_fixed[] = {
    {"084-s1.s1", 0xde716f8a, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_kof95_cslot1_audiocpu[] = {
    {"084-m1.m1", 0x6f2d7429, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"084-m1.m1", 0x6f2d7429, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_kof95_cslot1_ymsnd_adpcma[] = {
    {"084-v1.v1", 0x84861b56, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"084-v2.v2", 0xb38a2803, 2097152, 0, 4194304, 2097152, ROM_LINEAR, 0},
    {"084-v3.v3", 0xd683a338, 1048576, 0, 8388608, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_kof95_cslot1_sprites[] = {
    {"084-c1.c1", 0xfe087e32, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"084-c2.c2", 0x07864e09, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
    {"084-c3.c3", 0xa4e65d1b, 4194304, 0, 8388608, 4194304, ROM_BYTE16, 0},
    {"084-c4.c4", 0xc1ace468, 4194304, 0, 8388609, 4194304, ROM_BYTE16, 0},
    {"084-c5.c5", 0x8a2c1edc, 2097152, 0, 16777216, 2097152, ROM_BYTE16, 0},
    {"084-c6.c6", 0xf593ac35, 2097152, 0, 16777217, 2097152, ROM_BYTE16, 0},
    {"084-c7.c7", 0x9904025f, 1048576, 0, 25165824, 1048576, ROM_BYTE16, 0},
    {"084-c8.c8", 0x78eb0f9b, 1048576, 0, 25165825, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_kof95[] = {
    {"cslot1:maincpu", 2097152, 0, chips_kof95_cslot1_maincpu, N(chips_kof95_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kof95_cslot1_fixed, N(chips_kof95_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_kof95_cslot1_audiocpu, N(chips_kof95_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 9437184, 0, chips_kof95_cslot1_ymsnd_adpcma, N(chips_kof95_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 27262976, 0, chips_kof95_cslot1_sprites, N(chips_kof95_cslot1_sprites)},
};
static const RomLoad chips_kof95a_cslot1_maincpu[] = {
    {"084-epr.ep1", 0x577ca1bb, 524288, 0, 0, 524288, ROM_SWAP16, 0},
    {"084-epr.ep2", 0x30802a5d, 524288, 0, 524288, 524288, ROM_SWAP16, 0},
    {"084-epr.ep3", 0x21ae248a, 524288, 0, 1048576, 524288, ROM_SWAP16, 0},
    {"084-epr.ep4", 0x19d3fbee, 524288, 0, 1572864, 524288, ROM_SWAP16, 0},
};
static const RomRegion regions_kof95a[] = {
    {"cslot1:maincpu", 2097152, 0, chips_kof95a_cslot1_maincpu, N(chips_kof95a_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kof95_cslot1_fixed, N(chips_kof95_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_kof95_cslot1_audiocpu, N(chips_kof95_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 9437184, 0, chips_kof95_cslot1_ymsnd_adpcma, N(chips_kof95_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 27262976, 0, chips_kof95_cslot1_sprites, N(chips_kof95_cslot1_sprites)},
};
static const RomLoad chips_kof95h_cslot1_maincpu[] = {
    {"084-pg1.p1", 0x5e54cf95, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"084-pg1.p1", 0x5e54cf95, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomRegion regions_kof95h[] = {
    {"cslot1:maincpu", 2097152, 0, chips_kof95h_cslot1_maincpu, N(chips_kof95h_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kof95_cslot1_fixed, N(chips_kof95_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_kof95_cslot1_audiocpu, N(chips_kof95_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 9437184, 0, chips_kof95_cslot1_ymsnd_adpcma, N(chips_kof95_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 27262976, 0, chips_kof95_cslot1_sprites, N(chips_kof95_cslot1_sprites)},
};
static const RomLoad chips_samsho3_cslot1_maincpu[] = {
    {"087-epr.ep1", 0x23e09bb8, 524288, 0, 0, 524288, ROM_SWAP16, 0},
    {"087-epr.ep2", 0x256f5302, 524288, 0, 524288, 524288, ROM_SWAP16, 0},
    {"087-epr.ep3", 0xbf2db5dd, 524288, 0, 1048576, 524288, ROM_SWAP16, 0},
    {"087-epr.ep4", 0x53e60c58, 524288, 0, 1572864, 524288, ROM_SWAP16, 0},
    {"087-p5.p5", 0xe86ca4af, 1048576, 0, 2097152, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_samsho3_cslot1_fixed[] = {
    {"087-s1.s1", 0x74ec7d9f, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_samsho3_cslot1_audiocpu[] = {
    {"087-m1.m1", 0x8e6440eb, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"087-m1.m1", 0x8e6440eb, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_samsho3_cslot1_ymsnd_adpcma[] = {
    {"087-v1.v1", 0x84bdd9a0, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"087-v2.v2", 0xac0f261a, 2097152, 0, 4194304, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_samsho3_cslot1_sprites[] = {
    {"087-c1.c1", 0x07a233bc, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"087-c2.c2", 0x7a413592, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
    {"087-c3.c3", 0x8b793796, 4194304, 0, 8388608, 4194304, ROM_BYTE16, 0},
    {"087-c4.c4", 0x728fbf11, 4194304, 0, 8388609, 4194304, ROM_BYTE16, 0},
    {"087-c5.c5", 0x172ab180, 4194304, 0, 16777216, 4194304, ROM_BYTE16, 0},
    {"087-c6.c6", 0x002ff8f3, 4194304, 0, 16777217, 4194304, ROM_BYTE16, 0},
    {"087-c7.c7", 0xae450e3d, 1048576, 0, 25165824, 1048576, ROM_BYTE16, 0},
    {"087-c8.c8", 0xa9e82717, 1048576, 0, 25165825, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_samsho3[] = {
    {"cslot1:maincpu", 3145728, 0, chips_samsho3_cslot1_maincpu, N(chips_samsho3_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_samsho3_cslot1_fixed, N(chips_samsho3_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_samsho3_cslot1_audiocpu, N(chips_samsho3_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 6291456, 0, chips_samsho3_cslot1_ymsnd_adpcma, N(chips_samsho3_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 27262976, 0, chips_samsho3_cslot1_sprites, N(chips_samsho3_cslot1_sprites)},
};
static const RomLoad chips_samsho3h_cslot1_maincpu[] = {
    {"087-pg1.p1", 0x282a336e, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"087-p2.sp2", 0x9bbe27e0, 2097152, 0, 1048576, 2097152, ROM_SWAP16, 0},
};
static const RomRegion regions_samsho3h[] = {
    {"cslot1:maincpu", 3145728, 0, chips_samsho3h_cslot1_maincpu, N(chips_samsho3h_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_samsho3_cslot1_fixed, N(chips_samsho3_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_samsho3_cslot1_audiocpu, N(chips_samsho3_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 6291456, 0, chips_samsho3_cslot1_ymsnd_adpcma, N(chips_samsho3_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 27262976, 0, chips_samsho3_cslot1_sprites, N(chips_samsho3_cslot1_sprites)},
};
static const RomLoad chips_fswords_cslot1_maincpu[] = {
    {"187-p1k.p1", 0xc8e7c075, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"087-p2.sp2", 0x9bbe27e0, 2097152, 0, 1048576, 2097152, ROM_SWAP16, 0},
};
static const RomRegion regions_fswords[] = {
    {"cslot1:maincpu", 3145728, 0, chips_fswords_cslot1_maincpu, N(chips_fswords_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_samsho3_cslot1_fixed, N(chips_samsho3_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_samsho3_cslot1_audiocpu, N(chips_samsho3_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 6291456, 0, chips_samsho3_cslot1_ymsnd_adpcma, N(chips_samsho3_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 27262976, 0, chips_samsho3_cslot1_sprites, N(chips_samsho3_cslot1_sprites)},
};
static const RomLoad chips_rbff1_cslot1_maincpu[] = {
    {"095-p1.p1", 0x63b4d8ae, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"095-p2.sp2", 0xcc15826e, 2097152, 0, 1048576, 2097152, ROM_SWAP16, 0},
};
static const RomLoad chips_rbff1_cslot1_fixed[] = {
    {"095-s1.s1", 0xb6bf5e08, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_rbff1_cslot1_audiocpu[] = {
    {"095-m1.m1", 0x653492a7, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"095-m1.m1", 0x653492a7, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_rbff1_cslot1_ymsnd_adpcma[] = {
    {"069-v1.v1", 0x2bdbd4db, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"069-v2.v2", 0xa698a487, 4194304, 0, 4194304, 4194304, ROM_LINEAR, 0},
    {"095-v3.v3", 0x189d1c6c, 4194304, 0, 8388608, 4194304, ROM_LINEAR, 0},
};
static const RomLoad chips_rbff1_cslot1_sprites[] = {
    {"069-c1.c1", 0xe302f93c, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"069-c2.c2", 0x1053a455, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
    {"069-c3.c3", 0x1c0fde2f, 4194304, 0, 8388608, 4194304, ROM_BYTE16, 0},
    {"069-c4.c4", 0xa25fc3d0, 4194304, 0, 8388609, 4194304, ROM_BYTE16, 0},
    {"095-c5.c5", 0x8b9b65df, 4194304, 0, 16777216, 4194304, ROM_BYTE16, 0},
    {"095-c6.c6", 0x3e164718, 4194304, 0, 16777217, 4194304, ROM_BYTE16, 0},
    {"095-c7.c7", 0xca605e12, 2097152, 0, 25165824, 2097152, ROM_BYTE16, 0},
    {"095-c8.c8", 0x4e6beb6c, 2097152, 0, 25165825, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_rbff1[] = {
    {"cslot1:maincpu", 3145728, 0, chips_rbff1_cslot1_maincpu, N(chips_rbff1_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_rbff1_cslot1_fixed, N(chips_rbff1_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_rbff1_cslot1_audiocpu, N(chips_rbff1_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 12582912, 0, chips_rbff1_cslot1_ymsnd_adpcma, N(chips_rbff1_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 29360128, 0, chips_rbff1_cslot1_sprites, N(chips_rbff1_cslot1_sprites)},
};
static const RomLoad chips_rbff1a_cslot1_maincpu[] = {
    {"095-p1.p1", 0x63b4d8ae, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"095-p2.sp2", 0xcc15826e, 2097152, 0, 1048576, 2097152, ROM_SWAP16, 0},
    {"095-epr.ep1", 0xbe0060a3, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomRegion regions_rbff1a[] = {
    {"cslot1:maincpu", 3145728, 0, chips_rbff1a_cslot1_maincpu, N(chips_rbff1a_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_rbff1_cslot1_fixed, N(chips_rbff1_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_rbff1_cslot1_audiocpu, N(chips_rbff1_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 12582912, 0, chips_rbff1_cslot1_ymsnd_adpcma, N(chips_rbff1_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 29360128, 0, chips_rbff1_cslot1_sprites, N(chips_rbff1_cslot1_sprites)},
};
static const RomLoad chips_rbff1k_cslot1_maincpu[] = {
    {"095-p1k.p1", 0xf705364b, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"095-p2.sp2", 0xcc15826e, 2097152, 0, 1048576, 2097152, ROM_SWAP16, 0},
};
static const RomRegion regions_rbff1k[] = {
    {"cslot1:maincpu", 3145728, 0, chips_rbff1k_cslot1_maincpu, N(chips_rbff1k_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_rbff1_cslot1_fixed, N(chips_rbff1_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_rbff1_cslot1_audiocpu, N(chips_rbff1_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 12582912, 0, chips_rbff1_cslot1_ymsnd_adpcma, N(chips_rbff1_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 29360128, 0, chips_rbff1_cslot1_sprites, N(chips_rbff1_cslot1_sprites)},
};
static const RomLoad chips_rbff1ka_cslot1_maincpu[] = {
    {"095-p1k.p1", 0xf705364b, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"095-p2.sp2", 0xcc15826e, 2097152, 0, 1048576, 2097152, ROM_SWAP16, 0},
    {"095-eprk.ep1", 0x422093ed, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomRegion regions_rbff1ka[] = {
    {"cslot1:maincpu", 3145728, 0, chips_rbff1ka_cslot1_maincpu, N(chips_rbff1ka_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_rbff1_cslot1_fixed, N(chips_rbff1_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_rbff1_cslot1_audiocpu, N(chips_rbff1_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 12582912, 0, chips_rbff1_cslot1_ymsnd_adpcma, N(chips_rbff1_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 29360128, 0, chips_rbff1_cslot1_sprites, N(chips_rbff1_cslot1_sprites)},
};
static const RomLoad chips_aof3_cslot1_maincpu[] = {
    {"096-p1.p1", 0x9edb420d, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"096-p2.sp2", 0x4d5a2602, 2097152, 0, 1048576, 2097152, ROM_SWAP16, 0},
};
static const RomLoad chips_aof3_cslot1_fixed[] = {
    {"096-s1.s1", 0xcc7fd344, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_aof3_cslot1_audiocpu[] = {
    {"096-m1.m1", 0xcb07b659, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"096-m1.m1", 0xcb07b659, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_aof3_cslot1_ymsnd_adpcma[] = {
    {"096-v1.v1", 0xe2c32074, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"096-v2.v2", 0xa290eee7, 2097152, 0, 2097152, 2097152, ROM_LINEAR, 0},
    {"096-v3.v3", 0x199d12ea, 2097152, 0, 4194304, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_aof3_cslot1_sprites[] = {
    {"096-c1.c1", 0xf17b8d89, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"096-c2.c2", 0x3840c508, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
    {"096-c3.c3", 0x55f9ee1e, 4194304, 0, 8388608, 4194304, ROM_BYTE16, 0},
    {"096-c4.c4", 0x585b7e47, 4194304, 0, 8388609, 4194304, ROM_BYTE16, 0},
    {"096-c5.c5", 0xc75a753c, 4194304, 0, 16777216, 4194304, ROM_BYTE16, 0},
    {"096-c6.c6", 0x9a9d2f7a, 4194304, 0, 16777217, 4194304, ROM_BYTE16, 0},
    {"096-c7.c7", 0x51bd8ab2, 2097152, 0, 25165824, 2097152, ROM_BYTE16, 0},
    {"096-c8.c8", 0x9a34f99c, 2097152, 0, 25165825, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_aof3[] = {
    {"cslot1:maincpu", 3145728, 0, chips_aof3_cslot1_maincpu, N(chips_aof3_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_aof3_cslot1_fixed, N(chips_aof3_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_aof3_cslot1_audiocpu, N(chips_aof3_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 6291456, 0, chips_aof3_cslot1_ymsnd_adpcma, N(chips_aof3_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 29360128, 0, chips_aof3_cslot1_sprites, N(chips_aof3_cslot1_sprites)},
};
static const RomLoad chips_aof3k_cslot1_maincpu[] = {
    {"196-p1k.p1", 0xa0780789, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"096-p2.sp2", 0x4d5a2602, 2097152, 0, 1048576, 2097152, ROM_SWAP16, 0},
};
static const RomRegion regions_aof3k[] = {
    {"cslot1:maincpu", 3145728, 0, chips_aof3k_cslot1_maincpu, N(chips_aof3k_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_aof3_cslot1_fixed, N(chips_aof3_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_aof3_cslot1_audiocpu, N(chips_aof3_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 6291456, 0, chips_aof3_cslot1_ymsnd_adpcma, N(chips_aof3_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 29360128, 0, chips_aof3_cslot1_sprites, N(chips_aof3_cslot1_sprites)},
};
static const RomLoad chips_kof96_cslot1_maincpu[] = {
    {"214-p1.p1", 0x52755d74, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"214-p2.sp2", 0x002ccb73, 2097152, 0, 1048576, 2097152, ROM_SWAP16, 0},
};
static const RomLoad chips_kof96_cslot1_fixed[] = {
    {"214-s1.s1", 0x1254cbdb, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_kof96_cslot1_audiocpu[] = {
    {"214-m1.m1", 0xdabc427c, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"214-m1.m1", 0xdabc427c, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_kof96_cslot1_ymsnd_adpcma[] = {
    {"214-v1.v1", 0x63f7b045, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"214-v2.v2", 0x25929059, 4194304, 0, 4194304, 4194304, ROM_LINEAR, 0},
    {"214-v3.v3", 0x92a2257d, 2097152, 0, 8388608, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_kof96_cslot1_sprites[] = {
    {"214-c1.c1", 0x7ecf4aa2, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"214-c2.c2", 0x05b54f37, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
    {"214-c3.c3", 0x64989a65, 4194304, 0, 8388608, 4194304, ROM_BYTE16, 0},
    {"214-c4.c4", 0xafbea515, 4194304, 0, 8388609, 4194304, ROM_BYTE16, 0},
    {"214-c5.c5", 0x2a3bbd26, 4194304, 0, 16777216, 4194304, ROM_BYTE16, 0},
    {"214-c6.c6", 0x44d30dc7, 4194304, 0, 16777217, 4194304, ROM_BYTE16, 0},
    {"214-c7.c7", 0x3687331b, 4194304, 0, 25165824, 4194304, ROM_BYTE16, 0},
    {"214-c8.c8", 0xfa1461ad, 4194304, 0, 25165825, 4194304, ROM_BYTE16, 0},
};
static const RomRegion regions_kof96[] = {
    {"cslot1:maincpu", 3145728, 0, chips_kof96_cslot1_maincpu, N(chips_kof96_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kof96_cslot1_fixed, N(chips_kof96_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_kof96_cslot1_audiocpu, N(chips_kof96_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 10485760, 0, chips_kof96_cslot1_ymsnd_adpcma, N(chips_kof96_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 33554432, 0, chips_kof96_cslot1_sprites, N(chips_kof96_cslot1_sprites)},
};
static const RomLoad chips_kof96a_cslot1_maincpu[] = {
    {"blue.ep1", 0xa6101486, 524288, 0, 0, 524288, ROM_SWAP16, 0},
    {"red.ep2", 0x6abc7ae5, 524288, 0, 524288, 524288, ROM_SWAP16, 0},
    {"orange.ep3", 0xa588dff4, 524288, 0, 1048576, 524288, ROM_SWAP16, 0},
    {"yellow.ep4", 0x6d6f17eb, 524288, 0, 1572864, 524288, ROM_SWAP16, 0},
    {"214-p5.p5", 0x9f3c6bc9, 1048576, 0, 2097152, 1048576, ROM_SWAP16, 0},
};
static const RomRegion regions_kof96a[] = {
    {"cslot1:maincpu", 3145728, 0, chips_kof96a_cslot1_maincpu, N(chips_kof96a_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kof96_cslot1_fixed, N(chips_kof96_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_kof96_cslot1_audiocpu, N(chips_kof96_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 10485760, 0, chips_kof96_cslot1_ymsnd_adpcma, N(chips_kof96_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 33554432, 0, chips_kof96_cslot1_sprites, N(chips_kof96_cslot1_sprites)},
};
static const RomLoad chips_kof96h_cslot1_maincpu[] = {
    {"214-pg1.p1", 0xbd3757c9, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"214-p2.sp2", 0x002ccb73, 2097152, 0, 1048576, 2097152, ROM_SWAP16, 0},
};
static const RomRegion regions_kof96h[] = {
    {"cslot1:maincpu", 3145728, 0, chips_kof96h_cslot1_maincpu, N(chips_kof96h_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kof96_cslot1_fixed, N(chips_kof96_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_kof96_cslot1_audiocpu, N(chips_kof96_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 10485760, 0, chips_kof96_cslot1_ymsnd_adpcma, N(chips_kof96_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 33554432, 0, chips_kof96_cslot1_sprites, N(chips_kof96_cslot1_sprites)},
};
static const RomLoad chips_ssideki4_cslot1_maincpu[] = {
    {"215-p1.p1", 0x519b4ba3, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"215-p1.p1", 0x519b4ba3, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_ssideki4_cslot1_fixed[] = {
    {"215-s1.s1", 0xf0fe5c36, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_ssideki4_cslot1_audiocpu[] = {
    {"215-m1.m1", 0xa932081d, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"215-m1.m1", 0xa932081d, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_ssideki4_cslot1_ymsnd_adpcma[] = {
    {"215-v1.v1", 0x877d1409, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"215-v2.v2", 0x1bfa218b, 2097152, 0, 4194304, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_ssideki4_cslot1_sprites[] = {
    {"215-c1.c1", 0x8ff444f5, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"215-c2.c2", 0x5b155037, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
    {"215-c3.c3", 0x456a073a, 4194304, 0, 8388608, 4194304, ROM_BYTE16, 0},
    {"215-c4.c4", 0x43c182e1, 4194304, 0, 8388609, 4194304, ROM_BYTE16, 0},
    {"215-c5.c5", 0x0c6f97ec, 2097152, 0, 16777216, 2097152, ROM_BYTE16, 0},
    {"215-c6.c6", 0x329c5e1b, 2097152, 0, 16777217, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_ssideki4[] = {
    {"cslot1:maincpu", 2097152, 0, chips_ssideki4_cslot1_maincpu, N(chips_ssideki4_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_ssideki4_cslot1_fixed, N(chips_ssideki4_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_ssideki4_cslot1_audiocpu, N(chips_ssideki4_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 6291456, 0, chips_ssideki4_cslot1_ymsnd_adpcma, N(chips_ssideki4_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 20971520, 0, chips_ssideki4_cslot1_sprites, N(chips_ssideki4_cslot1_sprites)},
};
static const RomLoad chips_kizuna_cslot1_maincpu[] = {
    {"216-p1.p1", 0x75d2b3de, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"216-p1.p1", 0x75d2b3de, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_kizuna_cslot1_fixed[] = {
    {"216-s1.s1", 0xefdc72d7, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_kizuna_cslot1_audiocpu[] = {
    {"216-m1.m1", 0x1b096820, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"216-m1.m1", 0x1b096820, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_kizuna_cslot1_ymsnd_adpcma[] = {
    {"059-v1.v1", 0x530c50fd, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"216-v2.v2", 0x03667a8d, 2097152, 0, 2097152, 2097152, ROM_LINEAR, 0},
    {"059-v3.v3", 0x7038c2f9, 2097152, 0, 4194304, 2097152, ROM_LINEAR, 0},
    {"216-v4.v4", 0x31b99bd6, 2097152, 0, 6291456, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_kizuna_cslot1_sprites[] = {
    {"059-c1.c1", 0x763ba611, 2097152, 0, 0, 2097152, ROM_BYTE16, 0},
    {"059-c2.c2", 0xe05e8ca6, 2097152, 0, 1, 2097152, ROM_BYTE16, 0},
    {"216-c3.c3", 0x665c9f16, 4194304, 0, 8388608, 4194304, ROM_BYTE16, 0},
    {"216-c4.c4", 0x7f5d03db, 4194304, 0, 8388609, 4194304, ROM_BYTE16, 0},
    {"059-c5.c5", 0x59013f9e, 2097152, 0, 16777216, 2097152, ROM_BYTE16, 0},
    {"059-c6.c6", 0x1c8d5def, 2097152, 0, 16777217, 2097152, ROM_BYTE16, 0},
    {"059-c7.c7", 0xc88f7035, 2097152, 0, 25165824, 2097152, ROM_BYTE16, 0},
    {"059-c8.c8", 0x484ce3ba, 2097152, 0, 25165825, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_kizuna[] = {
    {"cslot1:maincpu", 2097152, 0, chips_kizuna_cslot1_maincpu, N(chips_kizuna_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kizuna_cslot1_fixed, N(chips_kizuna_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_kizuna_cslot1_audiocpu, N(chips_kizuna_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 8388608, 0, chips_kizuna_cslot1_ymsnd_adpcma, N(chips_kizuna_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 29360128, 0, chips_kizuna_cslot1_sprites, N(chips_kizuna_cslot1_sprites)},
};
static const RomLoad chips_kizuna4p_mainbios[] = {
    {"sp-45.sp1", 0x03cc9f6a, 524288, 0, 0, 524288, ROM_SWAP16, 1},
    {"japan-j3.bin", 0xdff6d41f, 131072, 0, 0, 131072, ROM_SWAP16, 2},
};
static const RomRegion regions_kizuna4p[] = {
    {"cslot1:maincpu", 2097152, 0, chips_kizuna_cslot1_maincpu, N(chips_kizuna_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kizuna_cslot1_fixed, N(chips_kizuna_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_kizuna4p_mainbios, N(chips_kizuna4p_mainbios)},
    {"cslot1:audiocpu", 196608, 0, chips_kizuna_cslot1_audiocpu, N(chips_kizuna_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 8388608, 0, chips_kizuna_cslot1_ymsnd_adpcma, N(chips_kizuna_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 29360128, 0, chips_kizuna_cslot1_sprites, N(chips_kizuna_cslot1_sprites)},
};
static const char *const bios_kizuna4p[] = {
    "asia",
    "japan",
};
static const RomLoad chips_samsho4_cslot1_maincpu[] = {
    {"222-p1.p1", 0x1a5cb56d, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"222-p2.sp2", 0xb023cd8b, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_samsho4_cslot1_fixed[] = {
    {"222-s1.s1", 0x8d3d3bf9, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_samsho4_cslot1_audiocpu[] = {
    {"222-m1.m1", 0x7615bc1b, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"222-m1.m1", 0x7615bc1b, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_samsho4_cslot1_ymsnd_adpcma[] = {
    {"222-v1.v1", 0x7d6ba95f, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"222-v2.v2", 0x6c33bb5d, 4194304, 0, 4194304, 4194304, ROM_LINEAR, 0},
    {"222-v3.v3", 0x831ea8c0, 2097152, 0, 8388608, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_samsho4_cslot1_sprites[] = {
    {"222-c1.c1", 0x68f2ed95, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"222-c2.c2", 0xa6e9aff0, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
    {"222-c3.c3", 0xc91b40f4, 4194304, 0, 8388608, 4194304, ROM_BYTE16, 0},
    {"222-c4.c4", 0x359510a4, 4194304, 0, 8388609, 4194304, ROM_BYTE16, 0},
    {"222-c5.c5", 0x9cfbb22d, 4194304, 0, 16777216, 4194304, ROM_BYTE16, 0},
    {"222-c6.c6", 0x685efc32, 4194304, 0, 16777217, 4194304, ROM_BYTE16, 0},
    {"222-c7.c7", 0xd0f86f0d, 4194304, 0, 25165824, 4194304, ROM_BYTE16, 0},
    {"222-c8.c8", 0xadfc50e3, 4194304, 0, 25165825, 4194304, ROM_BYTE16, 0},
};
static const RomRegion regions_samsho4[] = {
    {"cslot1:maincpu", 5242880, 0, chips_samsho4_cslot1_maincpu, N(chips_samsho4_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_samsho4_cslot1_fixed, N(chips_samsho4_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_samsho4_cslot1_audiocpu, N(chips_samsho4_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 10485760, 0, chips_samsho4_cslot1_ymsnd_adpcma, N(chips_samsho4_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 33554432, 0, chips_samsho4_cslot1_sprites, N(chips_samsho4_cslot1_sprites)},
};
static const RomLoad chips_samsho4k_cslot1_maincpu[] = {
    {"222-p1k.p1", 0x06e0a25d, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"222-p2.sp2", 0xb023cd8b, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_samsho4k_cslot1_fixed[] = {
    {"222-s1k.s1", 0xd313687d, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomRegion regions_samsho4k[] = {
    {"cslot1:maincpu", 5242880, 0, chips_samsho4k_cslot1_maincpu, N(chips_samsho4k_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_samsho4k_cslot1_fixed, N(chips_samsho4k_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_samsho4_cslot1_audiocpu, N(chips_samsho4_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 10485760, 0, chips_samsho4_cslot1_ymsnd_adpcma, N(chips_samsho4_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 33554432, 0, chips_samsho4_cslot1_sprites, N(chips_samsho4_cslot1_sprites)},
};
static const RomLoad chips_rbffspec_cslot1_maincpu[] = {
    {"223-p1.p1", 0xf84a2d1d, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"223-p2.sp2", 0xaddd8f08, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_rbffspec_cslot1_fixed[] = {
    {"223-s1.s1", 0x7ecd6e8c, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_rbffspec_cslot1_audiocpu[] = {
    {"223-m1.m1", 0x3fee46bf, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"223-m1.m1", 0x3fee46bf, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_rbffspec_cslot1_ymsnd_adpcma[] = {
    {"223-v1.v1", 0x76673869, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"223-v2.v2", 0x7a275acd, 4194304, 0, 4194304, 4194304, ROM_LINEAR, 0},
    {"223-v3.v3", 0x5a797fd2, 4194304, 0, 8388608, 4194304, ROM_LINEAR, 0},
};
static const RomLoad chips_rbffspec_cslot1_sprites[] = {
    {"223-c1.c1", 0xebab05e2, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"223-c2.c2", 0x641868c3, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
    {"223-c3.c3", 0xca00191f, 4194304, 0, 8388608, 4194304, ROM_BYTE16, 0},
    {"223-c4.c4", 0x1f23d860, 4194304, 0, 8388609, 4194304, ROM_BYTE16, 0},
    {"223-c5.c5", 0x321e362c, 4194304, 0, 16777216, 4194304, ROM_BYTE16, 0},
    {"223-c6.c6", 0xd8fcef90, 4194304, 0, 16777217, 4194304, ROM_BYTE16, 0},
    {"223-c7.c7", 0xbc80dd2d, 4194304, 0, 25165824, 4194304, ROM_BYTE16, 0},
    {"223-c8.c8", 0x5ad62102, 4194304, 0, 25165825, 4194304, ROM_BYTE16, 0},
};
static const RomRegion regions_rbffspec[] = {
    {"cslot1:maincpu", 5242880, 0, chips_rbffspec_cslot1_maincpu, N(chips_rbffspec_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_rbffspec_cslot1_fixed, N(chips_rbffspec_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_rbffspec_cslot1_audiocpu, N(chips_rbffspec_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 12582912, 0, chips_rbffspec_cslot1_ymsnd_adpcma, N(chips_rbffspec_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 33554432, 0, chips_rbffspec_cslot1_sprites, N(chips_rbffspec_cslot1_sprites)},
};
static const RomLoad chips_rbffspeck_cslot1_maincpu[] = {
    {"223-p1k.p1", 0xb78c8391, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"223-p2.sp2", 0xaddd8f08, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomRegion regions_rbffspeck[] = {
    {"cslot1:maincpu", 5242880, 0, chips_rbffspeck_cslot1_maincpu, N(chips_rbffspeck_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_rbffspec_cslot1_fixed, N(chips_rbffspec_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_rbffspec_cslot1_audiocpu, N(chips_rbffspec_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 12582912, 0, chips_rbffspec_cslot1_ymsnd_adpcma, N(chips_rbffspec_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 33554432, 0, chips_rbffspec_cslot1_sprites, N(chips_rbffspec_cslot1_sprites)},
};
static const RomLoad chips_kof97_cslot1_maincpu[] = {
    {"232-p1.p1", 0x7db81ad9, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"232-p2.sp2", 0x158b23f6, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_kof97_cslot1_fixed[] = {
    {"232-s1.s1", 0x8514ecf5, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_kof97_cslot1_audiocpu[] = {
    {"232-m1.m1", 0x45348747, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"232-m1.m1", 0x45348747, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_kof97_cslot1_ymsnd_adpcma[] = {
    {"232-v1.v1", 0x22a2b5b5, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"232-v2.v2", 0x2304e744, 4194304, 0, 4194304, 4194304, ROM_LINEAR, 0},
    {"232-v3.v3", 0x759eb954, 4194304, 0, 8388608, 4194304, ROM_LINEAR, 0},
};
static const RomLoad chips_kof97_cslot1_sprites[] = {
    {"232-c1.c1", 0x5f8bf0a1, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"232-c2.c2", 0xe4d45c81, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
    {"232-c3.c3", 0x581d6618, 8388608, 0, 16777216, 8388608, ROM_BYTE16, 0},
    {"232-c4.c4", 0x49bb1e68, 8388608, 0, 16777217, 8388608, ROM_BYTE16, 0},
    {"232-c5.c5", 0x34fc4e51, 4194304, 0, 33554432, 4194304, ROM_BYTE16, 0},
    {"232-c6.c6", 0x4ff4d47b, 4194304, 0, 33554433, 4194304, ROM_BYTE16, 0},
};
static const RomRegion regions_kof97[] = {
    {"cslot1:maincpu", 5242880, 0, chips_kof97_cslot1_maincpu, N(chips_kof97_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kof97_cslot1_fixed, N(chips_kof97_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_kof97_cslot1_audiocpu, N(chips_kof97_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 12582912, 0, chips_kof97_cslot1_ymsnd_adpcma, N(chips_kof97_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 41943040, 0, chips_kof97_cslot1_sprites, N(chips_kof97_cslot1_sprites)},
};
static const RomLoad chips_kof97h_cslot1_maincpu[] = {
    {"232-pg1.p1", 0x5c2400b7, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"232-p2.sp2", 0x158b23f6, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomRegion regions_kof97h[] = {
    {"cslot1:maincpu", 5242880, 0, chips_kof97h_cslot1_maincpu, N(chips_kof97h_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kof97_cslot1_fixed, N(chips_kof97_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_kof97_cslot1_audiocpu, N(chips_kof97_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 12582912, 0, chips_kof97_cslot1_ymsnd_adpcma, N(chips_kof97_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 41943040, 0, chips_kof97_cslot1_sprites, N(chips_kof97_cslot1_sprites)},
};
static const RomLoad chips_kof97k_cslot1_audiocpu[] = {
    {"232-m1k.m1", 0xbbea9070, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"232-m1k.m1", 0xbbea9070, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomRegion regions_kof97k[] = {
    {"cslot1:maincpu", 5242880, 0, chips_kof97_cslot1_maincpu, N(chips_kof97_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kof97_cslot1_fixed, N(chips_kof97_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_kof97k_cslot1_audiocpu, N(chips_kof97k_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 12582912, 0, chips_kof97_cslot1_ymsnd_adpcma, N(chips_kof97_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 41943040, 0, chips_kof97_cslot1_sprites, N(chips_kof97_cslot1_sprites)},
};
static const RomLoad chips_kof97pls_cslot1_maincpu[] = {
    {"kf97-p1p.bin", 0xc01fda46, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"kf97-p2p.bin", 0x5502b020, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_kof97pls_cslot1_fixed[] = {
    {"kf97-s1p.bin", 0x73254270, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomRegion regions_kof97pls[] = {
    {"cslot1:maincpu", 5242880, 0, chips_kof97pls_cslot1_maincpu, N(chips_kof97pls_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kof97pls_cslot1_fixed, N(chips_kof97pls_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_kof97_cslot1_audiocpu, N(chips_kof97_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 12582912, 0, chips_kof97_cslot1_ymsnd_adpcma, N(chips_kof97_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 41943040, 0, chips_kof97_cslot1_sprites, N(chips_kof97_cslot1_sprites)},
};
static const RomLoad chips_kof97oro_cslot1_maincpu[] = {
    {"orochi-p1.bin", 0x6dcb2946, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"orochi-p21.bin", 0x6e1c4d8c, 2097152, 0, 2097152, 1048576, ROM_SWAP16, 0},
    {"orochi-p21.bin", 0x6e1c4d8c, 2097152, 1048576, 1048576, 1048576, ROM_SWAP16, 0},
    {"orochi-p29.bin", 0x4c7c0221, 2097152, 0, 4194304, 1048576, ROM_SWAP16, 0},
    {"orochi-p29.bin", 0x4c7c0221, 2097152, 1048576, 3145728, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_kof97oro_cslot1_fixed[] = {
    {"orochi-s1.bin", 0x4ee2149a, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_kof97oro_cslot1_audiocpu[] = {
    {"orochi-m1.bin", 0x45348747, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"orochi-m1.bin", 0x45348747, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_kof97oro_cslot1_ymsnd_adpcma[] = {
    {"orochi-v1.bin", 0x22a2b5b5, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"orochi-v2.bin", 0x2304e744, 4194304, 0, 4194304, 4194304, ROM_LINEAR, 0},
    {"orochi-v3.bin", 0x759eb954, 4194304, 0, 8388608, 4194304, ROM_LINEAR, 0},
};
static const RomLoad chips_kof97oro_cslot1_sprites[] = {
    {"orochi-c1.bin", 0xf13e841c, 16777216, 0, 0, 16777216, ROM_BYTE16, 0},
    {"orochi-c2.bin", 0x2db1f6d3, 16777216, 0, 1, 16777216, ROM_BYTE16, 0},
    {"orochi-c51.bin", 0xa90340cb, 2097152, 0, 33554432, 2097152, ROM_BYTE16, 0},
    {"orochi-c61.bin", 0x188e351a, 2097152, 0, 33554433, 2097152, ROM_BYTE16, 0},
    {"orochi-c52.bin", 0xd4eec50a, 2097152, 0, 37748736, 2097152, ROM_BYTE16, 0},
    {"orochi-c62.bin", 0x031b1ad5, 2097152, 0, 37748737, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_kof97oro[] = {
    {"cslot1:maincpu", 5242880, 0, chips_kof97oro_cslot1_maincpu, N(chips_kof97oro_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kof97oro_cslot1_fixed, N(chips_kof97oro_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_kof97oro_cslot1_audiocpu, N(chips_kof97oro_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 12582912, 0, chips_kof97oro_cslot1_ymsnd_adpcma, N(chips_kof97oro_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 41943040, 0, chips_kof97oro_cslot1_sprites, N(chips_kof97oro_cslot1_sprites)},
};
static const RomLoad chips_kog_cslot1_maincpu[] = {
    {"5232-p1.bin", 0xd2413ec6, 2097152, 0, 0, 2097152, ROM_SWAP16, 0},
    {"232-p2.sp2", 0x158b23f6, 4194304, 0, 2097152, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_kog_cslot1_fixed[] = {
    {"5232-s1.bin", 0x0bef69da, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_kog_cslot1_sprites[] = {
    {"5232-c1a.bin", 0x4eab9b0a, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"5232-c2a.bin", 0x697f8fd0, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
    {"5232-c1b.bin", 0x1143fdf3, 8388608, 0, 16777216, 8388608, ROM_BYTE16, 0},
    {"5232-c2b.bin", 0xea82cf8f, 8388608, 0, 16777217, 8388608, ROM_BYTE16, 0},
    {"5232-c3.bin", 0xabd1be07, 4194304, 0, 33554432, 4194304, ROM_BYTE16, 0},
    {"5232-c4.bin", 0xd2bd967b, 4194304, 0, 33554433, 4194304, ROM_BYTE16, 0},
};
static const RomRegion regions_kog[] = {
    {"cslot1:maincpu", 6291456, 0, chips_kog_cslot1_maincpu, N(chips_kog_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kog_cslot1_fixed, N(chips_kog_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_kof97_cslot1_audiocpu, N(chips_kof97_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 12582912, 0, chips_kof97_cslot1_ymsnd_adpcma, N(chips_kof97_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 41943040, 0, chips_kog_cslot1_sprites, N(chips_kog_cslot1_sprites)},
};
static const RomLoad chips_lastblad_cslot1_maincpu[] = {
    {"234-p1.p1", 0xe123a5a3, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"234-p2.sp2", 0x0fdc289e, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_lastblad_cslot1_fixed[] = {
    {"234-s1.s1", 0x95561412, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_lastblad_cslot1_audiocpu[] = {
    {"234-m1.m1", 0x087628ea, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"234-m1.m1", 0x087628ea, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_lastblad_cslot1_ymsnd_adpcma[] = {
    {"234-v1.v1", 0xed66b76f, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"234-v2.v2", 0xa0e7f6e2, 4194304, 0, 4194304, 4194304, ROM_LINEAR, 0},
    {"234-v3.v3", 0xa506e1e2, 4194304, 0, 8388608, 4194304, ROM_LINEAR, 0},
    {"234-v4.v4", 0x0e34157f, 4194304, 0, 12582912, 4194304, ROM_LINEAR, 0},
};
static const RomLoad chips_lastblad_cslot1_sprites[] = {
    {"234-c1.c1", 0x9f7e2bd3, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"234-c2.c2", 0x80623d3c, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
    {"234-c3.c3", 0x91ab1a30, 8388608, 0, 16777216, 8388608, ROM_BYTE16, 0},
    {"234-c4.c4", 0x3d60b037, 8388608, 0, 16777217, 8388608, ROM_BYTE16, 0},
    {"234-c5.c5", 0x1ba80cee, 4194304, 0, 33554432, 4194304, ROM_BYTE16, 0},
    {"234-c6.c6", 0xbeafd091, 4194304, 0, 33554433, 4194304, ROM_BYTE16, 0},
};
static const RomRegion regions_lastblad[] = {
    {"cslot1:maincpu", 5242880, 0, chips_lastblad_cslot1_maincpu, N(chips_lastblad_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_lastblad_cslot1_fixed, N(chips_lastblad_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_lastblad_cslot1_audiocpu, N(chips_lastblad_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_lastblad_cslot1_ymsnd_adpcma, N(chips_lastblad_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 41943040, 0, chips_lastblad_cslot1_sprites, N(chips_lastblad_cslot1_sprites)},
};
static const RomLoad chips_lastbladh_cslot1_maincpu[] = {
    {"234-pg1.p1", 0xcd01c06d, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"234-p2.sp2", 0x0fdc289e, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomRegion regions_lastbladh[] = {
    {"cslot1:maincpu", 5242880, 0, chips_lastbladh_cslot1_maincpu, N(chips_lastbladh_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_lastblad_cslot1_fixed, N(chips_lastblad_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_lastblad_cslot1_audiocpu, N(chips_lastblad_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_lastblad_cslot1_ymsnd_adpcma, N(chips_lastblad_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 41943040, 0, chips_lastblad_cslot1_sprites, N(chips_lastblad_cslot1_sprites)},
};
static const RomLoad chips_lastsold_cslot1_maincpu[] = {
    {"134-p1k.p1", 0x906f3065, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"234-p2.sp2", 0x0fdc289e, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomRegion regions_lastsold[] = {
    {"cslot1:maincpu", 5242880, 0, chips_lastsold_cslot1_maincpu, N(chips_lastsold_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_lastblad_cslot1_fixed, N(chips_lastblad_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_lastblad_cslot1_audiocpu, N(chips_lastblad_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_lastblad_cslot1_ymsnd_adpcma, N(chips_lastblad_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 41943040, 0, chips_lastblad_cslot1_sprites, N(chips_lastblad_cslot1_sprites)},
};
static const RomLoad chips_irrmaze_cslot1_maincpu[] = {
    {"236-p1.p1", 0x4c2ff660, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"236-p1.p1", 0x4c2ff660, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_irrmaze_cslot1_fixed[] = {
    {"236-s1.s1", 0x5d1ca640, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_irrmaze_mainbios[] = {
    {"236-bios.sp1", 0x853e6b96, 131072, 0, 0, 131072, ROM_SWAP16, 1},
    {"236-bios_japan_hack.sp1", 0x02bf4426, 131072, 0, 0, 131072, ROM_SWAP16, 2},
    {"uni-bios_4_0.rom", 0xa7aab458, 131072, 0, 0, 131072, ROM_SWAP16, 3},
    {"uni-bios_3_3.rom", 0x24858466, 131072, 0, 0, 131072, ROM_SWAP16, 4},
    {"uni-bios_3_2.rom", 0xa4e8b9b3, 131072, 0, 0, 131072, ROM_SWAP16, 5},
    {"uni-bios_3_1.rom", 0x0c58093f, 131072, 0, 0, 131072, ROM_SWAP16, 6},
    {"uni-bios_3_0.rom", 0xa97c89a9, 131072, 0, 0, 131072, ROM_SWAP16, 7},
    {"uni-bios_2_3.rom", 0x27664eb5, 131072, 0, 0, 131072, ROM_SWAP16, 8},
    {"uni-bios_2_3o.rom", 0x601720ae, 131072, 0, 0, 131072, ROM_SWAP16, 9},
    {"uni-bios_2_2.rom", 0x2d50996a, 131072, 0, 0, 131072, ROM_SWAP16, 10},
};
static const RomLoad chips_irrmaze_cslot1_audiocpu[] = {
    {"236-m1.m1", 0x880a1abd, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"236-m1.m1", 0x880a1abd, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_irrmaze_cslot1_ymsnd_adpcma[] = {
    {"236-v1.v1", 0x5f89c3b4, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"236-v2.v2", 0x72e3add7, 1048576, 0, 2097152, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_irrmaze_cslot1_sprites[] = {
    {"236-c1.c1", 0xc1d47902, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"236-c2.c2", 0xe15f972e, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
};
static const RomRegion regions_irrmaze[] = {
    {"cslot1:maincpu", 2097152, 0, chips_irrmaze_cslot1_maincpu, N(chips_irrmaze_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_irrmaze_cslot1_fixed, N(chips_irrmaze_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 131072, 0, chips_irrmaze_mainbios, N(chips_irrmaze_mainbios)},
    {"cslot1:audiocpu", 196608, 0, chips_irrmaze_cslot1_audiocpu, N(chips_irrmaze_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 3145728, 0, chips_irrmaze_cslot1_ymsnd_adpcma, N(chips_irrmaze_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 8388608, 0, chips_irrmaze_cslot1_sprites, N(chips_irrmaze_cslot1_sprites)},
};
static const char *const bios_irrmaze[] = {
    "asia-sp1",
    "japan",
    "unibios40",
    "unibios33",
    "unibios32",
    "unibios31",
    "unibios30",
    "unibios23",
    "unibios23o",
    "unibios22",
};
static const RomLoad chips_rbff2_cslot1_maincpu[] = {
    {"240-p1.p1", 0x80e41205, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"240-p2.sp2", 0x960aa88d, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_rbff2_cslot1_fixed[] = {
    {"240-s1.s1", 0xda3b40de, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_rbff2_cslot1_audiocpu[] = {
    {"240-m1.m1", 0xed482791, 262144, 0, 0, 262144, ROM_LINEAR, 0},
    {"240-m1.m1", 0xed482791, 262144, 0, 65536, 262144, ROM_LINEAR, 0},
};
static const RomLoad chips_rbff2_cslot1_ymsnd_adpcma[] = {
    {"240-v1.v1", 0xf796265a, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"240-v2.v2", 0x2cb3f3bb, 4194304, 0, 4194304, 4194304, ROM_LINEAR, 0},
    {"240-v3.v3", 0x8fe1367a, 4194304, 0, 8388608, 4194304, ROM_LINEAR, 0},
    {"240-v4.v4", 0x996704d8, 2097152, 0, 12582912, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_rbff2_cslot1_sprites[] = {
    {"240-c1.c1", 0xeffac504, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"240-c2.c2", 0xed182d44, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
    {"240-c3.c3", 0x22e0330a, 8388608, 0, 16777216, 8388608, ROM_BYTE16, 0},
    {"240-c4.c4", 0xc19a07eb, 8388608, 0, 16777217, 8388608, ROM_BYTE16, 0},
    {"240-c5.c5", 0x244dff5a, 8388608, 0, 33554432, 8388608, ROM_BYTE16, 0},
    {"240-c6.c6", 0x4609e507, 8388608, 0, 33554433, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_rbff2[] = {
    {"cslot1:maincpu", 5242880, 0, chips_rbff2_cslot1_maincpu, N(chips_rbff2_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_rbff2_cslot1_fixed, N(chips_rbff2_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 327680, 0, chips_rbff2_cslot1_audiocpu, N(chips_rbff2_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 14680064, 0, chips_rbff2_cslot1_ymsnd_adpcma, N(chips_rbff2_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 50331648, 0, chips_rbff2_cslot1_sprites, N(chips_rbff2_cslot1_sprites)},
};
static const RomLoad chips_rbff2h_cslot1_maincpu[] = {
    {"240-pg1.p1", 0xb6969780, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"240-p2.sp2", 0x960aa88d, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomRegion regions_rbff2h[] = {
    {"cslot1:maincpu", 5242880, 0, chips_rbff2h_cslot1_maincpu, N(chips_rbff2h_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_rbff2_cslot1_fixed, N(chips_rbff2_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 327680, 0, chips_rbff2_cslot1_audiocpu, N(chips_rbff2_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 14680064, 0, chips_rbff2_cslot1_ymsnd_adpcma, N(chips_rbff2_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 50331648, 0, chips_rbff2_cslot1_sprites, N(chips_rbff2_cslot1_sprites)},
};
static const RomLoad chips_rbff2k_cslot1_maincpu[] = {
    {"140-p1k.p1", 0x965edee1, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"240-p2.sp2", 0x960aa88d, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomRegion regions_rbff2k[] = {
    {"cslot1:maincpu", 5242880, 0, chips_rbff2k_cslot1_maincpu, N(chips_rbff2k_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_rbff2_cslot1_fixed, N(chips_rbff2_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 327680, 0, chips_rbff2_cslot1_audiocpu, N(chips_rbff2_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 14680064, 0, chips_rbff2_cslot1_ymsnd_adpcma, N(chips_rbff2_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 50331648, 0, chips_rbff2_cslot1_sprites, N(chips_rbff2_cslot1_sprites)},
};
static const RomLoad chips_mslug2_cslot1_maincpu[] = {
    {"241-p1.p1", 0x2a53c5da, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"241-p2.sp2", 0x38883f44, 2097152, 0, 1048576, 2097152, ROM_SWAP16, 0},
};
static const RomLoad chips_mslug2_cslot1_fixed[] = {
    {"241-s1.s1", 0xf3d32f0f, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_mslug2_cslot1_audiocpu[] = {
    {"241-m1.m1", 0x94520ebd, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"241-m1.m1", 0x94520ebd, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_mslug2_cslot1_ymsnd_adpcma[] = {
    {"241-v1.v1", 0x99ec20e8, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"241-v2.v2", 0xecb16799, 4194304, 0, 4194304, 4194304, ROM_LINEAR, 0},
};
static const RomLoad chips_mslug2_cslot1_sprites[] = {
    {"241-c1.c1", 0x394b5e0d, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"241-c2.c2", 0xe5806221, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
    {"241-c3.c3", 0x9f6bfa6f, 8388608, 0, 16777216, 8388608, ROM_BYTE16, 0},
    {"241-c4.c4", 0x7d3e306f, 8388608, 0, 16777217, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_mslug2[] = {
    {"cslot1:maincpu", 3145728, 0, chips_mslug2_cslot1_maincpu, N(chips_mslug2_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_mslug2_cslot1_fixed, N(chips_mslug2_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_mslug2_cslot1_audiocpu, N(chips_mslug2_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 8388608, 0, chips_mslug2_cslot1_ymsnd_adpcma, N(chips_mslug2_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 33554432, 0, chips_mslug2_cslot1_sprites, N(chips_mslug2_cslot1_sprites)},
};
static const RomLoad chips_mslug2t_cslot1_maincpu[] = {
    {"941-p1.p1", 0xdf5d6fbc, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"241-p2.sp2", 0x38883f44, 2097152, 0, 1048576, 2097152, ROM_SWAP16, 0},
};
static const RomRegion regions_mslug2t[] = {
    {"cslot1:maincpu", 3145728, 0, chips_mslug2t_cslot1_maincpu, N(chips_mslug2t_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_mslug2_cslot1_fixed, N(chips_mslug2_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_mslug2_cslot1_audiocpu, N(chips_mslug2_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 8388608, 0, chips_mslug2_cslot1_ymsnd_adpcma, N(chips_mslug2_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 33554432, 0, chips_mslug2_cslot1_sprites, N(chips_mslug2_cslot1_sprites)},
};
static const RomLoad chips_kof98_cslot1_maincpu[] = {
    {"242-p1.p1", 0x8893df89, 2097152, 0, 0, 2097152, ROM_SWAP16, 0},
    {"242-p2.sp2", 0x980aba4c, 4194304, 0, 2097152, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_kof98_cslot1_fixed[] = {
    {"242-s1.s1", 0x7f7b4805, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_kof98_cslot1_audiocpu[] = {
    {"242-m1.m1", 0x4ef7016b, 262144, 0, 0, 262144, ROM_LINEAR, 0},
    {"242-m1.m1", 0x4ef7016b, 262144, 0, 65536, 262144, ROM_LINEAR, 0},
};
static const RomLoad chips_kof98_cslot1_ymsnd_adpcma[] = {
    {"242-v1.v1", 0xb9ea8051, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"242-v2.v2", 0xcc11106e, 4194304, 0, 4194304, 4194304, ROM_LINEAR, 0},
    {"242-v3.v3", 0x044ea4e1, 4194304, 0, 8388608, 4194304, ROM_LINEAR, 0},
    {"242-v4.v4", 0x7985ea30, 4194304, 0, 12582912, 4194304, ROM_LINEAR, 0},
};
static const RomLoad chips_kof98_cslot1_sprites[] = {
    {"242-c1.c1", 0xe564ecd6, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"242-c2.c2", 0xbd959b60, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
    {"242-c3.c3", 0x22127b4f, 8388608, 0, 16777216, 8388608, ROM_BYTE16, 0},
    {"242-c4.c4", 0x0b4fa044, 8388608, 0, 16777217, 8388608, ROM_BYTE16, 0},
    {"242-c5.c5", 0x9d10bed3, 8388608, 0, 33554432, 8388608, ROM_BYTE16, 0},
    {"242-c6.c6", 0xda07b6a2, 8388608, 0, 33554433, 8388608, ROM_BYTE16, 0},
    {"242-c7.c7", 0xf6d7a38a, 8388608, 0, 50331648, 8388608, ROM_BYTE16, 0},
    {"242-c8.c8", 0xc823e045, 8388608, 0, 50331649, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_kof98[] = {
    {"cslot1:maincpu", 6291456, 0, chips_kof98_cslot1_maincpu, N(chips_kof98_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kof98_cslot1_fixed, N(chips_kof98_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 327680, 0, chips_kof98_cslot1_audiocpu, N(chips_kof98_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_kof98_cslot1_ymsnd_adpcma, N(chips_kof98_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_kof98_cslot1_sprites, N(chips_kof98_cslot1_sprites)},
};
static const RomLoad chips_kof98a_cslot1_maincpu[] = {
    {"242-p1.p1", 0x8893df89, 2097152, 0, 0, 2097152, ROM_SWAP16, 0},
    {"242-ep1.ep1", 0x3f74a000, 2097152, 0, 2097152, 2097152, ROM_SWAP16, 0},
    {"242-ep2.ep2", 0x6e474841, 2097152, 0, 4194304, 2097152, ROM_SWAP16, 0},
};
static const RomRegion regions_kof98a[] = {
    {"cslot1:maincpu", 6291456, 0, chips_kof98a_cslot1_maincpu, N(chips_kof98a_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kof98_cslot1_fixed, N(chips_kof98_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 327680, 0, chips_kof98_cslot1_audiocpu, N(chips_kof98_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_kof98_cslot1_ymsnd_adpcma, N(chips_kof98_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_kof98_cslot1_sprites, N(chips_kof98_cslot1_sprites)},
};
static const RomLoad chips_kof98k_cslot1_audiocpu[] = {
    {"242-m1k.m1", 0xce12da0c, 262144, 0, 0, 262144, ROM_LINEAR, 0},
    {"242-m1k.m1", 0xce12da0c, 262144, 0, 65536, 262144, ROM_LINEAR, 0},
};
static const RomRegion regions_kof98k[] = {
    {"cslot1:maincpu", 6291456, 0, chips_kof98_cslot1_maincpu, N(chips_kof98_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kof98_cslot1_fixed, N(chips_kof98_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 327680, 0, chips_kof98k_cslot1_audiocpu, N(chips_kof98k_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_kof98_cslot1_ymsnd_adpcma, N(chips_kof98_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_kof98_cslot1_sprites, N(chips_kof98_cslot1_sprites)},
};
static const RomLoad chips_kof98ka_cslot1_audiocpu[] = {
    {"242-mg1k.m1", 0xce9fb07c, 262144, 0, 0, 262144, ROM_LINEAR, 0},
    {"242-mg1k.m1", 0xce9fb07c, 262144, 0, 65536, 262144, ROM_LINEAR, 0},
};
static const RomRegion regions_kof98ka[] = {
    {"cslot1:maincpu", 6291456, 0, chips_kof98_cslot1_maincpu, N(chips_kof98_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kof98_cslot1_fixed, N(chips_kof98_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 327680, 0, chips_kof98ka_cslot1_audiocpu, N(chips_kof98ka_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_kof98_cslot1_ymsnd_adpcma, N(chips_kof98_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_kof98_cslot1_sprites, N(chips_kof98_cslot1_sprites)},
};
static const RomLoad chips_kof98h_cslot1_maincpu[] = {
    {"242-pn1.p1", 0x61ac868a, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"242-p2.sp2", 0x980aba4c, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_kof98h_cslot1_audiocpu[] = {
    {"242-mg1.m1", 0x4e7a6b1b, 262144, 0, 0, 262144, ROM_LINEAR, 0},
    {"242-mg1.m1", 0x4e7a6b1b, 262144, 0, 65536, 262144, ROM_LINEAR, 0},
};
static const RomRegion regions_kof98h[] = {
    {"cslot1:maincpu", 5242880, 0, chips_kof98h_cslot1_maincpu, N(chips_kof98h_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kof98_cslot1_fixed, N(chips_kof98_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 327680, 0, chips_kof98h_cslot1_audiocpu, N(chips_kof98h_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_kof98_cslot1_ymsnd_adpcma, N(chips_kof98_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_kof98_cslot1_sprites, N(chips_kof98_cslot1_sprites)},
};
static const RomLoad chips_lastbld2_cslot1_maincpu[] = {
    {"243-pg1.p1", 0xaf1e6554, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"243-pg2.sp2", 0xadd4a30b, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_lastbld2_cslot1_fixed[] = {
    {"243-s1.s1", 0xc9cd2298, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_lastbld2_cslot1_audiocpu[] = {
    {"243-m1.m1", 0xacf12d10, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"243-m1.m1", 0xacf12d10, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_lastbld2_cslot1_ymsnd_adpcma[] = {
    {"243-v1.v1", 0xf7ee6fbb, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"243-v2.v2", 0xaa9e4df6, 4194304, 0, 4194304, 4194304, ROM_LINEAR, 0},
    {"243-v3.v3", 0x4ac750b2, 4194304, 0, 8388608, 4194304, ROM_LINEAR, 0},
    {"243-v4.v4", 0xf5c64ba6, 4194304, 0, 12582912, 4194304, ROM_LINEAR, 0},
};
static const RomLoad chips_lastbld2_cslot1_sprites[] = {
    {"243-c1.c1", 0x5839444d, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"243-c2.c2", 0xdd087428, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
    {"243-c3.c3", 0x6054cbe0, 8388608, 0, 16777216, 8388608, ROM_BYTE16, 0},
    {"243-c4.c4", 0x8bd2a9d2, 8388608, 0, 16777217, 8388608, ROM_BYTE16, 0},
    {"243-c5.c5", 0x6a503dcf, 8388608, 0, 33554432, 8388608, ROM_BYTE16, 0},
    {"243-c6.c6", 0xec9c36d0, 8388608, 0, 33554433, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_lastbld2[] = {
    {"cslot1:maincpu", 5242880, 0, chips_lastbld2_cslot1_maincpu, N(chips_lastbld2_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_lastbld2_cslot1_fixed, N(chips_lastbld2_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_lastbld2_cslot1_audiocpu, N(chips_lastbld2_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_lastbld2_cslot1_ymsnd_adpcma, N(chips_lastbld2_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 50331648, 0, chips_lastbld2_cslot1_sprites, N(chips_lastbld2_cslot1_sprites)},
};
static const RomLoad chips_neocup98_cslot1_maincpu[] = {
    {"244-p1.p1", 0xf8fdb7a5, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"244-p1.p1", 0xf8fdb7a5, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_neocup98_cslot1_fixed[] = {
    {"244-s1.s1", 0x9bddb697, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_neocup98_cslot1_audiocpu[] = {
    {"244-m1.m1", 0xa701b276, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"244-m1.m1", 0xa701b276, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_neocup98_cslot1_ymsnd_adpcma[] = {
    {"244-v1.v1", 0x79def46d, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"244-v2.v2", 0xb231902f, 2097152, 0, 4194304, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_neocup98_cslot1_sprites[] = {
    {"244-c1.c1", 0xc7a62b23, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"244-c2.c2", 0x33aa0f35, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_neocup98[] = {
    {"cslot1:maincpu", 2097152, 0, chips_neocup98_cslot1_maincpu, N(chips_neocup98_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_neocup98_cslot1_fixed, N(chips_neocup98_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_neocup98_cslot1_audiocpu, N(chips_neocup98_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 6291456, 0, chips_neocup98_cslot1_ymsnd_adpcma, N(chips_neocup98_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 16777216, 0, chips_neocup98_cslot1_sprites, N(chips_neocup98_cslot1_sprites)},
};
static const RomLoad chips_mslugx_cslot1_maincpu[] = {
    {"250-p1.p1", 0x81f1f60b, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"250-p2.ep1", 0x1fda2e12, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_mslugx_cslot1_fixed[] = {
    {"250-s1.s1", 0xfb6f441d, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_mslugx_cslot1_audiocpu[] = {
    {"250-m1.m1", 0xfd42a842, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"250-m1.m1", 0xfd42a842, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_mslugx_cslot1_ymsnd_adpcma[] = {
    {"250-v1.v1", 0xc79ede73, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"250-v2.v2", 0xea9aabe1, 4194304, 0, 4194304, 4194304, ROM_LINEAR, 0},
    {"250-v3.v3", 0x2ca65102, 2097152, 0, 8388608, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_mslugx_cslot1_sprites[] = {
    {"250-c1.c1", 0x09a52c6f, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"250-c2.c2", 0x31679821, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
    {"250-c3.c3", 0xfd602019, 8388608, 0, 16777216, 8388608, ROM_BYTE16, 0},
    {"250-c4.c4", 0x31354513, 8388608, 0, 16777217, 8388608, ROM_BYTE16, 0},
    {"250-c5.c5", 0xa4b56124, 8388608, 0, 33554432, 8388608, ROM_BYTE16, 0},
    {"250-c6.c6", 0x83e3e69d, 8388608, 0, 33554433, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_mslugx[] = {
    {"cslot1:maincpu", 5242880, 0, chips_mslugx_cslot1_maincpu, N(chips_mslugx_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_mslugx_cslot1_fixed, N(chips_mslugx_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_mslugx_cslot1_audiocpu, N(chips_mslugx_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 10485760, 0, chips_mslugx_cslot1_ymsnd_adpcma, N(chips_mslugx_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 50331648, 0, chips_mslugx_cslot1_sprites, N(chips_mslugx_cslot1_sprites)},
};
static const RomLoad chips_kof99_cslot1_maincpu[] = {
    {"ka.neo-sma", 0x7766d09e, 262144, 0, 786432, 262144, ROM_SWAP16, 0},
    {"251-p1.p1", 0x006e4532, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
    {"251-p2.p2", 0x90175f15, 4194304, 0, 5242880, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_kof99_cslot1_fixed[] = {
    {NULL, 0, 0, 0, 0, 131072, ROM_FILL, 0},
};
static const RomLoad chips_kof99_cslot1_audiocpu[] = {
    {"251-m1.m1", 0x5e74539c, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"251-m1.m1", 0x5e74539c, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_kof99_cslot1_ymsnd_adpcma[] = {
    {"251-v1.v1", 0xef2eecc8, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"251-v2.v2", 0x73e211ca, 4194304, 0, 4194304, 4194304, ROM_LINEAR, 0},
    {"251-v3.v3", 0x821901da, 4194304, 0, 8388608, 4194304, ROM_LINEAR, 0},
    {"251-v4.v4", 0xb49e6178, 2097152, 0, 12582912, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_kof99_cslot1_sprites[] = {
    {"251-c1.c1", 0x0f9e93fe, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"251-c2.c2", 0xe71e2ea3, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
    {"251-c3.c3", 0x238755d2, 8388608, 0, 16777216, 8388608, ROM_BYTE16, 0},
    {"251-c4.c4", 0x438c8b22, 8388608, 0, 16777217, 8388608, ROM_BYTE16, 0},
    {"251-c5.c5", 0x0b0abd0a, 8388608, 0, 33554432, 8388608, ROM_BYTE16, 0},
    {"251-c6.c6", 0x65bbf281, 8388608, 0, 33554433, 8388608, ROM_BYTE16, 0},
    {"251-c7.c7", 0xff65f62e, 8388608, 0, 50331648, 8388608, ROM_BYTE16, 0},
    {"251-c8.c8", 0x8d921c68, 8388608, 0, 50331649, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_kof99[] = {
    {"cslot1:maincpu", 9437184, 0, chips_kof99_cslot1_maincpu, N(chips_kof99_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 131072, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_kof99_cslot1_audiocpu, N(chips_kof99_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 14680064, 0, chips_kof99_cslot1_ymsnd_adpcma, N(chips_kof99_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_kof99_cslot1_sprites, N(chips_kof99_cslot1_sprites)},
};
static const RomLoad chips_kof99h_cslot1_maincpu[] = {
    {"kc.neo-sma", 0x6c9d0647, 262144, 0, 786432, 262144, ROM_SWAP16, 0},
    {"251-p1.p1", 0x006e4532, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
    {"251-pg2.p2", 0xd9057f51, 4194304, 0, 5242880, 4194304, ROM_SWAP16, 0},
};
static const RomRegion regions_kof99h[] = {
    {"cslot1:maincpu", 9437184, 0, chips_kof99h_cslot1_maincpu, N(chips_kof99h_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 131072, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_kof99_cslot1_audiocpu, N(chips_kof99_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 14680064, 0, chips_kof99_cslot1_ymsnd_adpcma, N(chips_kof99_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_kof99_cslot1_sprites, N(chips_kof99_cslot1_sprites)},
};
static const RomLoad chips_kof99e_cslot1_maincpu[] = {
    {"ka.neo-sma", 0x7766d09e, 262144, 0, 786432, 262144, ROM_SWAP16, 0},
    {"251-ep1.p1", 0x1e8d692d, 2097152, 0, 1048576, 2097152, ROM_SWAP16, 0},
    {"251-ep2.p2", 0xd6206e5a, 2097152, 0, 3145728, 2097152, ROM_SWAP16, 0},
    {"251-ep3.p3", 0xd58c3ef8, 2097152, 0, 5242880, 2097152, ROM_SWAP16, 0},
    {"251-ep4.p4", 0x52de02ae, 2097152, 0, 7340032, 2097152, ROM_SWAP16, 0},
};
static const RomRegion regions_kof99e[] = {
    {"cslot1:maincpu", 9437184, 0, chips_kof99e_cslot1_maincpu, N(chips_kof99e_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 131072, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_kof99_cslot1_audiocpu, N(chips_kof99_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 14680064, 0, chips_kof99_cslot1_ymsnd_adpcma, N(chips_kof99_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_kof99_cslot1_sprites, N(chips_kof99_cslot1_sprites)},
};
static const RomLoad chips_kof99k_cslot1_maincpu[] = {
    {"kb.neo-sma", 0x9fccc688, 262144, 0, 786432, 262144, ROM_SWAP16, 0},
    {"151-pg1k.p1", 0xef259292, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
    {"151-pg2k.p2", 0xf3898ec2, 4194304, 0, 5242880, 4194304, ROM_SWAP16, 0},
};
static const RomRegion regions_kof99k[] = {
    {"cslot1:maincpu", 9437184, 0, chips_kof99k_cslot1_maincpu, N(chips_kof99k_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 131072, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_kof99_cslot1_audiocpu, N(chips_kof99_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 14680064, 0, chips_kof99_cslot1_ymsnd_adpcma, N(chips_kof99_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_kof99_cslot1_sprites, N(chips_kof99_cslot1_sprites)},
};
static const RomLoad chips_kof99ka_cslot1_maincpu[] = {
    {"152-p1.p1", 0xf2c7ddfa, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"152-p2.sp2", 0x274ef47a, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomRegion regions_kof99ka[] = {
    {"cslot1:maincpu", 5242880, 0, chips_kof99ka_cslot1_maincpu, N(chips_kof99ka_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 131072, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_kof99_cslot1_audiocpu, N(chips_kof99_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 14680064, 0, chips_kof99_cslot1_ymsnd_adpcma, N(chips_kof99_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_kof99_cslot1_sprites, N(chips_kof99_cslot1_sprites)},
};
static const RomLoad chips_kof99p_cslot1_maincpu[] = {
    {"proto_251-p1.p1", 0xf37929c4, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"proto_251-p2.p2", 0x739742ad, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_kof99p_cslot1_fixed[] = {
    {"proto_251-s1.s1", 0xfb1498ed, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_kof99p_cslot1_sprites[] = {
    {"proto_251-c1.c1", 0xe5d8ffa4, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"proto_251-c2.c2", 0xd822778f, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
    {"proto_251-c3.c3", 0xf20959e8, 8388608, 0, 16777216, 8388608, ROM_BYTE16, 0},
    {"proto_251-c4.c4", 0x54ffbe9f, 8388608, 0, 16777217, 8388608, ROM_BYTE16, 0},
    {"proto_251-c5.c5", 0xd87a3bbc, 8388608, 0, 33554432, 8388608, ROM_BYTE16, 0},
    {"proto_251-c6.c6", 0x4d40a691, 8388608, 0, 33554433, 8388608, ROM_BYTE16, 0},
    {"proto_251-c7.c7", 0xa4479a58, 8388608, 0, 50331648, 8388608, ROM_BYTE16, 0},
    {"proto_251-c8.c8", 0xead513ce, 8388608, 0, 50331649, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_kof99p[] = {
    {"cslot1:maincpu", 5242880, 0, chips_kof99p_cslot1_maincpu, N(chips_kof99p_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kof99p_cslot1_fixed, N(chips_kof99p_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_kof99_cslot1_audiocpu, N(chips_kof99_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 14680064, 0, chips_kof99_cslot1_ymsnd_adpcma, N(chips_kof99_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_kof99p_cslot1_sprites, N(chips_kof99p_cslot1_sprites)},
};
static const RomLoad chips_garou_cslot1_maincpu[] = {
    {"kf.neo-sma", 0x98bc93dc, 262144, 0, 786432, 262144, ROM_SWAP16, 0},
    {"253-ep1.p1", 0xea3171a4, 2097152, 0, 1048576, 2097152, ROM_SWAP16, 0},
    {"253-ep2.p2", 0x382f704b, 2097152, 0, 3145728, 2097152, ROM_SWAP16, 0},
    {"253-ep3.p3", 0xe395bfdd, 2097152, 0, 5242880, 2097152, ROM_SWAP16, 0},
    {"253-ep4.p4", 0xda92c08e, 2097152, 0, 7340032, 2097152, ROM_SWAP16, 0},
};
static const RomLoad chips_garou_cslot1_audiocpu[] = {
    {"253-m1.m1", 0x36a806be, 262144, 0, 0, 262144, ROM_LINEAR, 0},
    {"253-m1.m1", 0x36a806be, 262144, 0, 65536, 262144, ROM_LINEAR, 0},
};
static const RomLoad chips_garou_cslot1_ymsnd_adpcma[] = {
    {"253-v1.v1", 0x263e388c, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"253-v2.v2", 0x2c6bc7be, 4194304, 0, 4194304, 4194304, ROM_LINEAR, 0},
    {"253-v3.v3", 0x0425b27d, 4194304, 0, 8388608, 4194304, ROM_LINEAR, 0},
    {"253-v4.v4", 0xa54be8a9, 4194304, 0, 12582912, 4194304, ROM_LINEAR, 0},
};
static const RomLoad chips_garou_cslot1_sprites[] = {
    {"253-c1.c1", 0x0603e046, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"253-c2.c2", 0x0917d2a4, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
    {"253-c3.c3", 0x6737c92d, 8388608, 0, 16777216, 8388608, ROM_BYTE16, 0},
    {"253-c4.c4", 0x5ba92ec6, 8388608, 0, 16777217, 8388608, ROM_BYTE16, 0},
    {"253-c5.c5", 0x3eab5557, 8388608, 0, 33554432, 8388608, ROM_BYTE16, 0},
    {"253-c6.c6", 0x308d098b, 8388608, 0, 33554433, 8388608, ROM_BYTE16, 0},
    {"253-c7.c7", 0xc0e995ae, 8388608, 0, 50331648, 8388608, ROM_BYTE16, 0},
    {"253-c8.c8", 0x21a11303, 8388608, 0, 50331649, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_garou[] = {
    {"cslot1:maincpu", 9437184, 0, chips_garou_cslot1_maincpu, N(chips_garou_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 524288, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 327680, 0, chips_garou_cslot1_audiocpu, N(chips_garou_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_garou_cslot1_ymsnd_adpcma, N(chips_garou_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_garou_cslot1_sprites, N(chips_garou_cslot1_sprites)},
};
static const RomLoad chips_garouh_cslot1_maincpu[] = {
    {"ke.neo-sma", 0x96c72233, 262144, 0, 786432, 262144, ROM_SWAP16, 0},
    {"253-p1.p1", 0x18ae5d7e, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
    {"253-p2.p2", 0xafffa779, 4194304, 0, 5242880, 4194304, ROM_SWAP16, 0},
};
static const RomRegion regions_garouh[] = {
    {"cslot1:maincpu", 9437184, 0, chips_garouh_cslot1_maincpu, N(chips_garouh_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 524288, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 327680, 0, chips_garou_cslot1_audiocpu, N(chips_garou_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_garou_cslot1_ymsnd_adpcma, N(chips_garou_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_garou_cslot1_sprites, N(chips_garou_cslot1_sprites)},
};
static const RomLoad chips_garouha_cslot1_maincpu[] = {
    {"neo-sma", 0x9aa450e6, 262144, 0, 786432, 262144, ROM_SWAP16, 0},
    {"253-ep1.p1", 0xea3171a4, 2097152, 0, 1048576, 2097152, ROM_SWAP16, 0},
    {"253-ep2.p2", 0x382f704b, 2097152, 0, 3145728, 2097152, ROM_SWAP16, 0},
    {"253-ep3.p3", 0xe395bfdd, 2097152, 0, 5242880, 2097152, ROM_SWAP16, 0},
    {"253-ep4.p4", 0xda92c08e, 2097152, 0, 7340032, 2097152, ROM_SWAP16, 0},
};
static const RomRegion regions_garouha[] = {
    {"cslot1:maincpu", 9437184, 0, chips_garouha_cslot1_maincpu, N(chips_garouha_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 524288, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 327680, 0, chips_garou_cslot1_audiocpu, N(chips_garou_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_garou_cslot1_ymsnd_adpcma, N(chips_garou_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_garou_cslot1_sprites, N(chips_garou_cslot1_sprites)},
};
static const RomLoad chips_garoup_cslot1_maincpu[] = {
    {"proto_253-p1.p1", 0xc72f0c16, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"proto_253-p2.p2", 0xbf8de565, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_garoup_cslot1_fixed[] = {
    {"proto_253-s1.s1", 0x779989de, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_garoup_cslot1_audiocpu[] = {
    {"proto_253-m1.m1", 0xbbe464f7, 262144, 0, 0, 262144, ROM_LINEAR, 0},
    {"proto_253-m1.m1", 0xbbe464f7, 262144, 0, 65536, 262144, ROM_LINEAR, 0},
};
static const RomLoad chips_garoup_cslot1_ymsnd_adpcma[] = {
    {"proto_253-v1.v1", 0x274f3923, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"proto_253-v2.v2", 0x8f86dabe, 4194304, 0, 4194304, 4194304, ROM_LINEAR, 0},
    {"proto_253-v3.v3", 0x05fd06cd, 4194304, 0, 8388608, 4194304, ROM_LINEAR, 0},
    {"proto_253-v4.v4", 0x14984063, 4194304, 0, 12582912, 4194304, ROM_LINEAR, 0},
};
static const RomLoad chips_garoup_cslot1_sprites[] = {
    {"proto_253-c1.c1", 0x5bb5d137, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"proto_253-c2.c2", 0x5c8d2960, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
    {"proto_253-c3.c3", 0x234d16fc, 8388608, 0, 16777216, 8388608, ROM_BYTE16, 0},
    {"proto_253-c4.c4", 0xb9b5b993, 8388608, 0, 16777217, 8388608, ROM_BYTE16, 0},
    {"proto_253-c5.c5", 0x722615d2, 8388608, 0, 33554432, 8388608, ROM_BYTE16, 0},
    {"proto_253-c6.c6", 0x0a6fab38, 8388608, 0, 33554433, 8388608, ROM_BYTE16, 0},
    {"proto_253-c7.c7", 0xd68e806f, 8388608, 0, 50331648, 8388608, ROM_BYTE16, 0},
    {"proto_253-c8.c8", 0xf778fe99, 8388608, 0, 50331649, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_garoup[] = {
    {"cslot1:maincpu", 5242880, 0, chips_garoup_cslot1_maincpu, N(chips_garoup_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_garoup_cslot1_fixed, N(chips_garoup_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 327680, 0, chips_garoup_cslot1_audiocpu, N(chips_garoup_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_garoup_cslot1_ymsnd_adpcma, N(chips_garoup_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_garoup_cslot1_sprites, N(chips_garoup_cslot1_sprites)},
};
static const RomLoad chips_garoubl_cslot1_maincpu[] = {
    {"garou-p1.bin", 0xfd446d59, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"garou-p2.bin", 0x3fb10a84, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_garoubl_cslot1_fixed[] = {
    {"garou-s1.bin", 0xdf720e33, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_garoubl_cslot1_audiocpu[] = {
    {"garou-m1.bin", 0x7c51d002, 524288, 0, 0, 524288, ROM_LINEAR, 0},
    {"garou-m1.bin", 0x7c51d002, 524288, 0, 65536, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_garoubl_cslot1_ymsnd_adpcma[] = {
    {"garou-v1.bin", 0x98d736e4, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"garou-v2.bin", 0xeb43c03f, 4194304, 0, 4194304, 4194304, ROM_LINEAR, 0},
    {"garou-v3.bin", 0x10a0f814, 4194304, 0, 8388608, 4194304, ROM_LINEAR, 0},
    {"garou-v4.bin", 0x8918fdd3, 4194304, 0, 12582912, 4194304, ROM_LINEAR, 0},
};
static const RomLoad chips_garoubl_cslot1_sprites[] = {
    {"garou-c1.bin", 0xe2ac83fa, 16777216, 0, 0, 16777216, ROM_BYTE16, 0},
    {"garou-c2.bin", 0x7c344b24, 16777216, 0, 1, 16777216, ROM_BYTE16, 0},
    {"garou-c3.bin", 0xd3aec5a6, 16777216, 0, 33554432, 16777216, ROM_BYTE16, 0},
    {"garou-c4.bin", 0xe02a242d, 16777216, 0, 33554433, 16777216, ROM_BYTE16, 0},
};
static const RomRegion regions_garoubl[] = {
    {"cslot1:maincpu", 5242880, 0, chips_garoubl_cslot1_maincpu, N(chips_garoubl_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_garoubl_cslot1_fixed, N(chips_garoubl_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 0, chips_garoubl_cslot1_audiocpu, N(chips_garoubl_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_garoubl_cslot1_ymsnd_adpcma, N(chips_garoubl_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_garoubl_cslot1_sprites, N(chips_garoubl_cslot1_sprites)},
};
static const RomLoad chips_mslug3_cslot1_maincpu[] = {
    {"green.neo-sma", 0x9cd55736, 262144, 0, 786432, 262144, ROM_SWAP16, 0},
    {"256-pg1.p1", 0xb07edfd5, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
    {"256-pg2.p2", 0x6097c26b, 4194304, 0, 5242880, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_mslug3_cslot1_audiocpu[] = {
    {"256-m1.m1", 0xeaeec116, 524288, 0, 0, 524288, ROM_LINEAR, 0},
    {"256-m1.m1", 0xeaeec116, 524288, 0, 65536, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_mslug3_cslot1_ymsnd_adpcma[] = {
    {"256-v1.v1", 0xf2690241, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"256-v2.v2", 0x7e2a10bd, 4194304, 0, 4194304, 4194304, ROM_LINEAR, 0},
    {"256-v3.v3", 0x0eaec17c, 4194304, 0, 8388608, 4194304, ROM_LINEAR, 0},
    {"256-v4.v4", 0x9b4b22d4, 4194304, 0, 12582912, 4194304, ROM_LINEAR, 0},
};
static const RomLoad chips_mslug3_cslot1_sprites[] = {
    {"256-c1.c1", 0x5a79c34e, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"256-c2.c2", 0x944c362c, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
    {"256-c3.c3", 0x6e69d36f, 8388608, 0, 16777216, 8388608, ROM_BYTE16, 0},
    {"256-c4.c4", 0xb755b4eb, 8388608, 0, 16777217, 8388608, ROM_BYTE16, 0},
    {"256-c5.c5", 0x7aacab47, 8388608, 0, 33554432, 8388608, ROM_BYTE16, 0},
    {"256-c6.c6", 0xc698fd5d, 8388608, 0, 33554433, 8388608, ROM_BYTE16, 0},
    {"256-c7.c7", 0xcfceddd2, 8388608, 0, 50331648, 8388608, ROM_BYTE16, 0},
    {"256-c8.c8", 0x4d9be34c, 8388608, 0, 50331649, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_mslug3[] = {
    {"cslot1:maincpu", 9437184, 0, chips_mslug3_cslot1_maincpu, N(chips_mslug3_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 524288, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 0, chips_mslug3_cslot1_audiocpu, N(chips_mslug3_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_mslug3_cslot1_ymsnd_adpcma, N(chips_mslug3_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_mslug3_cslot1_sprites, N(chips_mslug3_cslot1_sprites)},
};
static const RomLoad chips_mslug3a_cslot1_maincpu[] = {
    {"white.neo-sma", 0xc60d29b2, 262144, 0, 786432, 262144, ROM_SWAP16, 0},
    {"256.p1", 0xa1177628, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
    {"256.p2", 0x9b659826, 4194304, 0, 5242880, 4194304, ROM_SWAP16, 0},
};
static const RomRegion regions_mslug3a[] = {
    {"cslot1:maincpu", 9437184, 0, chips_mslug3a_cslot1_maincpu, N(chips_mslug3a_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 524288, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 0, chips_mslug3_cslot1_audiocpu, N(chips_mslug3_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_mslug3_cslot1_ymsnd_adpcma, N(chips_mslug3_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_mslug3_cslot1_sprites, N(chips_mslug3_cslot1_sprites)},
};
static const RomLoad chips_mslug3h_cslot1_maincpu[] = {
    {"256-ph1.p1", 0x9c42ca85, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"256-ph2.sp2", 0x1f3d8ce8, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomRegion regions_mslug3h[] = {
    {"cslot1:maincpu", 5242880, 0, chips_mslug3h_cslot1_maincpu, N(chips_mslug3h_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 524288, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 0, chips_mslug3_cslot1_audiocpu, N(chips_mslug3_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_mslug3_cslot1_ymsnd_adpcma, N(chips_mslug3_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_mslug3_cslot1_sprites, N(chips_mslug3_cslot1_sprites)},
};
static const RomLoad chips_mslug3b6_cslot1_maincpu[] = {
    {"299-p1.bin", 0x5f2fe228, 2097152, 0, 0, 2097152, ROM_SWAP16, 0},
    {"299-p2.bin", 0x193fa835, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_mslug3b6_cslot1_fixed[] = {
    {"299-s1.bin", 0x6f8b9635, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomRegion regions_mslug3b6[] = {
    {"cslot1:maincpu", 5242880, 0, chips_mslug3b6_cslot1_maincpu, N(chips_mslug3b6_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_mslug3b6_cslot1_fixed, N(chips_mslug3b6_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 0, chips_mslug3_cslot1_audiocpu, N(chips_mslug3_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_mslug3_cslot1_ymsnd_adpcma, N(chips_mslug3_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_mslug3_cslot1_sprites, N(chips_mslug3_cslot1_sprites)},
};
static const RomLoad chips_kof2000_cslot1_maincpu[] = {
    {"neo-sma", 0x71c6e6bb, 262144, 0, 786432, 262144, ROM_SWAP16, 0},
    {"257-p1.p1", 0x60947b4c, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
    {"257-p2.p2", 0x1b7ec415, 4194304, 0, 5242880, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_kof2000_cslot1_audiocrypt[] = {
    {"257-m1.m1", 0x4b749113, 262144, 0, 0, 262144, ROM_LINEAR, 0},
};
static const RomLoad chips_kof2000_cslot1_ymsnd_adpcma[] = {
    {"257-v1.v1", 0x17cde847, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"257-v2.v2", 0x1afb20ff, 4194304, 0, 4194304, 4194304, ROM_LINEAR, 0},
    {"257-v3.v3", 0x4605036a, 4194304, 0, 8388608, 4194304, ROM_LINEAR, 0},
    {"257-v4.v4", 0x764bbd6b, 4194304, 0, 12582912, 4194304, ROM_LINEAR, 0},
};
static const RomLoad chips_kof2000_cslot1_sprites[] = {
    {"257-c1.c1", 0xcef1cdfa, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"257-c2.c2", 0xf7bf0003, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
    {"257-c3.c3", 0x101e6560, 8388608, 0, 16777216, 8388608, ROM_BYTE16, 0},
    {"257-c4.c4", 0xbd2fc1b1, 8388608, 0, 16777217, 8388608, ROM_BYTE16, 0},
    {"257-c5.c5", 0x89775412, 8388608, 0, 33554432, 8388608, ROM_BYTE16, 0},
    {"257-c6.c6", 0xfa7200d5, 8388608, 0, 33554433, 8388608, ROM_BYTE16, 0},
    {"257-c7.c7", 0x7da11fe4, 8388608, 0, 50331648, 8388608, ROM_BYTE16, 0},
    {"257-c8.c8", 0xb1afa60b, 8388608, 0, 50331649, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_kof2000[] = {
    {"cslot1:maincpu", 9437184, 0, chips_kof2000_cslot1_maincpu, N(chips_kof2000_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 524288, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 255, NULL, 0},
    {"cslot1:audiocrypt", 524288, 0, chips_kof2000_cslot1_audiocrypt, N(chips_kof2000_cslot1_audiocrypt)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_kof2000_cslot1_ymsnd_adpcma, N(chips_kof2000_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_kof2000_cslot1_sprites, N(chips_kof2000_cslot1_sprites)},
};
static const RomLoad chips_kof2000n_cslot1_maincpu[] = {
    {"257-pg1.p1", 0x5f809dbe, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"257-pg2.sp2", 0x693c2c5e, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomRegion regions_kof2000n[] = {
    {"cslot1:maincpu", 5242880, 0, chips_kof2000n_cslot1_maincpu, N(chips_kof2000n_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 524288, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 255, NULL, 0},
    {"cslot1:audiocrypt", 524288, 0, chips_kof2000_cslot1_audiocrypt, N(chips_kof2000_cslot1_audiocrypt)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_kof2000_cslot1_ymsnd_adpcma, N(chips_kof2000_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_kof2000_cslot1_sprites, N(chips_kof2000_cslot1_sprites)},
};
static const RomLoad chips_zupapa_cslot1_maincpu[] = {
    {"070-p1.p1", 0x5a96203e, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_zupapa_cslot1_audiocpu[] = {
    {"070-epr.m1", 0x5a3b3191, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"070-epr.m1", 0x5a3b3191, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_zupapa_cslot1_ymsnd_adpcma[] = {
    {"070-v1.v1", 0xd3a7e1ff, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_zupapa_cslot1_sprites[] = {
    {"070-c1.c1", 0xf8ad02d8, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"070-c2.c2", 0x70156dde, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_zupapa[] = {
    {"cslot1:maincpu", 1048576, 0, chips_zupapa_cslot1_maincpu, N(chips_zupapa_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 131072, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_zupapa_cslot1_audiocpu, N(chips_zupapa_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_zupapa_cslot1_ymsnd_adpcma, N(chips_zupapa_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 16777216, 0, chips_zupapa_cslot1_sprites, N(chips_zupapa_cslot1_sprites)},
};
static const RomLoad chips_sengoku3_cslot1_maincpu[] = {
    {"261-ph1.p1", 0xe0d4bc0a, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"261-ph1.p1", 0xe0d4bc0a, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_sengoku3_cslot1_audiocpu[] = {
    {"261-m1.m1", 0x7d501c39, 524288, 0, 0, 524288, ROM_LINEAR, 0},
    {"261-m1.m1", 0x7d501c39, 524288, 0, 65536, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_sengoku3_cslot1_ymsnd_adpcma[] = {
    {"261-v1.v1", 0x64c30081, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"261-v2.v2", 0x392a9c47, 4194304, 0, 4194304, 4194304, ROM_LINEAR, 0},
    {"261-v3.v3", 0xc1a7ebe3, 4194304, 0, 8388608, 4194304, ROM_LINEAR, 0},
    {"261-v4.v4", 0x9000d085, 2097152, 0, 12582912, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_sengoku3_cslot1_sprites[] = {
    {"261-c1.c1", 0xded84d9c, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"261-c2.c2", 0xb8eb4348, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
    {"261-c3.c3", 0x84e2034a, 8388608, 0, 16777216, 8388608, ROM_BYTE16, 0},
    {"261-c4.c4", 0x0b45ae53, 8388608, 0, 16777217, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_sengoku3[] = {
    {"cslot1:maincpu", 2097152, 0, chips_sengoku3_cslot1_maincpu, N(chips_sengoku3_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 131072, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 0, chips_sengoku3_cslot1_audiocpu, N(chips_sengoku3_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 14680064, 0, chips_sengoku3_cslot1_ymsnd_adpcma, N(chips_sengoku3_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 33554432, 0, chips_sengoku3_cslot1_sprites, N(chips_sengoku3_cslot1_sprites)},
};
static const RomLoad chips_sengoku3a_cslot1_maincpu[] = {
    {"261-pg1.p1", 0x5b557201, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"261-pg1.p1", 0x5b557201, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomRegion regions_sengoku3a[] = {
    {"cslot1:maincpu", 2097152, 0, chips_sengoku3a_cslot1_maincpu, N(chips_sengoku3a_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 131072, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 0, chips_sengoku3_cslot1_audiocpu, N(chips_sengoku3_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 14680064, 0, chips_sengoku3_cslot1_ymsnd_adpcma, N(chips_sengoku3_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 33554432, 0, chips_sengoku3_cslot1_sprites, N(chips_sengoku3_cslot1_sprites)},
};
static const RomLoad chips_kof2001_cslot1_maincpu[] = {
    {"262-p1-08-e0.p1", 0x9381750d, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"262-p2-08-e0.sp2", 0x8e0d8329, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_kof2001_cslot1_audiocrypt[] = {
    {"265-262-m1.m1", 0xa7f8119f, 262144, 0, 0, 262144, ROM_LINEAR, 0},
};
static const RomLoad chips_kof2001_cslot1_ymsnd_adpcma[] = {
    {"262-v1-08-e0.v1", 0x83d49ecf, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"262-v2-08-e0.v2", 0x003f1843, 4194304, 0, 4194304, 4194304, ROM_LINEAR, 0},
    {"262-v3-08-e0.v3", 0x2ae38dbe, 4194304, 0, 8388608, 4194304, ROM_LINEAR, 0},
    {"262-v4-08-e0.v4", 0x26ec4dd9, 4194304, 0, 12582912, 4194304, ROM_LINEAR, 0},
};
static const RomLoad chips_kof2001_cslot1_sprites[] = {
    {"262-c1-08-e0.c1", 0x99cc785a, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"262-c2-08-e0.c2", 0x50368cbf, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
    {"262-c3-08-e0.c3", 0xfb14ff87, 8388608, 0, 16777216, 8388608, ROM_BYTE16, 0},
    {"262-c4-08-e0.c4", 0x4397faf8, 8388608, 0, 16777217, 8388608, ROM_BYTE16, 0},
    {"262-c5-08-e0.c5", 0x91f24be4, 8388608, 0, 33554432, 8388608, ROM_BYTE16, 0},
    {"262-c6-08-e0.c6", 0xa31e4403, 8388608, 0, 33554433, 8388608, ROM_BYTE16, 0},
    {"262-c7-08-e0.c7", 0x54d9d1ec, 8388608, 0, 50331648, 8388608, ROM_BYTE16, 0},
    {"262-c8-08-e0.c8", 0x59289a6b, 8388608, 0, 50331649, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_kof2001[] = {
    {"cslot1:maincpu", 5242880, 0, chips_kof2001_cslot1_maincpu, N(chips_kof2001_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 131072, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 255, NULL, 0},
    {"cslot1:audiocrypt", 524288, 0, chips_kof2001_cslot1_audiocrypt, N(chips_kof2001_cslot1_audiocrypt)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_kof2001_cslot1_ymsnd_adpcma, N(chips_kof2001_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_kof2001_cslot1_sprites, N(chips_kof2001_cslot1_sprites)},
};
static const RomLoad chips_kof2001h_cslot1_maincpu[] = {
    {"262-pg1.p1", 0x2af7e741, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"262-pg2.sp2", 0x91eea062, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomRegion regions_kof2001h[] = {
    {"cslot1:maincpu", 5242880, 0, chips_kof2001h_cslot1_maincpu, N(chips_kof2001h_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 131072, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 255, NULL, 0},
    {"cslot1:audiocrypt", 524288, 0, chips_kof2001_cslot1_audiocrypt, N(chips_kof2001_cslot1_audiocrypt)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_kof2001_cslot1_ymsnd_adpcma, N(chips_kof2001_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_kof2001_cslot1_sprites, N(chips_kof2001_cslot1_sprites)},
};
static const RomLoad chips_cthd2003_cslot1_maincpu[] = {
    {"5003-p1.bin", 0xbb7602c1, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"5003-p2.bin", 0xadc1c22b, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_cthd2003_cslot1_fixed[] = {
    {"5003-s1.bin", 0x5ba29aab, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_cthd2003_cslot1_audiocpu[] = {
    {"5003-m1.bin", 0x1a8c274b, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"5003-m1.bin", 0x1a8c274b, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_cthd2003_cslot1_sprites[] = {
    {"5003-c1.bin", 0x68f54b67, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"5003-c2.bin", 0x2f8849d5, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
    {"5003-c3.bin", 0xac4aff71, 8388608, 0, 16777216, 8388608, ROM_BYTE16, 0},
    {"5003-c4.bin", 0xafef5d66, 8388608, 0, 16777217, 8388608, ROM_BYTE16, 0},
    {"5003-c5.bin", 0xc7c1ae50, 8388608, 0, 33554432, 8388608, ROM_BYTE16, 0},
    {"5003-c6.bin", 0x613197f9, 8388608, 0, 33554433, 8388608, ROM_BYTE16, 0},
    {"5003-c7.bin", 0x64ddfe0f, 8388608, 0, 50331648, 8388608, ROM_BYTE16, 0},
    {"5003-c8.bin", 0x917a1439, 8388608, 0, 50331649, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_cthd2003[] = {
    {"cslot1:maincpu", 5242880, 0, chips_cthd2003_cslot1_maincpu, N(chips_cthd2003_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_cthd2003_cslot1_fixed, N(chips_cthd2003_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_cthd2003_cslot1_audiocpu, N(chips_cthd2003_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_kof2001_cslot1_ymsnd_adpcma, N(chips_kof2001_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_cthd2003_cslot1_sprites, N(chips_cthd2003_cslot1_sprites)},
};
static const RomLoad chips_ct2k3sp_cslot1_maincpu[] = {
    {"5003-p1sp.bin", 0xab5c4de0, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"5003-p2.bin", 0xadc1c22b, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_ct2k3sp_cslot1_fixed[] = {
    {"5003-s1sp.bin", 0x6c355ab4, 262144, 0, 0, 262144, ROM_LINEAR, 0},
};
static const RomRegion regions_ct2k3sp[] = {
    {"cslot1:maincpu", 5242880, 0, chips_ct2k3sp_cslot1_maincpu, N(chips_ct2k3sp_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 262144, 0, chips_ct2k3sp_cslot1_fixed, N(chips_ct2k3sp_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_cthd2003_cslot1_audiocpu, N(chips_cthd2003_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_kof2001_cslot1_ymsnd_adpcma, N(chips_kof2001_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_cthd2003_cslot1_sprites, N(chips_cthd2003_cslot1_sprites)},
};
static const RomLoad chips_ct2k3sa_cslot1_maincpu[] = {
    {"5003-p1sa.bin", 0x013a509d, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"5003-p2.bin", 0xadc1c22b, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_ct2k3sa_cslot1_fixed[] = {
    {"5003-s1sa.bin", 0x4e1f7eae, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomRegion regions_ct2k3sa[] = {
    {"cslot1:maincpu", 5242880, 0, chips_ct2k3sa_cslot1_maincpu, N(chips_ct2k3sa_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 131072, 0, chips_ct2k3sa_cslot1_fixed, N(chips_ct2k3sa_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_cthd2003_cslot1_audiocpu, N(chips_cthd2003_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_kof2001_cslot1_ymsnd_adpcma, N(chips_kof2001_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_cthd2003_cslot1_sprites, N(chips_cthd2003_cslot1_sprites)},
};
static const RomLoad chips_kof2002_cslot1_maincpu[] = {
    {"265-p1.p1", 0x9ede7323, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"265-p2.sp2", 0x327266b8, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_kof2002_cslot1_audiocrypt[] = {
    {"265-m1.m1", 0x85aaa632, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_kof2002_cslot1_ymsnd_adpcma[] = {
    {"265-v1.v1", 0x15e8f3f5, 8388608, 0, 0, 8388608, ROM_LINEAR, 0},
    {"265-v2.v2", 0xda41d6f9, 8388608, 0, 8388608, 8388608, ROM_LINEAR, 0},
};
static const RomLoad chips_kof2002_cslot1_sprites[] = {
    {"265-c1.c1", 0x2b65a656, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"265-c2.c2", 0xadf18983, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
    {"265-c3.c3", 0x875e9fd7, 8388608, 0, 16777216, 8388608, ROM_BYTE16, 0},
    {"265-c4.c4", 0x2da13947, 8388608, 0, 16777217, 8388608, ROM_BYTE16, 0},
    {"265-c5.c5", 0x61bd165d, 8388608, 0, 33554432, 8388608, ROM_BYTE16, 0},
    {"265-c6.c6", 0x03fdd1eb, 8388608, 0, 33554433, 8388608, ROM_BYTE16, 0},
    {"265-c7.c7", 0x1a2749d8, 8388608, 0, 50331648, 8388608, ROM_BYTE16, 0},
    {"265-c8.c8", 0xab0bb549, 8388608, 0, 50331649, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_kof2002[] = {
    {"cslot1:maincpu", 5242880, 0, chips_kof2002_cslot1_maincpu, N(chips_kof2002_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 131072, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 255, NULL, 0},
    {"cslot1:audiocrypt", 524288, 0, chips_kof2002_cslot1_audiocrypt, N(chips_kof2002_cslot1_audiocrypt)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_kof2002_cslot1_ymsnd_adpcma, N(chips_kof2002_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_kof2002_cslot1_sprites, N(chips_kof2002_cslot1_sprites)},
};
static const RomLoad chips_kof2002b_cslot1_maincpu[] = {
    {"265-p1.p1", 0x9ede7323, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"2k2-p2.bin", 0x6dbee4df, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_kof2002b_cslot1_fixed[] = {
    {"2k2-s1.bin", 0x2255f5bf, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_kof2002b_cslot1_sprites[] = {
    {"2k2-c1.bin", 0xf25d3d66, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"2k2-c2.bin", 0xe3e66f1d, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
    {"2k2-c3.bin", 0x8732fa30, 8388608, 0, 16777216, 8388608, ROM_BYTE16, 0},
    {"2k2-c4.bin", 0x0989fd40, 8388608, 0, 16777217, 8388608, ROM_BYTE16, 0},
    {"2k2-c5.bin", 0x60635cd2, 8388608, 0, 33554432, 8388608, ROM_BYTE16, 0},
    {"2k2-c6.bin", 0xbd736824, 8388608, 0, 33554433, 8388608, ROM_BYTE16, 0},
    {"2k2-c7.bin", 0x2da8d8cf, 8388608, 0, 50331648, 8388608, ROM_BYTE16, 0},
    {"2k2-c8.bin", 0x2048404a, 8388608, 0, 50331649, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_kof2002b[] = {
    {"cslot1:maincpu", 5242880, 0, chips_kof2002b_cslot1_maincpu, N(chips_kof2002b_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kof2002b_cslot1_fixed, N(chips_kof2002b_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 255, NULL, 0},
    {"cslot1:audiocrypt", 524288, 0, chips_kof2002_cslot1_audiocrypt, N(chips_kof2002_cslot1_audiocrypt)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_kof2002_cslot1_ymsnd_adpcma, N(chips_kof2002_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_kof2002b_cslot1_sprites, N(chips_kof2002b_cslot1_sprites)},
};
static const RomLoad chips_kf2k2pls_cslot1_maincpu[] = {
    {"2k2-p1p.bin", 0x3ab03781, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"265-p2.sp2", 0x327266b8, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_kf2k2pls_cslot1_fixed[] = {
    {"2k2-s1p.bin", 0x595e0006, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomRegion regions_kf2k2pls[] = {
    {"cslot1:maincpu", 5242880, 0, chips_kf2k2pls_cslot1_maincpu, N(chips_kf2k2pls_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kf2k2pls_cslot1_fixed, N(chips_kf2k2pls_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 255, NULL, 0},
    {"cslot1:audiocrypt", 524288, 0, chips_kof2002_cslot1_audiocrypt, N(chips_kof2002_cslot1_audiocrypt)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_kof2002_cslot1_ymsnd_adpcma, N(chips_kof2002_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_kof2002_cslot1_sprites, N(chips_kof2002_cslot1_sprites)},
};
static const RomLoad chips_kf2k2pla_cslot1_maincpu[] = {
    {"2k2-p1pa.bin", 0x6a3a02f3, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"265-p2.sp2", 0x327266b8, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_kf2k2pla_cslot1_fixed[] = {
    {"2k2-s1pa.bin", 0x1a3ed064, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomRegion regions_kf2k2pla[] = {
    {"cslot1:maincpu", 5242880, 0, chips_kf2k2pla_cslot1_maincpu, N(chips_kf2k2pla_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kf2k2pla_cslot1_fixed, N(chips_kf2k2pla_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 255, NULL, 0},
    {"cslot1:audiocrypt", 524288, 0, chips_kof2002_cslot1_audiocrypt, N(chips_kof2002_cslot1_audiocrypt)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_kof2002_cslot1_ymsnd_adpcma, N(chips_kof2002_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_kof2002_cslot1_sprites, N(chips_kof2002_cslot1_sprites)},
};
static const RomLoad chips_kf2k2mp_cslot1_maincpu[] = {
    {"kf02m-p1.bin", 0xff7c6ec0, 4194304, 0, 0, 4194304, ROM_SWAP16, 0},
    {"kf02m-p2.bin", 0x91584716, 4194304, 0, 4194304, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_kf2k2mp_cslot1_fixed[] = {
    {"kf02m-s1.bin", 0x348d6f2c, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomRegion regions_kf2k2mp[] = {
    {"cslot1:maincpu", 8388608, 0, chips_kf2k2mp_cslot1_maincpu, N(chips_kf2k2mp_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kf2k2mp_cslot1_fixed, N(chips_kf2k2mp_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 255, NULL, 0},
    {"cslot1:audiocrypt", 524288, 0, chips_kof2002_cslot1_audiocrypt, N(chips_kof2002_cslot1_audiocrypt)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_kof2002_cslot1_ymsnd_adpcma, N(chips_kof2002_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_kof2002_cslot1_sprites, N(chips_kof2002_cslot1_sprites)},
};
static const RomLoad chips_kf2k2mp2_cslot1_maincpu[] = {
    {"k2k2m2p1.bin", 0x1016806c, 2097152, 0, 0, 2097152, ROM_SWAP16, 0},
    {"k2k2m2p2.bin", 0x432fdf53, 4194304, 0, 2097152, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_kf2k2mp2_cslot1_fixed[] = {
    {"k2k2m2s1.bin", 0x446e74c5, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomRegion regions_kf2k2mp2[] = {
    {"cslot1:maincpu", 6291456, 0, chips_kf2k2mp2_cslot1_maincpu, N(chips_kf2k2mp2_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kf2k2mp2_cslot1_fixed, N(chips_kf2k2mp2_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 255, NULL, 0},
    {"cslot1:audiocrypt", 524288, 0, chips_kof2002_cslot1_audiocrypt, N(chips_kof2002_cslot1_audiocrypt)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_kof2002_cslot1_ymsnd_adpcma, N(chips_kof2002_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_kof2002_cslot1_sprites, N(chips_kof2002_cslot1_sprites)},
};
static const RomLoad chips_kof10th_cslot1_maincpu[] = {
    {"kf10-p1.bin", 0xb1fd0c43, 8388608, 0, 0, 8388608, ROM_SWAP16, 0},
};
static const RomLoad chips_kof10th_cslot1_fixed[] = {
    {NULL, 0, 0, 0, 0, 262144, ROM_FILL, 0},
};
static const RomLoad chips_kof10th_cslot1_audiocpu[] = {
    {"kf10-m1.bin", 0xf6fab859, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"kf10-m1.bin", 0xf6fab859, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_kof10th_cslot1_ymsnd_adpcma[] = {
    {"kf10-v1.bin", 0x0fc9a58d, 8388608, 0, 0, 8388608, ROM_LINEAR, 0},
    {"kf10-v2.bin", 0xb8c475a4, 8388608, 0, 8388608, 8388608, ROM_LINEAR, 0},
};
static const RomLoad chips_kof10th_cslot1_sprites[] = {
    {"kf10-c1a.bin", 0x3bbc0364, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"kf10-c2a.bin", 0x91230075, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
    {"kf10-c1b.bin", 0xb5abfc28, 4194304, 0, 8388608, 4194304, ROM_BYTE16, 0},
    {"kf10-c2b.bin", 0x6cc4c6e1, 4194304, 0, 8388609, 4194304, ROM_BYTE16, 0},
    {"kf10-c3a.bin", 0x5b3d4a16, 4194304, 0, 16777216, 4194304, ROM_BYTE16, 0},
    {"kf10-c4a.bin", 0xc6f3419b, 4194304, 0, 16777217, 4194304, ROM_BYTE16, 0},
    {"kf10-c3b.bin", 0x9d2bba19, 4194304, 0, 25165824, 4194304, ROM_BYTE16, 0},
    {"kf10-c4b.bin", 0x5a4050cb, 4194304, 0, 25165825, 4194304, ROM_BYTE16, 0},
    {"kf10-c5a.bin", 0xa289d1e1, 4194304, 0, 33554432, 4194304, ROM_BYTE16, 0},
    {"kf10-c6a.bin", 0xe6494b5d, 4194304, 0, 33554433, 4194304, ROM_BYTE16, 0},
    {"kf10-c5b.bin", 0x404fff02, 4194304, 0, 41943040, 4194304, ROM_BYTE16, 0},
    {"kf10-c6b.bin", 0xf2ccfc9e, 4194304, 0, 41943041, 4194304, ROM_BYTE16, 0},
    {"kf10-c7a.bin", 0xbe79c5a8, 4194304, 0, 50331648, 4194304, ROM_BYTE16, 0},
    {"kf10-c8a.bin", 0xa5952ca4, 4194304, 0, 50331649, 4194304, ROM_BYTE16, 0},
    {"kf10-c7b.bin", 0x3fdb3542, 4194304, 0, 58720256, 4194304, ROM_BYTE16, 0},
    {"kf10-c8b.bin", 0x661b7a52, 4194304, 0, 58720257, 4194304, ROM_BYTE16, 0},
};
static const RomRegion regions_kof10th[] = {
    {"cslot1:maincpu", 9437184, 0, chips_kof10th_cslot1_maincpu, N(chips_kof10th_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 262144, 0, chips_kof10th_cslot1_fixed, N(chips_kof10th_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_kof10th_cslot1_audiocpu, N(chips_kof10th_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_kof10th_cslot1_ymsnd_adpcma, N(chips_kof10th_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_kof10th_cslot1_sprites, N(chips_kof10th_cslot1_sprites)},
};
static const RomLoad chips_kf10thep_cslot1_maincpu[] = {
    {"5008-p1.bin", 0xbf5469ba, 2097152, 0, 0, 2097152, ROM_SWAP16, 0},
    {"5008-p2.bin", 0xa649ec38, 4194304, 0, 2097152, 4194304, ROM_SWAP16, 0},
    {"5008-p3.bin", 0xe629e13c, 2097152, 0, 6291456, 2097152, ROM_SWAP16, 0},
};
static const RomLoad chips_kf10thep_cslot1_fixed[] = {
    {"5008-s1.bin", 0x92410064, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_kf10thep_cslot1_audiocpu[] = {
    {"5008-m1.bin", 0x5a47d9ad, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"5008-m1.bin", 0x5a47d9ad, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_kf10thep_cslot1_sprites[] = {
    {"kf10-c1a.bin", 0x3bbc0364, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"kf10-c2a.bin", 0x91230075, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
    {"kf10-c1b.bin", 0xb5abfc28, 4194304, 0, 8388608, 4194304, ROM_BYTE16, 0},
    {"kf10-c2b.bin", 0x6cc4c6e1, 4194304, 0, 8388609, 4194304, ROM_BYTE16, 0},
    {"kf10-c3a.bin", 0x5b3d4a16, 4194304, 0, 16777216, 4194304, ROM_BYTE16, 0},
    {"kf10-c4a.bin", 0xc6f3419b, 4194304, 0, 16777217, 4194304, ROM_BYTE16, 0},
    {"kf10-c3b.bin", 0x9d2bba19, 4194304, 0, 25165824, 4194304, ROM_BYTE16, 0},
    {"kf10-c4b.bin", 0x5a4050cb, 4194304, 0, 25165825, 4194304, ROM_BYTE16, 0},
    {"kf10-c5a.bin", 0xa289d1e1, 4194304, 0, 33554432, 4194304, ROM_BYTE16, 0},
    {"kf10-c6a.bin", 0xe6494b5d, 4194304, 0, 33554433, 4194304, ROM_BYTE16, 0},
    {"kf10-c5b.bin", 0x404fff02, 4194304, 0, 41943040, 4194304, ROM_BYTE16, 0},
    {"kf10-c6b.bin", 0xf2ccfc9e, 4194304, 0, 41943041, 4194304, ROM_BYTE16, 0},
    {"kf10-c7a.bin", 0xbe79c5a8, 4194304, 0, 50331648, 4194304, ROM_BYTE16, 0},
    {"kf10-c8a.bin", 0xa5952ca4, 4194304, 0, 50331649, 4194304, ROM_BYTE16, 0},
    {"5008-c7b.bin", 0x33604ef0, 4194304, 0, 58720256, 4194304, ROM_BYTE16, 0},
    {"5008-c8b.bin", 0x51f6a8f8, 4194304, 0, 58720257, 4194304, ROM_BYTE16, 0},
};
static const RomRegion regions_kf10thep[] = {
    {"cslot1:maincpu", 8388608, 0, chips_kf10thep_cslot1_maincpu, N(chips_kf10thep_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kf10thep_cslot1_fixed, N(chips_kf10thep_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_kf10thep_cslot1_audiocpu, N(chips_kf10thep_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_kof10th_cslot1_ymsnd_adpcma, N(chips_kof10th_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_kf10thep_cslot1_sprites, N(chips_kf10thep_cslot1_sprites)},
};
static const RomLoad chips_kf2k5uni_cslot1_maincpu[] = {
    {"5006-p2a.bin", 0xced883a2, 4194304, 0, 0, 4194304, ROM_SWAP16, 0},
    {"5006-p1.bin", 0x72c39c46, 4194304, 0, 4194304, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_kf2k5uni_cslot1_fixed[] = {
    {"5006-s1.bin", 0x91f8c544, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_kf2k5uni_cslot1_audiocpu[] = {
    {"5006-m1.bin", 0x9050bfe7, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"5006-m1.bin", 0x9050bfe7, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomRegion regions_kf2k5uni[] = {
    {"cslot1:maincpu", 8388608, 0, chips_kf2k5uni_cslot1_maincpu, N(chips_kf2k5uni_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kf2k5uni_cslot1_fixed, N(chips_kf2k5uni_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_kf2k5uni_cslot1_audiocpu, N(chips_kf2k5uni_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_kof10th_cslot1_ymsnd_adpcma, N(chips_kof10th_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_kof10th_cslot1_sprites, N(chips_kof10th_cslot1_sprites)},
};
static const RomLoad chips_kof2k4se_cslot1_maincpu[] = {
    {"k2k4s-p2.bin", 0x21a84084, 524288, 0, 0, 524288, ROM_SWAP16, 0},
    {"k2k4s-p3.bin", 0xfebb484e, 524288, 0, 524288, 524288, ROM_SWAP16, 0},
    {"k2k4s-p1.bin", 0xe6c50566, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_kof2k4se_cslot1_fixed[] = {
    {"k2k4s-s1.bin", 0xa3c9b2d8, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_kof2k4se_cslot1_audiocpu[] = {
    {"k2k4s-m1.bin", 0x5a47d9ad, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"k2k4s-m1.bin", 0x5a47d9ad, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_kof2k4se_cslot1_ymsnd_adpcma[] = {
    {"k2k4s-v2.bin", 0xe4ddfb3f, 8388608, 0, 0, 8388608, ROM_LINEAR, 0},
    {"k2k4s-v1.bin", 0xb887d287, 8388608, 0, 8388608, 8388608, ROM_LINEAR, 0},
};
static const RomLoad chips_kof2k4se_cslot1_sprites[] = {
    {"k2k4s-c4.bin", 0x7a050288, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"k2k4s-c8.bin", 0xe924afcf, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
    {"k2k4s-c3.bin", 0x959fad0b, 8388608, 0, 16777216, 8388608, ROM_BYTE16, 0},
    {"k2k4s-c7.bin", 0xefe6a468, 8388608, 0, 16777217, 8388608, ROM_BYTE16, 0},
    {"k2k4s-c2.bin", 0x74bba7c6, 8388608, 0, 33554432, 8388608, ROM_BYTE16, 0},
    {"k2k4s-c6.bin", 0xe20d2216, 8388608, 0, 33554433, 8388608, ROM_BYTE16, 0},
    {"k2k4s-c1.bin", 0xfa705b2b, 8388608, 0, 50331648, 8388608, ROM_BYTE16, 0},
    {"k2k4s-c5.bin", 0x2c912ff9, 8388608, 0, 50331649, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_kof2k4se[] = {
    {"cslot1:maincpu", 5242880, 0, chips_kof2k4se_cslot1_maincpu, N(chips_kof2k4se_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kof2k4se_cslot1_fixed, N(chips_kof2k4se_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_kof2k4se_cslot1_audiocpu, N(chips_kof2k4se_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_kof2k4se_cslot1_ymsnd_adpcma, N(chips_kof2k4se_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_kof2k4se_cslot1_sprites, N(chips_kof2k4se_cslot1_sprites)},
};
static const RomLoad chips_mslug5_cslot1_maincpu[] = {
    {"268-p1cr.p1", 0xd0466792, 4194304, 0, 0, 4194304, ROM_SWAP32, 0},
    {"268-p2cr.p2", 0xfbf6b61e, 4194304, 0, 2, 4194304, ROM_SWAP32, 0},
};
static const RomLoad chips_mslug5_cslot1_audiocrypt[] = {
    {"268-m1.m1", 0x4a5a6e0e, 524288, 0, 0, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_mslug5_cslot1_ymsnd_adpcma[] = {
    {"268-v1c.v1", 0xae31d60c, 8388608, 0, 0, 8388608, ROM_LINEAR, 0},
    {"268-v2c.v2", 0xc40613ed, 8388608, 0, 8388608, 8388608, ROM_LINEAR, 0},
};
static const RomLoad chips_mslug5_cslot1_sprites[] = {
    {"268-c1c.c1", 0xab7c389a, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"268-c2c.c2", 0x3560881b, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
    {"268-c3c.c3", 0x3af955ea, 8388608, 0, 16777216, 8388608, ROM_BYTE16, 0},
    {"268-c4c.c4", 0xc329c373, 8388608, 0, 16777217, 8388608, ROM_BYTE16, 0},
    {"268-c5c.c5", 0x959c8177, 8388608, 0, 33554432, 8388608, ROM_BYTE16, 0},
    {"268-c6c.c6", 0x010a831b, 8388608, 0, 33554433, 8388608, ROM_BYTE16, 0},
    {"268-c7c.c7", 0x6d72a969, 8388608, 0, 50331648, 8388608, ROM_BYTE16, 0},
    {"268-c8c.c8", 0x551d720e, 8388608, 0, 50331649, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_mslug5[] = {
    {"cslot1:maincpu", 8388608, 0, chips_mslug5_cslot1_maincpu, N(chips_mslug5_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 131072, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 255, NULL, 0},
    {"cslot1:audiocrypt", 524288, 0, chips_mslug5_cslot1_audiocrypt, N(chips_mslug5_cslot1_audiocrypt)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_mslug5_cslot1_ymsnd_adpcma, N(chips_mslug5_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_mslug5_cslot1_sprites, N(chips_mslug5_cslot1_sprites)},
};
static const RomLoad chips_mslug5h_cslot1_maincpu[] = {
    {"268-p1c.p1", 0x3636690a, 4194304, 0, 0, 4194304, ROM_SWAP32, 0},
    {"268-p2c.p2", 0x8dfc47a2, 4194304, 0, 2, 4194304, ROM_SWAP32, 0},
};
static const RomRegion regions_mslug5h[] = {
    {"cslot1:maincpu", 8388608, 0, chips_mslug5h_cslot1_maincpu, N(chips_mslug5h_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 131072, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 255, NULL, 0},
    {"cslot1:audiocrypt", 524288, 0, chips_mslug5_cslot1_audiocrypt, N(chips_mslug5_cslot1_audiocrypt)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_mslug5_cslot1_ymsnd_adpcma, N(chips_mslug5_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_mslug5_cslot1_sprites, N(chips_mslug5_cslot1_sprites)},
};
static const RomLoad chips_ms5plus_cslot1_maincpu[] = {
    {"ms5-p1p.bin", 0x106b276f, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"ms5-p2p.bin", 0xd6a458e8, 2097152, 0, 1048576, 2097152, ROM_SWAP16, 0},
    {"ms5-p3p.bin", 0x439ec031, 2097152, 0, 3145728, 2097152, ROM_SWAP16, 0},
};
static const RomLoad chips_ms5plus_cslot1_fixed[] = {
    {"ms5-s1p.bin", 0x21e04432, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomRegion regions_ms5plus[] = {
    {"cslot1:maincpu", 5242880, 0, chips_ms5plus_cslot1_maincpu, N(chips_ms5plus_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 131072, 0, chips_ms5plus_cslot1_fixed, N(chips_ms5plus_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 255, NULL, 0},
    {"cslot1:audiocrypt", 524288, 0, chips_mslug5_cslot1_audiocrypt, N(chips_mslug5_cslot1_audiocrypt)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_mslug5_cslot1_ymsnd_adpcma, N(chips_mslug5_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_mslug5_cslot1_sprites, N(chips_mslug5_cslot1_sprites)},
};
static const RomLoad chips_mslug5b_cslot1_maincpu[] = {
    {"ms5b-p1.bin", 0x1376f43c, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"ms5b-p2.bin", 0x4becfba0, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_mslug5b_cslot1_fixed[] = {
    {"ms5b-s1.bin", 0x3a427c9f, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_mslug5b_cslot1_audiocpu[] = {
    {"ms5b-m1.bin", 0xbf1601bc, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"ms5b-m1.bin", 0xbf1601bc, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_mslug5b_cslot1_ymsnd_adpcma[] = {
    {"ms5b-v1.bin", 0xe3f9fd75, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"ms5b-v2.bin", 0xa53618f6, 4194304, 0, 4194304, 4194304, ROM_LINEAR, 0},
    {"ms5b-v3.bin", 0x14f000ee, 4194304, 0, 8388608, 4194304, ROM_LINEAR, 0},
    {"ms5b-v4.bin", 0x0ccee813, 4194304, 0, 12582912, 4194304, ROM_LINEAR, 0},
};
static const RomLoad chips_mslug5b_cslot1_sprites[] = {
    {"ms5b-c1.bin", 0x4b0e5998, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"ms5b-c2.bin", 0x022fc30b, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
    {"ms5b-c3.bin", 0xead86d28, 8388608, 0, 16777216, 8388608, ROM_BYTE16, 0},
    {"ms5b-c4.bin", 0x0be6be35, 8388608, 0, 16777217, 8388608, ROM_BYTE16, 0},
    {"ms5b-c5.bin", 0x2a23e569, 2097152, 0, 33554432, 2097152, ROM_BYTE16, 0},
    {"ms5b-c6.bin", 0x6eb6bc9e, 2097152, 0, 33554433, 2097152, ROM_BYTE16, 0},
    {"ms5b-c7.bin", 0x57f4e53f, 8388608, 0, 50331648, 8388608, ROM_BYTE16, 0},
    {"ms5b-c8.bin", 0x9d59ff7c, 8388608, 0, 50331649, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_mslug5b[] = {
    {"cslot1:maincpu", 5242880, 0, chips_mslug5b_cslot1_maincpu, N(chips_mslug5b_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_mslug5b_cslot1_fixed, N(chips_mslug5b_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_mslug5b_cslot1_audiocpu, N(chips_mslug5b_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_mslug5b_cslot1_ymsnd_adpcma, N(chips_mslug5b_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_mslug5b_cslot1_sprites, N(chips_mslug5b_cslot1_sprites)},
};
static const RomLoad chips_svc_cslot1_maincpu[] = {
    {"269-p1.p1", 0x38e2005e, 4194304, 0, 0, 4194304, ROM_SWAP32, 0},
    {"269-p2.p2", 0x6d13797c, 4194304, 0, 2, 4194304, ROM_SWAP32, 0},
};
static const RomLoad chips_svc_cslot1_fixed[] = {
    {NULL, 0, 0, 0, 0, 524288, ROM_FILL, 0},
};
static const RomLoad chips_svc_cslot1_audiocrypt[] = {
    {"269-m1.m1", 0xf6819d00, 524288, 0, 0, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_svc_cslot1_ymsnd_adpcma[] = {
    {"269-v1.v1", 0xc659b34c, 8388608, 0, 0, 8388608, ROM_LINEAR, 0},
    {"269-v2.v2", 0xdd903835, 8388608, 0, 8388608, 8388608, ROM_LINEAR, 0},
};
static const RomLoad chips_svc_cslot1_sprites[] = {
    {"269-c1r.c1", 0x887b4068, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"269-c2r.c2", 0x4e8903e4, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
    {"269-c3r.c3", 0x7d9c55b0, 8388608, 0, 16777216, 8388608, ROM_BYTE16, 0},
    {"269-c4r.c4", 0x8acb5bb6, 8388608, 0, 16777217, 8388608, ROM_BYTE16, 0},
    {"269-c5r.c5", 0x097a4157, 8388608, 0, 33554432, 8388608, ROM_BYTE16, 0},
    {"269-c6r.c6", 0xe19df344, 8388608, 0, 33554433, 8388608, ROM_BYTE16, 0},
    {"269-c7r.c7", 0xd8f0340b, 8388608, 0, 50331648, 8388608, ROM_BYTE16, 0},
    {"269-c8r.c8", 0x2570b71b, 8388608, 0, 50331649, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_svc[] = {
    {"cslot1:maincpu", 8388608, 0, chips_svc_cslot1_maincpu, N(chips_svc_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 524288, 0, chips_svc_cslot1_fixed, N(chips_svc_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 255, NULL, 0},
    {"cslot1:audiocrypt", 524288, 0, chips_svc_cslot1_audiocrypt, N(chips_svc_cslot1_audiocrypt)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_svc_cslot1_ymsnd_adpcma, N(chips_svc_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_svc_cslot1_sprites, N(chips_svc_cslot1_sprites)},
};
static const RomLoad chips_svcboot_cslot1_maincpu[] = {
    {"svc-p1.bin", 0x0348f162, 8388608, 0, 0, 8388608, ROM_SWAP16, 0},
};
static const RomLoad chips_svcboot_cslot1_fixed[] = {
    {"svc-s1.bin", 0x70b44df1, 131072, 0, 65536, 65536, ROM_LINEAR, 0},
    {"svc-s1.bin", 0x70b44df1, 131072, 65536, 0, 65536, ROM_LINEAR, 0},
};
static const RomLoad chips_svcboot_cslot1_audiocpu[] = {
    {"svc-m1.bin", 0x804328c3, 131072, 0, 131072, 65536, ROM_LINEAR, 0},
    {"svc-m1.bin", 0x804328c3, 131072, 65536, 0, 65536, ROM_LINEAR, 0},
    {"cslot1:audiocpu", 0, 0, 0, 65536, 65536, ROM_COPY, 0},
};
static const RomLoad chips_svcboot_cslot1_ymsnd_adpcma[] = {
    {"svc-v2.bin", 0xb5097287, 4194304, 0, 0, 4194304, ROM_SWAP16, 0},
    {"svc-v1.bin", 0xbd3a391f, 4194304, 0, 4194304, 4194304, ROM_SWAP16, 0},
    {"svc-v4.bin", 0x33fc0b37, 4194304, 0, 8388608, 4194304, ROM_SWAP16, 0},
    {"svc-v3.bin", 0xaa9849a0, 4194304, 0, 12582912, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_svcboot_cslot1_sprites[] = {
    {"svc-c1.bin", 0xa7826b89, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"svc-c2.bin", 0xed3c2089, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
    {"svc-c3.bin", 0x71ed8063, 8388608, 0, 16777216, 8388608, ROM_BYTE16, 0},
    {"svc-c4.bin", 0x250bde2d, 8388608, 0, 16777217, 8388608, ROM_BYTE16, 0},
    {"svc-c5.bin", 0x9817c082, 8388608, 0, 33554432, 8388608, ROM_BYTE16, 0},
    {"svc-c6.bin", 0x2bc0307f, 8388608, 0, 33554433, 8388608, ROM_BYTE16, 0},
    {"svc-c7.bin", 0x4358d7b9, 8388608, 0, 50331648, 8388608, ROM_BYTE16, 0},
    {"svc-c8.bin", 0x366deee5, 8388608, 0, 50331649, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_svcboot[] = {
    {"cslot1:maincpu", 8388608, 0, chips_svcboot_cslot1_maincpu, N(chips_svcboot_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_svcboot_cslot1_fixed, N(chips_svcboot_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 327680, 0, chips_svcboot_cslot1_audiocpu, N(chips_svcboot_cslot1_audiocpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_svcboot_cslot1_ymsnd_adpcma, N(chips_svcboot_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_svcboot_cslot1_sprites, N(chips_svcboot_cslot1_sprites)},
};
static const RomLoad chips_svcplus_cslot1_maincpu[] = {
    {"svc-p1p.bin", 0xa194d842, 2097152, 0, 0, 2097152, ROM_SWAP16, 0},
    {"svc-p2p.bin", 0x50c0e2b7, 2097152, 0, 2097152, 2097152, ROM_SWAP16, 0},
    {"svc-p3p.bin", 0x58cdc293, 2097152, 0, 4194304, 2097152, ROM_SWAP16, 0},
};
static const RomLoad chips_svcplus_cslot1_fixed[] = {
    {"svc-s1p.bin", 0x73344711, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomRegion regions_svcplus[] = {
    {"cslot1:maincpu", 6291456, 0, chips_svcplus_cslot1_maincpu, N(chips_svcplus_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_svcplus_cslot1_fixed, N(chips_svcplus_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 327680, 0, chips_svcboot_cslot1_audiocpu, N(chips_svcboot_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_svcboot_cslot1_ymsnd_adpcma, N(chips_svcboot_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_svcboot_cslot1_sprites, N(chips_svcboot_cslot1_sprites)},
};
static const RomLoad chips_svcplusa_cslot1_maincpu[] = {
    {"svc-p1pl.bin", 0x16b44144, 2097152, 0, 0, 2097152, ROM_SWAP16, 0},
    {"svc-p2pl.bin", 0x7231ace2, 4194304, 0, 2097152, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_svcplusa_cslot1_fixed[] = {
    {"svc-s1pl.bin", 0xca3c735e, 131072, 0, 65536, 65536, ROM_LINEAR, 0},
    {"svc-s1pl.bin", 0xca3c735e, 131072, 65536, 0, 65536, ROM_LINEAR, 0},
};
static const RomRegion regions_svcplusa[] = {
    {"cslot1:maincpu", 6291456, 0, chips_svcplusa_cslot1_maincpu, N(chips_svcplusa_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_svcplusa_cslot1_fixed, N(chips_svcplusa_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 327680, 0, chips_svcboot_cslot1_audiocpu, N(chips_svcboot_cslot1_audiocpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_svcboot_cslot1_ymsnd_adpcma, N(chips_svcboot_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_svcboot_cslot1_sprites, N(chips_svcboot_cslot1_sprites)},
};
static const RomLoad chips_svcsplus_cslot1_maincpu[] = {
    {"svc-p1sp.bin", 0x2601902f, 4194304, 0, 0, 4194304, ROM_SWAP16, 0},
    {"svc-p2sp.bin", 0x0ca13305, 4194304, 0, 4194304, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_svcsplus_cslot1_fixed[] = {
    {"svc-s1sp.bin", 0x233d6439, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomRegion regions_svcsplus[] = {
    {"cslot1:maincpu", 8388608, 0, chips_svcsplus_cslot1_maincpu, N(chips_svcsplus_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_svcsplus_cslot1_fixed, N(chips_svcsplus_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 327680, 0, chips_svcboot_cslot1_audiocpu, N(chips_svcboot_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_svcboot_cslot1_ymsnd_adpcma, N(chips_svcboot_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_svcboot_cslot1_sprites, N(chips_svcboot_cslot1_sprites)},
};
static const RomLoad chips_samsho5_cslot1_maincpu[] = {
    {"270-p1.p1", 0x4a2a09e6, 4194304, 0, 0, 4194304, ROM_SWAP16, 0},
    {"270-p2.sp2", 0xe0c74c85, 4194304, 0, 4194304, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_samsho5_cslot1_audiocrypt[] = {
    {"270-m1.m1", 0x49c9901a, 524288, 0, 0, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_samsho5_cslot1_ymsnd_adpcma[] = {
    {"270-v1.v1", 0x62e434eb, 8388608, 0, 0, 8388608, ROM_LINEAR, 0},
    {"270-v2.v2", 0x180f3c9a, 8388608, 0, 8388608, 8388608, ROM_LINEAR, 0},
};
static const RomLoad chips_samsho5_cslot1_sprites[] = {
    {"270-c1.c1", 0x14ffffac, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"270-c2.c2", 0x401f7299, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
    {"270-c3.c3", 0x838f0260, 8388608, 0, 16777216, 8388608, ROM_BYTE16, 0},
    {"270-c4.c4", 0x041560a5, 8388608, 0, 16777217, 8388608, ROM_BYTE16, 0},
    {"270-c5.c5", 0xbd30b52d, 8388608, 0, 33554432, 8388608, ROM_BYTE16, 0},
    {"270-c6.c6", 0x86a69c70, 8388608, 0, 33554433, 8388608, ROM_BYTE16, 0},
    {"270-c7.c7", 0xd28fbc3c, 8388608, 0, 50331648, 8388608, ROM_BYTE16, 0},
    {"270-c8.c8", 0x02c530a6, 8388608, 0, 50331649, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_samsho5[] = {
    {"cslot1:maincpu", 8388608, 0, chips_samsho5_cslot1_maincpu, N(chips_samsho5_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 131072, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 255, NULL, 0},
    {"cslot1:audiocrypt", 524288, 0, chips_samsho5_cslot1_audiocrypt, N(chips_samsho5_cslot1_audiocrypt)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_samsho5_cslot1_ymsnd_adpcma, N(chips_samsho5_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_samsho5_cslot1_sprites, N(chips_samsho5_cslot1_sprites)},
};
static const RomLoad chips_samsho5a_cslot1_maincpu[] = {
    {"p1.bin", 0x7795fffe, 4194304, 0, 0, 4194304, ROM_SWAP16, 0},
    {"p2.bin", 0x2b844fe9, 4194304, 0, 4194304, 4194304, ROM_SWAP16, 0},
};
static const RomRegion regions_samsho5a[] = {
    {"cslot1:maincpu", 8388608, 0, chips_samsho5a_cslot1_maincpu, N(chips_samsho5a_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 131072, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 255, NULL, 0},
    {"cslot1:audiocrypt", 524288, 0, chips_samsho5_cslot1_audiocrypt, N(chips_samsho5_cslot1_audiocrypt)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_samsho5_cslot1_ymsnd_adpcma, N(chips_samsho5_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_samsho5_cslot1_sprites, N(chips_samsho5_cslot1_sprites)},
};
static const RomLoad chips_samsho5h_cslot1_maincpu[] = {
    {"270-p1c.p1", 0xbf956089, 4194304, 0, 0, 4194304, ROM_SWAP16, 0},
    {"270-p2c.sp2", 0x943a6b1d, 4194304, 0, 4194304, 4194304, ROM_SWAP16, 0},
};
static const RomRegion regions_samsho5h[] = {
    {"cslot1:maincpu", 8388608, 0, chips_samsho5h_cslot1_maincpu, N(chips_samsho5h_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 131072, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 255, NULL, 0},
    {"cslot1:audiocrypt", 524288, 0, chips_samsho5_cslot1_audiocrypt, N(chips_samsho5_cslot1_audiocrypt)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_samsho5_cslot1_ymsnd_adpcma, N(chips_samsho5_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_samsho5_cslot1_sprites, N(chips_samsho5_cslot1_sprites)},
};
static const RomLoad chips_samsho5b_cslot1_maincpu[] = {
    {"ssv-p2.bin", 0x5023067f, 4194304, 0, 0, 4194304, ROM_SWAP16, 0},
    {"ssv-p1.bin", 0xb6cbe386, 4194304, 0, 4194304, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_samsho5b_cslot1_fixed[] = {
    {"ssv-s1.bin", 0x70f667d0, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_samsho5b_cslot1_audiocpu[] = {
    {"ssv-m1.bin", 0x18114fb1, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"ssv-m1.bin", 0x18114fb1, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_samsho5b_cslot1_ymsnd_adpcma[] = {
    {"ssv-v1.bin", 0xa3609761, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"ssv-v2.bin", 0xcbd6ebd5, 4194304, 0, 4194304, 4194304, ROM_LINEAR, 0},
    {"ssv-v3.bin", 0x6f1c2703, 4194304, 0, 8388608, 4194304, ROM_LINEAR, 0},
    {"ssv-v4.bin", 0x5020c055, 4194304, 0, 12582912, 4194304, ROM_LINEAR, 0},
};
static const RomLoad chips_samsho5b_cslot1_sprites[] = {
    {"ssv-c1.bin", 0x9c564a01, 16777216, 0, 0, 16777216, ROM_BYTE16, 0},
    {"ssv-c2.bin", 0x4b73b8da, 16777216, 0, 1, 16777216, ROM_BYTE16, 0},
    {"ssv-c3.bin", 0x029f9bb5, 16777216, 0, 33554432, 16777216, ROM_BYTE16, 0},
    {"ssv-c4.bin", 0x75722430, 16777216, 0, 33554433, 16777216, ROM_BYTE16, 0},
};
static const RomRegion regions_samsho5b[] = {
    {"cslot1:maincpu", 8388608, 0, chips_samsho5b_cslot1_maincpu, N(chips_samsho5b_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_samsho5b_cslot1_fixed, N(chips_samsho5b_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_samsho5b_cslot1_audiocpu, N(chips_samsho5b_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_samsho5b_cslot1_ymsnd_adpcma, N(chips_samsho5b_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_samsho5b_cslot1_sprites, N(chips_samsho5b_cslot1_sprites)},
};
static const RomLoad chips_kof2003_cslot1_maincpu[] = {
    {"271-p1c.p1", 0x530ecc14, 4194304, 0, 0, 4194304, ROM_SWAP32, 0},
    {"271-p2c.p2", 0xfd568da9, 4194304, 0, 2, 4194304, ROM_SWAP32, 0},
    {"271-p3c.p3", 0xaec5b4a9, 1048576, 0, 8388608, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_kof2003_cslot1_audiocrypt[] = {
    {"271-m1c.m1", 0xf5515629, 524288, 0, 0, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_kof2003_cslot1_ymsnd_adpcma[] = {
    {"271-v1c.v1", 0xffa3f8c7, 8388608, 0, 0, 8388608, ROM_LINEAR, 0},
    {"271-v2c.v2", 0x5382c7d1, 8388608, 0, 8388608, 8388608, ROM_LINEAR, 0},
};
static const RomLoad chips_kof2003_cslot1_sprites[] = {
    {"271-c1c.c1", 0xb1dc25d0, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"271-c2c.c2", 0xd5362437, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
    {"271-c3c.c3", 0x0a1fbeab, 8388608, 0, 16777216, 8388608, ROM_BYTE16, 0},
    {"271-c4c.c4", 0x87b19a0c, 8388608, 0, 16777217, 8388608, ROM_BYTE16, 0},
    {"271-c5c.c5", 0x704ea371, 8388608, 0, 33554432, 8388608, ROM_BYTE16, 0},
    {"271-c6c.c6", 0x20a1164c, 8388608, 0, 33554433, 8388608, ROM_BYTE16, 0},
    {"271-c7c.c7", 0x189aba7f, 8388608, 0, 50331648, 8388608, ROM_BYTE16, 0},
    {"271-c8c.c8", 0x20ec4fdc, 8388608, 0, 50331649, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_kof2003[] = {
    {"cslot1:maincpu", 9437184, 0, chips_kof2003_cslot1_maincpu, N(chips_kof2003_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 524288, 0, chips_svc_cslot1_fixed, N(chips_svc_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 255, NULL, 0},
    {"cslot1:audiocrypt", 524288, 0, chips_kof2003_cslot1_audiocrypt, N(chips_kof2003_cslot1_audiocrypt)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_kof2003_cslot1_ymsnd_adpcma, N(chips_kof2003_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_kof2003_cslot1_sprites, N(chips_kof2003_cslot1_sprites)},
};
static const RomLoad chips_kof2003h_cslot1_maincpu[] = {
    {"271-p1k.p1", 0xd0d0ae3e, 4194304, 0, 0, 4194304, ROM_SWAP32, 0},
    {"271-p2k.p2", 0xfb3f79d9, 4194304, 0, 2, 4194304, ROM_SWAP32, 0},
    {"271-p3k.p3", 0x232702ad, 1048576, 0, 8388608, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_kof2003h_cslot1_audiocrypt[] = {
    {"271-m1k.m1", 0x48d9affe, 524288, 0, 0, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_kof2003h_cslot1_sprites[] = {
    {"271-c1k.c1", 0xefb9dd24, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"271-c2k.c2", 0x3fb90447, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
    {"271-c3k.c3", 0x27950f28, 8388608, 0, 16777216, 8388608, ROM_BYTE16, 0},
    {"271-c4k.c4", 0x735177f8, 8388608, 0, 16777217, 8388608, ROM_BYTE16, 0},
    {"271-c5k.c5", 0xa51b7c0f, 8388608, 0, 33554432, 8388608, ROM_BYTE16, 0},
    {"271-c6k.c6", 0xd5cae4e0, 8388608, 0, 33554433, 8388608, ROM_BYTE16, 0},
    {"271-c7k.c7", 0xe65ae2d0, 8388608, 0, 50331648, 8388608, ROM_BYTE16, 0},
    {"271-c8k.c8", 0x312f528c, 8388608, 0, 50331649, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_kof2003h[] = {
    {"cslot1:maincpu", 9437184, 0, chips_kof2003h_cslot1_maincpu, N(chips_kof2003h_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 524288, 0, chips_svc_cslot1_fixed, N(chips_svc_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 255, NULL, 0},
    {"cslot1:audiocrypt", 524288, 0, chips_kof2003h_cslot1_audiocrypt, N(chips_kof2003h_cslot1_audiocrypt)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_kof2003_cslot1_ymsnd_adpcma, N(chips_kof2003_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_kof2003h_cslot1_sprites, N(chips_kof2003h_cslot1_sprites)},
};
static const RomLoad chips_kf2k3bl_cslot1_maincpu[] = {
    {"2k3-p1.bin", 0x92ed6ee3, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
    {"2k3-p2.bin", 0x5d3d8bb3, 4194304, 0, 5242880, 2097152, ROM_SWAP16, 0},
    {"2k3-p2.bin", 0x5d3d8bb3, 4194304, 2097152, 0, 1048576, ROM_SWAP16, 0},
    {"2k3-p2.bin", 0x5d3d8bb3, 4194304, 3145728, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_kf2k3bl_cslot1_fixed[] = {
    {"2k3-s1.bin", 0x482c48a5, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_kf2k3bl_cslot1_audiocpu[] = {
    {"2k3-m1.bin", 0x3a4969ff, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"2k3-m1.bin", 0x3a4969ff, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomRegion regions_kf2k3bl[] = {
    {"cslot1:maincpu", 8388608, 0, chips_kf2k3bl_cslot1_maincpu, N(chips_kf2k3bl_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kf2k3bl_cslot1_fixed, N(chips_kf2k3bl_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_kf2k3bl_cslot1_audiocpu, N(chips_kf2k3bl_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_kof2003_cslot1_ymsnd_adpcma, N(chips_kof2003_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_kof2003_cslot1_sprites, N(chips_kof2003_cslot1_sprites)},
};
static const RomLoad chips_kf2k3bla_cslot1_maincpu[] = {
    {"2k3-p1bl.bin", 0x4ea414dd, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"2k3-p3bl.bin", 0x370acbff, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
    {"2k3-p2bl.bin", 0x9c04fc52, 2097152, 0, 5242880, 2097152, ROM_SWAP16, 0},
};
static const RomRegion regions_kf2k3bla[] = {
    {"cslot1:maincpu", 7340032, 0, chips_kf2k3bla_cslot1_maincpu, N(chips_kf2k3bla_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kf2k3bl_cslot1_fixed, N(chips_kf2k3bl_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_kf2k3bl_cslot1_audiocpu, N(chips_kf2k3bl_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_kof2003_cslot1_ymsnd_adpcma, N(chips_kof2003_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_kof2003_cslot1_sprites, N(chips_kof2003_cslot1_sprites)},
};
static const RomLoad chips_kf2k3pl_cslot1_maincpu[] = {
    {"2k3-p1pl.bin", 0x07b84112, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"2k3-p3bl.bin", 0x370acbff, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
    {"2k3-p2bl.bin", 0x9c04fc52, 2097152, 0, 5242880, 2097152, ROM_SWAP16, 0},
};
static const RomLoad chips_kf2k3pl_cslot1_fixed[] = {
    {"2k3-s1pl.bin", 0xad548a36, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomRegion regions_kf2k3pl[] = {
    {"cslot1:maincpu", 7340032, 0, chips_kf2k3pl_cslot1_maincpu, N(chips_kf2k3pl_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kf2k3pl_cslot1_fixed, N(chips_kf2k3pl_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_kf2k3bl_cslot1_audiocpu, N(chips_kf2k3bl_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_kof2003_cslot1_ymsnd_adpcma, N(chips_kof2003_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_kof2003_cslot1_sprites, N(chips_kof2003_cslot1_sprites)},
};
static const RomLoad chips_kf2k3upl_cslot1_maincpu[] = {
    {"2k3-p1up.bin", 0x87294c01, 8388608, 0, 0, 8388608, ROM_SWAP16, 0},
};
static const RomLoad chips_kf2k3upl_cslot1_fixed[] = {
    {"2k3-s1up.bin", 0xe5708c0c, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomRegion regions_kf2k3upl[] = {
    {"cslot1:maincpu", 8388608, 0, chips_kf2k3upl_cslot1_maincpu, N(chips_kf2k3upl_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kf2k3upl_cslot1_fixed, N(chips_kf2k3upl_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_kf2k3bl_cslot1_audiocpu, N(chips_kf2k3bl_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_kof2003_cslot1_ymsnd_adpcma, N(chips_kof2003_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_kof2003_cslot1_sprites, N(chips_kof2003_cslot1_sprites)},
};
static const RomLoad chips_samsh5sp_cslot1_maincpu[] = {
    {"272-p1.p1", 0xfb7a6bba, 4194304, 0, 0, 4194304, ROM_SWAP16, 0},
    {"272-p2.sp2", 0x63492ea6, 4194304, 0, 4194304, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_samsh5sp_cslot1_audiocrypt[] = {
    {"272-m1.m1", 0xadeebf40, 524288, 0, 0, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_samsh5sp_cslot1_ymsnd_adpcma[] = {
    {"272-v1.v1", 0x76a94127, 8388608, 0, 0, 8388608, ROM_LINEAR, 0},
    {"272-v2.v2", 0x4ba507f1, 8388608, 0, 8388608, 8388608, ROM_LINEAR, 0},
};
static const RomLoad chips_samsh5sp_cslot1_sprites[] = {
    {"272-c1.c1", 0x4f97661a, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"272-c2.c2", 0xa3afda4f, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
    {"272-c3.c3", 0x8c3c7502, 8388608, 0, 16777216, 8388608, ROM_BYTE16, 0},
    {"272-c4.c4", 0x32d5e2e2, 8388608, 0, 16777217, 8388608, ROM_BYTE16, 0},
    {"272-c5.c5", 0x6ce085bc, 8388608, 0, 33554432, 8388608, ROM_BYTE16, 0},
    {"272-c6.c6", 0x05c8dc8e, 8388608, 0, 33554433, 8388608, ROM_BYTE16, 0},
    {"272-c7.c7", 0x1417b742, 8388608, 0, 50331648, 8388608, ROM_BYTE16, 0},
    {"272-c8.c8", 0xd49773cd, 8388608, 0, 50331649, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_samsh5sp[] = {
    {"cslot1:maincpu", 8388608, 0, chips_samsh5sp_cslot1_maincpu, N(chips_samsh5sp_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 131072, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 255, NULL, 0},
    {"cslot1:audiocrypt", 524288, 0, chips_samsh5sp_cslot1_audiocrypt, N(chips_samsh5sp_cslot1_audiocrypt)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_samsh5sp_cslot1_ymsnd_adpcma, N(chips_samsh5sp_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_samsh5sp_cslot1_sprites, N(chips_samsh5sp_cslot1_sprites)},
};
static const RomLoad chips_samsh5sph_cslot1_maincpu[] = {
    {"272-p1ca.p1", 0xc30a08dd, 4194304, 0, 0, 4194304, ROM_SWAP16, 0},
    {"272-p2ca.sp2", 0xbd64a518, 4194304, 0, 4194304, 4194304, ROM_SWAP16, 0},
};
static const RomRegion regions_samsh5sph[] = {
    {"cslot1:maincpu", 8388608, 0, chips_samsh5sph_cslot1_maincpu, N(chips_samsh5sph_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 131072, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 255, NULL, 0},
    {"cslot1:audiocrypt", 524288, 0, chips_samsh5sp_cslot1_audiocrypt, N(chips_samsh5sp_cslot1_audiocrypt)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_samsh5sp_cslot1_ymsnd_adpcma, N(chips_samsh5sp_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_samsh5sp_cslot1_sprites, N(chips_samsh5sp_cslot1_sprites)},
};
static const RomLoad chips_samsh5spho_cslot1_maincpu[] = {
    {"272-p1c.p1", 0x9291794d, 4194304, 0, 0, 4194304, ROM_SWAP16, 0},
    {"272-p2c.sp2", 0xfa1a7dd8, 4194304, 0, 4194304, 4194304, ROM_SWAP16, 0},
};
static const RomRegion regions_samsh5spho[] = {
    {"cslot1:maincpu", 8388608, 0, chips_samsh5spho_cslot1_maincpu, N(chips_samsh5spho_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 131072, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 255, NULL, 0},
    {"cslot1:audiocrypt", 524288, 0, chips_samsh5sp_cslot1_audiocrypt, N(chips_samsh5sp_cslot1_audiocrypt)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_samsh5sp_cslot1_ymsnd_adpcma, N(chips_samsh5sp_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_samsh5sp_cslot1_sprites, N(chips_samsh5sp_cslot1_sprites)},
};
static const RomLoad chips_maglord_cslot1_maincpu[] = {
    {"005-pg1.p1", 0xbd0a492d, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_maglord_cslot1_fixed[] = {
    {"005-s1.s1", 0x1c5369a2, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_maglord_cslot1_audiocpu[] = {
    {"005-m1.m1", 0x26259f0f, 262144, 0, 0, 262144, ROM_LINEAR, 0},
    {"005-m1.m1", 0x26259f0f, 262144, 0, 65536, 262144, ROM_LINEAR, 0},
};
static const RomLoad chips_maglord_cslot1_ymsnd_adpcma[] = {
    {"005-v11.v11", 0xcc0455fd, 524288, 0, 0, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_maglord_cslot1_ymsnd_adpcmb[] = {
    {"005-v21.v21", 0xf94ab5b7, 524288, 0, 0, 524288, ROM_LINEAR, 0},
    {"005-v22.v22", 0x232cfd04, 524288, 0, 524288, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_maglord_cslot1_sprites[] = {
    {"005-c1.c1", 0x806aee34, 524288, 0, 0, 524288, ROM_BYTE16, 0},
    {"005-c2.c2", 0x34aa9a86, 524288, 0, 1, 524288, ROM_BYTE16, 0},
    {"005-c3.c3", 0xc4c2b926, 524288, 0, 1048576, 524288, ROM_BYTE16, 0},
    {"005-c4.c4", 0x9c46dcf4, 524288, 0, 1048577, 524288, ROM_BYTE16, 0},
    {"005-c5.c5", 0x69086dec, 524288, 0, 2097152, 524288, ROM_BYTE16, 0},
    {"005-c6.c6", 0xab7ac142, 524288, 0, 2097153, 524288, ROM_BYTE16, 0},
};
static const RomRegion regions_maglord[] = {
    {"cslot1:maincpu", 1048576, 0, chips_maglord_cslot1_maincpu, N(chips_maglord_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_maglord_cslot1_fixed, N(chips_maglord_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 327680, 0, chips_maglord_cslot1_audiocpu, N(chips_maglord_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 524288, 0, chips_maglord_cslot1_ymsnd_adpcma, N(chips_maglord_cslot1_ymsnd_adpcma)},
    {"cslot1:ymsnd:adpcmb", 1048576, 0, chips_maglord_cslot1_ymsnd_adpcmb, N(chips_maglord_cslot1_ymsnd_adpcmb)},
    {"cslot1:sprites", 3145728, 0, chips_maglord_cslot1_sprites, N(chips_maglord_cslot1_sprites)},
};
static const RomLoad chips_maglordh_cslot1_maincpu[] = {
    {"005-p1.p1", 0x599043c5, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomRegion regions_maglordh[] = {
    {"cslot1:maincpu", 1048576, 0, chips_maglordh_cslot1_maincpu, N(chips_maglordh_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_maglord_cslot1_fixed, N(chips_maglord_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 327680, 0, chips_maglord_cslot1_audiocpu, N(chips_maglord_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 524288, 0, chips_maglord_cslot1_ymsnd_adpcma, N(chips_maglord_cslot1_ymsnd_adpcma)},
    {"cslot1:ymsnd:adpcmb", 1048576, 0, chips_maglord_cslot1_ymsnd_adpcmb, N(chips_maglord_cslot1_ymsnd_adpcmb)},
    {"cslot1:sprites", 3145728, 0, chips_maglord_cslot1_sprites, N(chips_maglord_cslot1_sprites)},
};
static const RomLoad chips_ncombat_cslot1_maincpu[] = {
    {"009-p1.p1", 0xb45fcfbf, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_ncombat_cslot1_fixed[] = {
    {"009-s1.s1", 0xd49afee8, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_ncombat_cslot1_audiocpu[] = {
    {"009-m1.m1", 0xb5819863, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"009-m1.m1", 0xb5819863, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_ncombat_cslot1_ymsnd_adpcma[] = {
    {"009-v11.v11", 0xcf32a59c, 524288, 0, 0, 524288, ROM_LINEAR, 0},
    {"009-v12.v12", 0x7b3588b7, 524288, 0, 524288, 524288, ROM_LINEAR, 0},
    {"009-v13.v13", 0x505a01b5, 524288, 0, 1048576, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_ncombat_cslot1_ymsnd_adpcmb[] = {
    {"009-v21.v21", 0x365f9011, 524288, 0, 0, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_ncombat_cslot1_sprites[] = {
    {"009-c1.c1", 0x33cc838e, 524288, 0, 0, 524288, ROM_BYTE16, 0},
    {"009-c2.c2", 0x26877feb, 524288, 0, 1, 524288, ROM_BYTE16, 0},
    {"009-c3.c3", 0x3b60a05d, 524288, 0, 1048576, 524288, ROM_BYTE16, 0},
    {"009-c4.c4", 0x39c2d039, 524288, 0, 1048577, 524288, ROM_BYTE16, 0},
    {"009-c5.c5", 0x67a4344e, 524288, 0, 2097152, 524288, ROM_BYTE16, 0},
    {"009-c6.c6", 0x2eca8b19, 524288, 0, 2097153, 524288, ROM_BYTE16, 0},
};
static const RomRegion regions_ncombat[] = {
    {"cslot1:maincpu", 1048576, 0, chips_ncombat_cslot1_maincpu, N(chips_ncombat_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_ncombat_cslot1_fixed, N(chips_ncombat_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_ncombat_cslot1_audiocpu, N(chips_ncombat_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 1572864, 0, chips_ncombat_cslot1_ymsnd_adpcma, N(chips_ncombat_cslot1_ymsnd_adpcma)},
    {"cslot1:ymsnd:adpcmb", 524288, 0, chips_ncombat_cslot1_ymsnd_adpcmb, N(chips_ncombat_cslot1_ymsnd_adpcmb)},
    {"cslot1:sprites", 3145728, 0, chips_ncombat_cslot1_sprites, N(chips_ncombat_cslot1_sprites)},
};
static const RomLoad chips_ncombath_cslot1_maincpu[] = {
    {"009-pg1.p1", 0x8e9f0add, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomRegion regions_ncombath[] = {
    {"cslot1:maincpu", 1048576, 0, chips_ncombath_cslot1_maincpu, N(chips_ncombath_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_ncombat_cslot1_fixed, N(chips_ncombat_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_ncombat_cslot1_audiocpu, N(chips_ncombat_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 1572864, 0, chips_ncombat_cslot1_ymsnd_adpcma, N(chips_ncombat_cslot1_ymsnd_adpcma)},
    {"cslot1:ymsnd:adpcmb", 524288, 0, chips_ncombat_cslot1_ymsnd_adpcmb, N(chips_ncombat_cslot1_ymsnd_adpcmb)},
    {"cslot1:sprites", 3145728, 0, chips_ncombat_cslot1_sprites, N(chips_ncombat_cslot1_sprites)},
};
static const RomLoad chips_bjourney_cslot1_maincpu[] = {
    {"022-p1.p1", 0x6a2f6d4a, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_bjourney_cslot1_fixed[] = {
    {"022-s1.s1", 0x843c3624, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_bjourney_cslot1_audiocpu[] = {
    {"022-m1.m1", 0x8e1d4ab6, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"022-m1.m1", 0x8e1d4ab6, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_bjourney_cslot1_ymsnd_adpcma[] = {
    {"022-v11.v11", 0x2cb4ad91, 1048576, 0, 0, 1048576, ROM_LINEAR, 0},
    {"022-v22.v22", 0x65a54d13, 1048576, 0, 1048576, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_bjourney_cslot1_sprites[] = {
    {"022-c1.c1", 0x4d47a48c, 1048576, 0, 0, 1048576, ROM_BYTE16, 0},
    {"022-c2.c2", 0xe8c1491a, 1048576, 0, 1, 1048576, ROM_BYTE16, 0},
    {"022-c3.c3", 0x66e69753, 524288, 0, 2097152, 524288, ROM_BYTE16, 0},
    {"022-c4.c4", 0x71bfd48a, 524288, 0, 2097153, 524288, ROM_BYTE16, 0},
};
static const RomRegion regions_bjourney[] = {
    {"cslot1:maincpu", 1048576, 0, chips_bjourney_cslot1_maincpu, N(chips_bjourney_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_bjourney_cslot1_fixed, N(chips_bjourney_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_bjourney_cslot1_audiocpu, N(chips_bjourney_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_bjourney_cslot1_ymsnd_adpcma, N(chips_bjourney_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 3145728, 0, chips_bjourney_cslot1_sprites, N(chips_bjourney_cslot1_sprites)},
};
static const RomLoad chips_bjourneyh_cslot1_maincpu[] = {
    {"022-hp1.p1", 0x62cbe7b2, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
};
static const RomRegion regions_bjourneyh[] = {
    {"cslot1:maincpu", 1048576, 0, chips_bjourneyh_cslot1_maincpu, N(chips_bjourneyh_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_bjourney_cslot1_fixed, N(chips_bjourney_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_bjourney_cslot1_audiocpu, N(chips_bjourney_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_bjourney_cslot1_ymsnd_adpcma, N(chips_bjourney_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 3145728, 0, chips_bjourney_cslot1_sprites, N(chips_bjourney_cslot1_sprites)},
};
static const RomLoad chips_crsword_cslot1_maincpu[] = {
    {"037-p1.p1", 0xe7f2553c, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_crsword_cslot1_fixed[] = {
    {"037-s1.s1", 0x74651f27, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_crsword_cslot1_audiocpu[] = {
    {"037-m1.m1", 0x9504b2c6, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"037-m1.m1", 0x9504b2c6, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_crsword_cslot1_ymsnd_adpcma[] = {
    {"037-v1.v1", 0x61fedf65, 1048576, 0, 0, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_crsword_cslot1_sprites[] = {
    {"037-c1.c1", 0x09df6892, 1048576, 0, 0, 1048576, ROM_BYTE16, 0},
    {"037-c2.c2", 0xac122a78, 1048576, 0, 1, 1048576, ROM_BYTE16, 0},
    {"037-c3.c3", 0x9d7ed1ca, 1048576, 0, 2097152, 1048576, ROM_BYTE16, 0},
    {"037-c4.c4", 0x4a24395d, 1048576, 0, 2097153, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_crsword[] = {
    {"cslot1:maincpu", 1048576, 0, chips_crsword_cslot1_maincpu, N(chips_crsword_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_crsword_cslot1_fixed, N(chips_crsword_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_crsword_cslot1_audiocpu, N(chips_crsword_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 1048576, 0, chips_crsword_cslot1_ymsnd_adpcma, N(chips_crsword_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 4194304, 0, chips_crsword_cslot1_sprites, N(chips_crsword_cslot1_sprites)},
};
static const RomLoad chips_trally_cslot1_maincpu[] = {
    {"038-p1.p1", 0x1e52a576, 524288, 0, 0, 524288, ROM_SWAP16, 0},
    {"038-p2.p2", 0xa5193e2f, 524288, 0, 524288, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_trally_mcu[] = {
    {"hd6301v1p_m58_neo-coma", 0x0, 4096, 0, 0, 4096, ROM_UNDUMPED, 0},
};
static const RomLoad chips_trally_cslot1_fixed[] = {
    {"038-s1.s1", 0xfff62ae3, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_trally_cslot1_audiocpu[] = {
    {"038-m1.m1", 0x0908707e, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"038-m1.m1", 0x0908707e, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_trally_cslot1_ymsnd_adpcma[] = {
    {"038-v1.v1", 0x5ccd9fd5, 1048576, 0, 0, 1048576, ROM_LINEAR, 0},
    {"038-v2.v2", 0xddd8d1e6, 524288, 0, 1048576, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_trally_cslot1_sprites[] = {
    {"038-c1.c1", 0xc58323d4, 1048576, 0, 0, 1048576, ROM_BYTE16, 0},
    {"038-c2.c2", 0xbba9c29e, 1048576, 0, 1, 1048576, ROM_BYTE16, 0},
    {"038-c3.c3", 0x3bb7b9d6, 524288, 0, 2097152, 524288, ROM_BYTE16, 0},
    {"038-c4.c4", 0xa4513ecf, 524288, 0, 2097153, 524288, ROM_BYTE16, 0},
};
static const RomRegion regions_trally[] = {
    {"cslot1:maincpu", 1048576, 0, chips_trally_cslot1_maincpu, N(chips_trally_cslot1_maincpu)},
    {"mcu", 4096, 0, chips_trally_mcu, N(chips_trally_mcu)},
    {"cslot1:fixed", 131072, 0, chips_trally_cslot1_fixed, N(chips_trally_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_trally_cslot1_audiocpu, N(chips_trally_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 1572864, 0, chips_trally_cslot1_ymsnd_adpcma, N(chips_trally_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 3145728, 0, chips_trally_cslot1_sprites, N(chips_trally_cslot1_sprites)},
};
static const RomLoad chips_ncommand_cslot1_maincpu[] = {
    {"050-p1.p1", 0x4e097c40, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_ncommand_cslot1_fixed[] = {
    {"050-s1.s1", 0xdb8f9c8e, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_ncommand_cslot1_audiocpu[] = {
    {"050-m1.m1", 0x6fcf07d3, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"050-m1.m1", 0x6fcf07d3, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_ncommand_cslot1_ymsnd_adpcma[] = {
    {"050-v1.v1", 0x23c3ab42, 1048576, 0, 0, 1048576, ROM_LINEAR, 0},
    {"050-v2.v2", 0x80b8a984, 524288, 0, 1048576, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_ncommand_cslot1_sprites[] = {
    {"050-c1.c1", 0x87421a0a, 1048576, 0, 0, 1048576, ROM_BYTE16, 0},
    {"050-c2.c2", 0xc4cf5548, 1048576, 0, 1, 1048576, ROM_BYTE16, 0},
    {"050-c3.c3", 0x03422c1e, 1048576, 0, 2097152, 1048576, ROM_BYTE16, 0},
    {"050-c4.c4", 0x0845eadb, 1048576, 0, 2097153, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_ncommand[] = {
    {"cslot1:maincpu", 1048576, 0, chips_ncommand_cslot1_maincpu, N(chips_ncommand_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_ncommand_cslot1_fixed, N(chips_ncommand_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_ncommand_cslot1_audiocpu, N(chips_ncommand_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 1572864, 0, chips_ncommand_cslot1_ymsnd_adpcma, N(chips_ncommand_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 4194304, 0, chips_ncommand_cslot1_sprites, N(chips_ncommand_cslot1_sprites)},
};
static const RomLoad chips_wh1_cslot1_maincpu[] = {
    {"053-epr.p1", 0xd42e1e9a, 524288, 0, 0, 524288, ROM_SWAP16, 0},
    {"053-epr.p2", 0x0e33e8a3, 524288, 0, 524288, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_wh1_cslot1_fixed[] = {
    {"053-s1.s1", 0x8c2c2d6b, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_wh1_cslot1_audiocpu[] = {
    {"053-m1.m1", 0x1bd9d04b, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"053-m1.m1", 0x1bd9d04b, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_wh1_cslot1_ymsnd_adpcma[] = {
    {"053-v2.v2", 0xa68df485, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"053-v4.v4", 0x7bea8f66, 1048576, 0, 2097152, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_wh1_cslot1_sprites[] = {
    {"053-c1.c1", 0x85eb5bce, 2097152, 0, 0, 1048576, ROM_BYTE16, 0},
    {"053-c1.c1", 0x85eb5bce, 2097152, 1048576, 4194304, 1048576, ROM_BYTE16, 0},
    {"053-c2.c2", 0xec93b048, 2097152, 0, 1, 1048576, ROM_BYTE16, 0},
    {"053-c2.c2", 0xec93b048, 2097152, 1048576, 4194305, 1048576, ROM_BYTE16, 0},
    {"053-c3.c3", 0x0dd64965, 1048576, 0, 2097152, 1048576, ROM_BYTE16, 0},
    {"053-c4.c4", 0x9270d954, 1048576, 0, 2097153, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_wh1[] = {
    {"cslot1:maincpu", 1048576, 0, chips_wh1_cslot1_maincpu, N(chips_wh1_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_wh1_cslot1_fixed, N(chips_wh1_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_wh1_cslot1_audiocpu, N(chips_wh1_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 3145728, 0, chips_wh1_cslot1_ymsnd_adpcma, N(chips_wh1_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 6291456, 0, chips_wh1_cslot1_sprites, N(chips_wh1_cslot1_sprites)},
};
static const RomLoad chips_wh1h_cslot1_maincpu[] = {
    {"053-p1.p1", 0x95b574cb, 524288, 0, 0, 524288, ROM_SWAP16, 0},
    {"053-p2.p2", 0xf198ed45, 524288, 0, 524288, 524288, ROM_SWAP16, 0},
};
static const RomRegion regions_wh1h[] = {
    {"cslot1:maincpu", 1048576, 0, chips_wh1h_cslot1_maincpu, N(chips_wh1h_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_wh1_cslot1_fixed, N(chips_wh1_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_wh1_cslot1_audiocpu, N(chips_wh1_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 3145728, 0, chips_wh1_cslot1_ymsnd_adpcma, N(chips_wh1_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 6291456, 0, chips_wh1_cslot1_sprites, N(chips_wh1_cslot1_sprites)},
};
static const RomLoad chips_wh1ha_cslot1_maincpu[] = {
    {"053-p1_a.p1", 0xed29fde2, 524288, 0, 0, 524288, ROM_SWAP16, 0},
    {"053-p2_a.p2", 0x98f2b158, 524288, 0, 524288, 524288, ROM_SWAP16, 0},
};
static const RomRegion regions_wh1ha[] = {
    {"cslot1:maincpu", 1048576, 0, chips_wh1ha_cslot1_maincpu, N(chips_wh1ha_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_wh1_cslot1_fixed, N(chips_wh1_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_wh1_cslot1_audiocpu, N(chips_wh1_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 3145728, 0, chips_wh1_cslot1_ymsnd_adpcma, N(chips_wh1_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 6291456, 0, chips_wh1_cslot1_sprites, N(chips_wh1_cslot1_sprites)},
};
static const RomLoad chips_wh2_cslot1_maincpu[] = {
    {"057-p1.p1", 0x65a891d9, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"057-p1.p1", 0x65a891d9, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_wh2_cslot1_fixed[] = {
    {"057-s1.s1", 0xfcaeb3a4, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_wh2_cslot1_audiocpu[] = {
    {"057-m1.m1", 0x8fa3bc77, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"057-m1.m1", 0x8fa3bc77, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_wh2_cslot1_ymsnd_adpcma[] = {
    {"057-v1.v1", 0x8877e301, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"057-v2.v2", 0xc1317ff4, 2097152, 0, 2097152, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_wh2_cslot1_sprites[] = {
    {"057-c1.c1", 0x21c6bb91, 2097152, 0, 0, 2097152, ROM_BYTE16, 0},
    {"057-c2.c2", 0xa3999925, 2097152, 0, 1, 2097152, ROM_BYTE16, 0},
    {"057-c3.c3", 0xb725a219, 2097152, 0, 4194304, 2097152, ROM_BYTE16, 0},
    {"057-c4.c4", 0x8d96425e, 2097152, 0, 4194305, 2097152, ROM_BYTE16, 0},
    {"057-c5.c5", 0xb20354af, 2097152, 0, 8388608, 2097152, ROM_BYTE16, 0},
    {"057-c6.c6", 0xb13d1de3, 2097152, 0, 8388609, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_wh2[] = {
    {"cslot1:maincpu", 2097152, 0, chips_wh2_cslot1_maincpu, N(chips_wh2_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_wh2_cslot1_fixed, N(chips_wh2_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_wh2_cslot1_audiocpu, N(chips_wh2_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 4194304, 0, chips_wh2_cslot1_ymsnd_adpcma, N(chips_wh2_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 12582912, 0, chips_wh2_cslot1_sprites, N(chips_wh2_cslot1_sprites)},
};
static const RomLoad chips_wh2h_cslot1_maincpu[] = {
    {"057-pg1.p1", 0xcde9aff5, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"057-pg1.p1", 0xcde9aff5, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomRegion regions_wh2h[] = {
    {"cslot1:maincpu", 2097152, 0, chips_wh2h_cslot1_maincpu, N(chips_wh2h_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_wh2_cslot1_fixed, N(chips_wh2_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_wh2_cslot1_audiocpu, N(chips_wh2_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 4194304, 0, chips_wh2_cslot1_ymsnd_adpcma, N(chips_wh2_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 12582912, 0, chips_wh2_cslot1_sprites, N(chips_wh2_cslot1_sprites)},
};
static const RomLoad chips_wh2j_cslot1_maincpu[] = {
    {"064-p1.p1", 0x385a2e86, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"064-p1.p1", 0x385a2e86, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_wh2j_cslot1_fixed[] = {
    {"064-s1.s1", 0x2a03998a, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_wh2j_cslot1_audiocpu[] = {
    {"064-m1.m1", 0xd2eec9d3, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"064-m1.m1", 0xd2eec9d3, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_wh2j_cslot1_ymsnd_adpcma[] = {
    {"064-v1.v1", 0xaa277109, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"064-v2.v2", 0xb6527edd, 2097152, 0, 2097152, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_wh2j_cslot1_sprites[] = {
    {"064-c1.c1", 0x2ec87cea, 2097152, 0, 0, 2097152, ROM_BYTE16, 0},
    {"064-c2.c2", 0x526b81ab, 2097152, 0, 1, 2097152, ROM_BYTE16, 0},
    {"064-c3.c3", 0x436d1b31, 2097152, 0, 4194304, 2097152, ROM_BYTE16, 0},
    {"064-c4.c4", 0xf9c8dd26, 2097152, 0, 4194305, 2097152, ROM_BYTE16, 0},
    {"064-c5.c5", 0x8e34a9f4, 2097152, 0, 8388608, 2097152, ROM_BYTE16, 0},
    {"064-c6.c6", 0xa43e4766, 2097152, 0, 8388609, 2097152, ROM_BYTE16, 0},
    {"064-c7.c7", 0x59d97215, 2097152, 0, 12582912, 2097152, ROM_BYTE16, 0},
    {"064-c8.c8", 0xfc092367, 2097152, 0, 12582913, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_wh2j[] = {
    {"cslot1:maincpu", 2097152, 0, chips_wh2j_cslot1_maincpu, N(chips_wh2j_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_wh2j_cslot1_fixed, N(chips_wh2j_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_wh2j_cslot1_audiocpu, N(chips_wh2j_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 4194304, 0, chips_wh2j_cslot1_ymsnd_adpcma, N(chips_wh2j_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 16777216, 0, chips_wh2j_cslot1_sprites, N(chips_wh2j_cslot1_sprites)},
};
static const RomLoad chips_aodk_cslot1_maincpu[] = {
    {"074-p1.p1", 0x62369553, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"074-p1.p1", 0x62369553, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_aodk_cslot1_fixed[] = {
    {"074-s1.s1", 0x96148d2b, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_aodk_cslot1_audiocpu[] = {
    {"074-m1.m1", 0x5a52a9d1, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"074-m1.m1", 0x5a52a9d1, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_aodk_cslot1_ymsnd_adpcma[] = {
    {"074-v1.v1", 0x7675b8fa, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"074-v2.v2", 0xa9da86e9, 2097152, 0, 2097152, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_aodk_cslot1_sprites[] = {
    {"074-c1.c1", 0xa0b39344, 2097152, 0, 0, 2097152, ROM_BYTE16, 0},
    {"074-c2.c2", 0x203f6074, 2097152, 0, 1, 2097152, ROM_BYTE16, 0},
    {"074-c3.c3", 0x7fff4d41, 2097152, 0, 4194304, 2097152, ROM_BYTE16, 0},
    {"074-c4.c4", 0x48db3e0a, 2097152, 0, 4194305, 2097152, ROM_BYTE16, 0},
    {"074-c5.c5", 0xc74c5e51, 2097152, 0, 8388608, 2097152, ROM_BYTE16, 0},
    {"074-c6.c6", 0x73e8e7e0, 2097152, 0, 8388609, 2097152, ROM_BYTE16, 0},
    {"074-c7.c7", 0xac7daa01, 2097152, 0, 12582912, 2097152, ROM_BYTE16, 0},
    {"074-c8.c8", 0x14e7ad71, 2097152, 0, 12582913, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_aodk[] = {
    {"cslot1:maincpu", 2097152, 0, chips_aodk_cslot1_maincpu, N(chips_aodk_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_aodk_cslot1_fixed, N(chips_aodk_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_aodk_cslot1_audiocpu, N(chips_aodk_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 4194304, 0, chips_aodk_cslot1_ymsnd_adpcma, N(chips_aodk_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 16777216, 0, chips_aodk_cslot1_sprites, N(chips_aodk_cslot1_sprites)},
};
static const RomLoad chips_whp_cslot1_maincpu[] = {
    {"090-p1.p1", 0xafaa4702, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"090-p1.p1", 0xafaa4702, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_whp_cslot1_fixed[] = {
    {"090-s1.s1", 0x174a880f, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_whp_cslot1_audiocpu[] = {
    {"090-m1.m1", 0x28065668, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"090-m1.m1", 0x28065668, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_whp_cslot1_ymsnd_adpcma[] = {
    {"090-v1.v1", 0x30cf2709, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"064-v2.v2", 0xb6527edd, 2097152, 0, 2097152, 2097152, ROM_LINEAR, 0},
    {"090-v3.v3", 0x1908a7ce, 2097152, 0, 4194304, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_whp_cslot1_sprites[] = {
    {"090-c1.c1", 0xcd30ed9b, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"090-c2.c2", 0x10eed5ee, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
    {"064-c3.c3", 0x436d1b31, 2097152, 0, 8388608, 2097152, ROM_BYTE16, 0},
    {"064-c4.c4", 0xf9c8dd26, 2097152, 0, 8388609, 2097152, ROM_BYTE16, 0},
    {"064-c5.c5", 0x8e34a9f4, 2097152, 0, 16777216, 2097152, ROM_BYTE16, 0},
    {"064-c6.c6", 0xa43e4766, 2097152, 0, 16777217, 2097152, ROM_BYTE16, 0},
    {"064-c7.c7", 0x59d97215, 2097152, 0, 25165824, 2097152, ROM_BYTE16, 0},
    {"064-c8.c8", 0xfc092367, 2097152, 0, 25165825, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_whp[] = {
    {"cslot1:maincpu", 2097152, 0, chips_whp_cslot1_maincpu, N(chips_whp_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_whp_cslot1_fixed, N(chips_whp_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_whp_cslot1_audiocpu, N(chips_whp_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 6291456, 0, chips_whp_cslot1_ymsnd_adpcma, N(chips_whp_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 29360128, 0, chips_whp_cslot1_sprites, N(chips_whp_cslot1_sprites)},
};
static const RomLoad chips_moshougi_cslot1_maincpu[] = {
    {"203-p1.p1", 0x7ba70e2d, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_moshougi_cslot1_fixed[] = {
    {"203-s1.s1", 0xbfdc8309, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_moshougi_cslot1_audiocpu[] = {
    {"203-m1.m1", 0xa602c2c2, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"203-m1.m1", 0xa602c2c2, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_moshougi_cslot1_ymsnd_adpcma[] = {
    {"203-v1.v1", 0xbaa2b9a5, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_moshougi_cslot1_sprites[] = {
    {"203-c1.c1", 0xbba9e8c0, 2097152, 0, 0, 2097152, ROM_BYTE16, 0},
    {"203-c2.c2", 0x2574be03, 2097152, 0, 1, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_moshougi[] = {
    {"cslot1:maincpu", 1048576, 0, chips_moshougi_cslot1_maincpu, N(chips_moshougi_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_moshougi_cslot1_fixed, N(chips_moshougi_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_moshougi_cslot1_audiocpu, N(chips_moshougi_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_moshougi_cslot1_ymsnd_adpcma, N(chips_moshougi_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 4194304, 0, chips_moshougi_cslot1_sprites, N(chips_moshougi_cslot1_sprites)},
};
static const RomLoad chips_overtop_cslot1_maincpu[] = {
    {"212-p1.p1", 0x16c063a9, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"212-p1.p1", 0x16c063a9, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_overtop_cslot1_fixed[] = {
    {"212-s1.s1", 0x481d3ddc, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_overtop_cslot1_audiocpu[] = {
    {"212-m1.m1", 0xfcab6191, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"212-m1.m1", 0xfcab6191, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_overtop_cslot1_ymsnd_adpcma[] = {
    {"212-v1.v1", 0x013d4ef9, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
};
static const RomLoad chips_overtop_cslot1_sprites[] = {
    {"212-c1.c1", 0x50f43087, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"212-c2.c2", 0xa5b39807, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
    {"212-c3.c3", 0x9252ea02, 4194304, 0, 8388608, 4194304, ROM_BYTE16, 0},
    {"212-c4.c4", 0x5f41a699, 4194304, 0, 8388609, 4194304, ROM_BYTE16, 0},
    {"212-c5.c5", 0xfc858bef, 2097152, 0, 16777216, 2097152, ROM_BYTE16, 0},
    {"212-c6.c6", 0x0589c15e, 2097152, 0, 16777217, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_overtop[] = {
    {"cslot1:maincpu", 2097152, 0, chips_overtop_cslot1_maincpu, N(chips_overtop_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_overtop_cslot1_fixed, N(chips_overtop_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_overtop_cslot1_audiocpu, N(chips_overtop_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 4194304, 0, chips_overtop_cslot1_ymsnd_adpcma, N(chips_overtop_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 20971520, 0, chips_overtop_cslot1_sprites, N(chips_overtop_cslot1_sprites)},
};
static const RomLoad chips_ninjamas_cslot1_maincpu[] = {
    {"217-p1.p1", 0x3e97ed69, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"217-p2.sp2", 0x191fca88, 2097152, 0, 1048576, 2097152, ROM_SWAP16, 0},
};
static const RomLoad chips_ninjamas_cslot1_fixed[] = {
    {"217-s1.s1", 0x8ff782f0, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_ninjamas_cslot1_audiocpu[] = {
    {"217-m1.m1", 0xd00fb2af, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"217-m1.m1", 0xd00fb2af, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_ninjamas_cslot1_ymsnd_adpcma[] = {
    {"217-v1.v1", 0x1c34e013, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"217-v2.v2", 0x22f1c681, 2097152, 0, 4194304, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_ninjamas_cslot1_sprites[] = {
    {"217-c1.c1", 0x5fe97bc4, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"217-c2.c2", 0x886e0d66, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
    {"217-c3.c3", 0x59e8525f, 4194304, 0, 8388608, 4194304, ROM_BYTE16, 0},
    {"217-c4.c4", 0x8521add2, 4194304, 0, 8388609, 4194304, ROM_BYTE16, 0},
    {"217-c5.c5", 0xfb1896e5, 4194304, 0, 16777216, 4194304, ROM_BYTE16, 0},
    {"217-c6.c6", 0x1c98c54b, 4194304, 0, 16777217, 4194304, ROM_BYTE16, 0},
    {"217-c7.c7", 0x8b0ede2e, 4194304, 0, 25165824, 4194304, ROM_BYTE16, 0},
    {"217-c8.c8", 0xa085bb61, 4194304, 0, 25165825, 4194304, ROM_BYTE16, 0},
};
static const RomRegion regions_ninjamas[] = {
    {"cslot1:maincpu", 3145728, 0, chips_ninjamas_cslot1_maincpu, N(chips_ninjamas_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_ninjamas_cslot1_fixed, N(chips_ninjamas_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_ninjamas_cslot1_audiocpu, N(chips_ninjamas_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 6291456, 0, chips_ninjamas_cslot1_ymsnd_adpcma, N(chips_ninjamas_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 33554432, 0, chips_ninjamas_cslot1_sprites, N(chips_ninjamas_cslot1_sprites)},
};
static const RomLoad chips_twinspri_cslot1_maincpu[] = {
    {"224-p1.p1", 0x7697e445, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"224-p1.p1", 0x7697e445, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_twinspri_cslot1_fixed[] = {
    {"224-s1.s1", 0xeeed5758, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_twinspri_cslot1_audiocpu[] = {
    {"224-m1.m1", 0x364d6f96, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"224-m1.m1", 0x364d6f96, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_twinspri_cslot1_ymsnd_adpcma[] = {
    {"224-v1.v1", 0xff57f088, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"224-v2.v2", 0x7ad26599, 2097152, 0, 4194304, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_twinspri_cslot1_sprites[] = {
    {"224-c1.c1", 0xf7da64ab, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"224-c2.c2", 0x4c09bbfb, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
    {"224-c3.c3", 0xc59e4129, 1048576, 0, 8388608, 1048576, ROM_BYTE16, 0},
    {"224-c4.c4", 0xb5532e53, 1048576, 0, 8388609, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_twinspri[] = {
    {"cslot1:maincpu", 2097152, 0, chips_twinspri_cslot1_maincpu, N(chips_twinspri_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_twinspri_cslot1_fixed, N(chips_twinspri_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_twinspri_cslot1_audiocpu, N(chips_twinspri_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 6291456, 0, chips_twinspri_cslot1_ymsnd_adpcma, N(chips_twinspri_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 10485760, 0, chips_twinspri_cslot1_sprites, N(chips_twinspri_cslot1_sprites)},
};
static const RomLoad chips_zintrckb_cslot1_maincpu[] = {
    {"zin-p1.bin", 0x06c8fca7, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_zintrckb_cslot1_fixed[] = {
    {"zin-s1.bin", 0xa7ab0e81, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_zintrckb_cslot1_audiocpu[] = {
    {"zin-m1.bin", 0xfd9627ca, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"zin-m1.bin", 0xfd9627ca, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_zintrckb_cslot1_ymsnd_adpcma[] = {
    {"zin-v1.bin", 0xc09f74f1, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_zintrckb_cslot1_sprites[] = {
    {"zin-c1.bin", 0x76aee189, 2097152, 0, 0, 2097152, ROM_BYTE16, 0},
    {"zin-c2.bin", 0x844ed4b3, 2097152, 0, 1, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_zintrckb[] = {
    {"cslot1:maincpu", 1048576, 0, chips_zintrckb_cslot1_maincpu, N(chips_zintrckb_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_zintrckb_cslot1_fixed, N(chips_zintrckb_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_zintrckb_cslot1_audiocpu, N(chips_zintrckb_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_zintrckb_cslot1_ymsnd_adpcma, N(chips_zintrckb_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 4194304, 0, chips_zintrckb_cslot1_sprites, N(chips_zintrckb_cslot1_sprites)},
};
static const RomLoad chips_crswd2bl_cslot1_maincpu[] = {
    {"054-p1.p1", 0x64836147, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"054-p1.p1", 0x64836147, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_crswd2bl_cslot1_fixed[] = {
    {"054-s1.s1", 0x22e02ddd, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_crswd2bl_cslot1_audiocpu[] = {
    {"054-m1.m1", 0x63e28343, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"054-m1.m1", 0x63e28343, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_crswd2bl_cslot1_ymsnd_adpcma[] = {
    {"054-v1.v1", 0x22d4b93b, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_crswd2bl_cslot1_sprites[] = {
    {"054-c1.c1", 0x8221b712, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"054-c2.c2", 0xd6c6183d, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
};
static const RomRegion regions_crswd2bl[] = {
    {"cslot1:maincpu", 2097152, 0, chips_crswd2bl_cslot1_maincpu, N(chips_crswd2bl_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_crswd2bl_cslot1_fixed, N(chips_crswd2bl_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_crswd2bl_cslot1_audiocpu, N(chips_crswd2bl_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_crswd2bl_cslot1_ymsnd_adpcma, N(chips_crswd2bl_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 8388608, 0, chips_crswd2bl_cslot1_sprites, N(chips_crswd2bl_cslot1_sprites)},
};
static const RomLoad chips_viewpoin_cslot1_maincpu[] = {
    {"051-p1.p1", 0x17aa899d, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_viewpoin_cslot1_fixed[] = {
    {"051-s1.s1", 0x9fea5758, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_viewpoin_cslot1_audiocpu[] = {
    {"051-m1.m1", 0x8e69f29a, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"051-m1.m1", 0x8e69f29a, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_viewpoin_cslot1_ymsnd_adpcma[] = {
    {"051-v2.v1", 0x019978b6, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"051-v4.v2", 0x5758f38c, 2097152, 0, 2097152, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_viewpoin_cslot1_sprites[] = {
    {"051-c1.c1", 0xd624c132, 2097152, 0, 0, 1048576, ROM_BYTE16, 0},
    {"051-c1.c1", 0xd624c132, 2097152, 1048576, 4194304, 1048576, ROM_BYTE16, 0},
    {"051-c2.c2", 0x40d69f1e, 2097152, 0, 1, 1048576, ROM_BYTE16, 0},
    {"051-c2.c2", 0x40d69f1e, 2097152, 1048576, 4194305, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_viewpoin[] = {
    {"cslot1:maincpu", 1048576, 0, chips_viewpoin_cslot1_maincpu, N(chips_viewpoin_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_viewpoin_cslot1_fixed, N(chips_viewpoin_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_viewpoin_cslot1_audiocpu, N(chips_viewpoin_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 4194304, 0, chips_viewpoin_cslot1_ymsnd_adpcma, N(chips_viewpoin_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 6291456, 0, chips_viewpoin_cslot1_sprites, N(chips_viewpoin_cslot1_sprites)},
};
static const RomLoad chips_viewpoinp_cslot1_maincpu[] = {
    {"p1", 0x0adb5eee, 524288, 0, 1, 524288, ROM_BYTE16, 0},
    {"p2", 0x31129194, 524288, 0, 0, 524288, ROM_BYTE16, 0},
};
static const RomLoad chips_viewpoinp_cslot1_fixed[] = {
    {"s1", 0x9fea5758, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_viewpoinp_cslot1_audiocpu[] = {
    {"m1", 0x8e69f29a, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"m1", 0x8e69f29a, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_viewpoinp_cslot1_ymsnd_adpcma[] = {
    {"v1", 0x7e9af736, 1048576, 0, 0, 1048576, ROM_LINEAR, 0},
    {"v2", 0x503a9c51, 1048576, 0, 1048576, 1048576, ROM_LINEAR, 0},
    {"v3", 0xdfa8d079, 1048576, 0, 2097152, 1048576, ROM_LINEAR, 0},
    {"v4", 0x612b9292, 1048576, 0, 3145728, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_viewpoinp_cslot1_sprites[] = {
    {"c1", 0x97a3183b, 524288, 0, 0, 524288, ROM_BYTE32, 0},
    {"c2", 0xf637667a, 524288, 0, 2, 524288, ROM_BYTE32, 0},
    {"c3", 0xb017d2d1, 524288, 0, 1, 524288, ROM_BYTE32, 0},
    {"c4", 0x10f1624a, 524288, 0, 3, 524288, ROM_BYTE32, 0},
    {"c5", 0x714a8bc4, 524288, 0, 2097152, 524288, ROM_BYTE32, 0},
    {"c6", 0x5bc32495, 524288, 0, 2097154, 524288, ROM_BYTE32, 0},
    {"c7", 0x28a0a127, 524288, 0, 2097153, 524288, ROM_BYTE32, 0},
    {"c8", 0x439c9036, 524288, 0, 2097155, 524288, ROM_BYTE32, 0},
};
static const RomRegion regions_viewpoinp[] = {
    {"cslot1:maincpu", 1048576, 0, chips_viewpoinp_cslot1_maincpu, N(chips_viewpoinp_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_viewpoinp_cslot1_fixed, N(chips_viewpoinp_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_viewpoinp_cslot1_audiocpu, N(chips_viewpoinp_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 4194304, 0, chips_viewpoinp_cslot1_ymsnd_adpcma, N(chips_viewpoinp_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 4194304, 0, chips_viewpoinp_cslot1_sprites, N(chips_viewpoinp_cslot1_sprites)},
};
static const RomLoad chips_janshin_cslot1_maincpu[] = {
    {"048-p1.p1", 0xfa818cbb, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_janshin_cslot1_fixed[] = {
    {"048-s1.s1", 0x8285b25a, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_janshin_cslot1_audiocpu[] = {
    {"048-m1.m1", 0x310467c7, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"048-m1.m1", 0x310467c7, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_janshin_cslot1_ymsnd_adpcma[] = {
    {"048-v1.v1", 0xf1947d2b, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_janshin_cslot1_sprites[] = {
    {"048-c1.c1", 0x3fa890e9, 2097152, 0, 0, 2097152, ROM_BYTE16, 0},
    {"048-c2.c2", 0x59c48ad8, 2097152, 0, 1, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_janshin[] = {
    {"cslot1:maincpu", 1048576, 0, chips_janshin_cslot1_maincpu, N(chips_janshin_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_janshin_cslot1_fixed, N(chips_janshin_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_janshin_cslot1_audiocpu, N(chips_janshin_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_janshin_cslot1_ymsnd_adpcma, N(chips_janshin_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 4194304, 0, chips_janshin_cslot1_sprites, N(chips_janshin_cslot1_sprites)},
};
static const RomLoad chips_pulstar_cslot1_maincpu[] = {
    {"089-p1.p1", 0x5e5847a2, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"089-p2.sp2", 0x028b774c, 2097152, 0, 1048576, 2097152, ROM_SWAP16, 0},
};
static const RomLoad chips_pulstar_cslot1_fixed[] = {
    {"089-s1.s1", 0xc79fc2c8, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_pulstar_cslot1_audiocpu[] = {
    {"089-m1.m1", 0xff3df7c7, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"089-m1.m1", 0xff3df7c7, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_pulstar_cslot1_ymsnd_adpcma[] = {
    {"089-v1.v1", 0x6f726ecb, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"089-v2.v2", 0x9d2db551, 4194304, 0, 4194304, 4194304, ROM_LINEAR, 0},
};
static const RomLoad chips_pulstar_cslot1_sprites[] = {
    {"089-c1.c1", 0xf4e97332, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"089-c2.c2", 0x836d14da, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
    {"089-c3.c3", 0x913611c4, 4194304, 0, 8388608, 4194304, ROM_BYTE16, 0},
    {"089-c4.c4", 0x44cef0e3, 4194304, 0, 8388609, 4194304, ROM_BYTE16, 0},
    {"089-c5.c5", 0x89baa1d7, 4194304, 0, 16777216, 4194304, ROM_BYTE16, 0},
    {"089-c6.c6", 0xb2594d56, 4194304, 0, 16777217, 4194304, ROM_BYTE16, 0},
    {"089-c7.c7", 0x6a5618ca, 2097152, 0, 25165824, 2097152, ROM_BYTE16, 0},
    {"089-c8.c8", 0xa223572d, 2097152, 0, 25165825, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_pulstar[] = {
    {"cslot1:maincpu", 3145728, 0, chips_pulstar_cslot1_maincpu, N(chips_pulstar_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_pulstar_cslot1_fixed, N(chips_pulstar_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_pulstar_cslot1_audiocpu, N(chips_pulstar_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 8388608, 0, chips_pulstar_cslot1_ymsnd_adpcma, N(chips_pulstar_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 29360128, 0, chips_pulstar_cslot1_sprites, N(chips_pulstar_cslot1_sprites)},
};
static const RomLoad chips_blazstar_cslot1_maincpu[] = {
    {"239-p1.p1", 0x183682f8, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"239-p2.sp2", 0x9a9f4154, 2097152, 0, 1048576, 2097152, ROM_SWAP16, 0},
};
static const RomLoad chips_blazstar_cslot1_fixed[] = {
    {"239-s1.s1", 0xd56cb498, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_blazstar_cslot1_audiocpu[] = {
    {"239-m1.m1", 0xd31a3aea, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"239-m1.m1", 0xd31a3aea, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_blazstar_cslot1_ymsnd_adpcma[] = {
    {"239-v1.v1", 0x1b8d5bf7, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"239-v2.v2", 0x74cf0a70, 4194304, 0, 4194304, 4194304, ROM_LINEAR, 0},
};
static const RomLoad chips_blazstar_cslot1_sprites[] = {
    {"239-c1.c1", 0x84f6d584, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"239-c2.c2", 0x05a0cb22, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
    {"239-c3.c3", 0x5fb69c9e, 4194304, 0, 8388608, 4194304, ROM_BYTE16, 0},
    {"239-c4.c4", 0x0be028c4, 4194304, 0, 8388609, 4194304, ROM_BYTE16, 0},
    {"239-c5.c5", 0x74bae5f8, 4194304, 0, 16777216, 4194304, ROM_BYTE16, 0},
    {"239-c6.c6", 0x4e0700d2, 4194304, 0, 16777217, 4194304, ROM_BYTE16, 0},
    {"239-c7.c7", 0x010ff4fd, 4194304, 0, 25165824, 4194304, ROM_BYTE16, 0},
    {"239-c8.c8", 0xdb60460e, 4194304, 0, 25165825, 4194304, ROM_BYTE16, 0},
};
static const RomRegion regions_blazstar[] = {
    {"cslot1:maincpu", 3145728, 0, chips_blazstar_cslot1_maincpu, N(chips_blazstar_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_blazstar_cslot1_fixed, N(chips_blazstar_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_blazstar_cslot1_audiocpu, N(chips_blazstar_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 8388608, 0, chips_blazstar_cslot1_ymsnd_adpcma, N(chips_blazstar_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 33554432, 0, chips_blazstar_cslot1_sprites, N(chips_blazstar_cslot1_sprites)},
};
static const RomLoad chips_preisle2_cslot1_maincpu[] = {
    {"255-p1.p1", 0xdfa3c0f3, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"255-p2.sp2", 0x42050b80, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_preisle2_cslot1_audiocpu[] = {
    {"255-m1.m1", 0x8efd4014, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"255-m1.m1", 0x8efd4014, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_preisle2_cslot1_ymsnd_adpcma[] = {
    {"255-v1.v1", 0x5a14543d, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"255-v2.v2", 0x6610d91a, 2097152, 0, 4194304, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_preisle2_cslot1_sprites[] = {
    {"255-c1.c1", 0xea06000b, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"255-c2.c2", 0x04e67d79, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
    {"255-c3.c3", 0x60e31e08, 8388608, 0, 16777216, 8388608, ROM_BYTE16, 0},
    {"255-c4.c4", 0x40371d69, 8388608, 0, 16777217, 8388608, ROM_BYTE16, 0},
    {"255-c5.c5", 0x0b2e6adf, 8388608, 0, 33554432, 8388608, ROM_BYTE16, 0},
    {"255-c6.c6", 0xb001bdd3, 8388608, 0, 33554433, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_preisle2[] = {
    {"cslot1:maincpu", 5242880, 0, chips_preisle2_cslot1_maincpu, N(chips_preisle2_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 131072, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_preisle2_cslot1_audiocpu, N(chips_preisle2_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 6291456, 0, chips_preisle2_cslot1_ymsnd_adpcma, N(chips_preisle2_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 50331648, 0, chips_preisle2_cslot1_sprites, N(chips_preisle2_cslot1_sprites)},
};
static const RomLoad chips_spinmast_cslot1_maincpu[] = {
    {"062-p1.p1", 0x37aba1aa, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"062-p2.sp2", 0xf025ab77, 1048576, 0, 1048576, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_spinmast_cslot1_fixed[] = {
    {"062-s1.s1", 0x289e2bbe, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_spinmast_cslot1_audiocpu[] = {
    {"062-m1.m1", 0x76108b2f, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"062-m1.m1", 0x76108b2f, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_spinmast_cslot1_ymsnd_adpcma[] = {
    {"062-v1.v1", 0xcc281aef, 1048576, 0, 0, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_spinmast_cslot1_sprites[] = {
    {"062-c1.c1", 0xa9375aa2, 1048576, 0, 0, 1048576, ROM_BYTE16, 0},
    {"062-c2.c2", 0x0e73b758, 1048576, 0, 1, 1048576, ROM_BYTE16, 0},
    {"062-c3.c3", 0xdf51e465, 1048576, 0, 2097152, 1048576, ROM_BYTE16, 0},
    {"062-c4.c4", 0x38517e90, 1048576, 0, 2097153, 1048576, ROM_BYTE16, 0},
    {"062-c5.c5", 0x7babd692, 1048576, 0, 4194304, 1048576, ROM_BYTE16, 0},
    {"062-c6.c6", 0xcde5ade5, 1048576, 0, 4194305, 1048576, ROM_BYTE16, 0},
    {"062-c7.c7", 0xbb2fd7c0, 1048576, 0, 6291456, 1048576, ROM_BYTE16, 0},
    {"062-c8.c8", 0x8d7be933, 1048576, 0, 6291457, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_spinmast[] = {
    {"cslot1:maincpu", 2097152, 0, chips_spinmast_cslot1_maincpu, N(chips_spinmast_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_spinmast_cslot1_fixed, N(chips_spinmast_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_spinmast_cslot1_audiocpu, N(chips_spinmast_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 1048576, 0, chips_spinmast_cslot1_ymsnd_adpcma, N(chips_spinmast_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 8388608, 0, chips_spinmast_cslot1_sprites, N(chips_spinmast_cslot1_sprites)},
};
static const RomLoad chips_wjammers_cslot1_maincpu[] = {
    {"065-p1.p1", 0x6692c140, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_wjammers_cslot1_fixed[] = {
    {"065-s1.s1", 0x074b5723, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_wjammers_cslot1_audiocpu[] = {
    {"065-m1.m1", 0x52c23cfc, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"065-m1.m1", 0x52c23cfc, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_wjammers_cslot1_ymsnd_adpcma[] = {
    {"065-v1.v1", 0xce8b3698, 1048576, 0, 0, 1048576, ROM_LINEAR, 0},
    {"065-v2.v2", 0x659f9b96, 1048576, 0, 1048576, 1048576, ROM_LINEAR, 0},
    {"065-v3.v3", 0x39f73061, 1048576, 0, 2097152, 1048576, ROM_LINEAR, 0},
    {"065-v4.v4", 0x5dee7963, 1048576, 0, 3145728, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_wjammers_cslot1_sprites[] = {
    {"065-c1.c1", 0xc7650204, 1048576, 0, 0, 1048576, ROM_BYTE16, 0},
    {"065-c2.c2", 0xd9f3e71d, 1048576, 0, 1, 1048576, ROM_BYTE16, 0},
    {"065-c3.c3", 0x40986386, 1048576, 0, 2097152, 1048576, ROM_BYTE16, 0},
    {"065-c4.c4", 0x715e15ff, 1048576, 0, 2097153, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_wjammers[] = {
    {"cslot1:maincpu", 1048576, 0, chips_wjammers_cslot1_maincpu, N(chips_wjammers_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_wjammers_cslot1_fixed, N(chips_wjammers_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_wjammers_cslot1_audiocpu, N(chips_wjammers_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 4194304, 0, chips_wjammers_cslot1_ymsnd_adpcma, N(chips_wjammers_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 4194304, 0, chips_wjammers_cslot1_sprites, N(chips_wjammers_cslot1_sprites)},
};
static const RomLoad chips_karnovr_cslot1_maincpu[] = {
    {"066-p1.p1", 0x8c86fd22, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_karnovr_cslot1_fixed[] = {
    {"066-s1.s1", 0xbae5d5e5, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_karnovr_cslot1_audiocpu[] = {
    {"066-m1.m1", 0x030beae4, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"066-m1.m1", 0x030beae4, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_karnovr_cslot1_ymsnd_adpcma[] = {
    {"066-v1.v1", 0x0b7ea37a, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_karnovr_cslot1_sprites[] = {
    {"066-c1.c1", 0x09dfe061, 2097152, 0, 0, 2097152, ROM_BYTE16, 0},
    {"066-c2.c2", 0xe0f6682a, 2097152, 0, 1, 2097152, ROM_BYTE16, 0},
    {"066-c3.c3", 0xa673b4f7, 2097152, 0, 4194304, 2097152, ROM_BYTE16, 0},
    {"066-c4.c4", 0xcb3dc5f4, 2097152, 0, 4194305, 2097152, ROM_BYTE16, 0},
    {"066-c5.c5", 0x9a28785d, 2097152, 0, 8388608, 2097152, ROM_BYTE16, 0},
    {"066-c6.c6", 0xc15c01ed, 2097152, 0, 8388609, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_karnovr[] = {
    {"cslot1:maincpu", 1048576, 0, chips_karnovr_cslot1_maincpu, N(chips_karnovr_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_karnovr_cslot1_fixed, N(chips_karnovr_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_karnovr_cslot1_audiocpu, N(chips_karnovr_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_karnovr_cslot1_ymsnd_adpcma, N(chips_karnovr_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 12582912, 0, chips_karnovr_cslot1_sprites, N(chips_karnovr_cslot1_sprites)},
};
static const RomLoad chips_strhoop_cslot1_maincpu[] = {
    {"079-p1.p1", 0x5e78328e, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_strhoop_cslot1_fixed[] = {
    {"079-s1.s1", 0x3ac06665, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_strhoop_cslot1_audiocpu[] = {
    {"079-m1.m1", 0xbee3455a, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"079-m1.m1", 0xbee3455a, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_strhoop_cslot1_ymsnd_adpcma[] = {
    {"079-v1.v1", 0x718a2400, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"079-v2.v2", 0x720774eb, 1048576, 0, 2097152, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_strhoop_cslot1_sprites[] = {
    {"079-c1.c1", 0x0581c72a, 2097152, 0, 0, 2097152, ROM_BYTE16, 0},
    {"079-c2.c2", 0x5b9b8fb6, 2097152, 0, 1, 2097152, ROM_BYTE16, 0},
    {"079-c3.c3", 0xcd65bb62, 2097152, 0, 4194304, 2097152, ROM_BYTE16, 0},
    {"079-c4.c4", 0xa4c90213, 2097152, 0, 4194305, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_strhoop[] = {
    {"cslot1:maincpu", 1048576, 0, chips_strhoop_cslot1_maincpu, N(chips_strhoop_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_strhoop_cslot1_fixed, N(chips_strhoop_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_strhoop_cslot1_audiocpu, N(chips_strhoop_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 3145728, 0, chips_strhoop_cslot1_ymsnd_adpcma, N(chips_strhoop_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 8388608, 0, chips_strhoop_cslot1_sprites, N(chips_strhoop_cslot1_sprites)},
};
static const RomLoad chips_ghostlop_cslot1_maincpu[] = {
    {"proto_228-p1.p1", 0x6033172e, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_ghostlop_cslot1_fixed[] = {
    {"proto_228-s1.s1", 0x83c24e81, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_ghostlop_cslot1_audiocpu[] = {
    {"proto_228-m1.m1", 0xfd833b33, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"proto_228-m1.m1", 0xfd833b33, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_ghostlop_cslot1_ymsnd_adpcma[] = {
    {"proto_228-v1.v1", 0xc603fce6, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_ghostlop_cslot1_sprites[] = {
    {"proto_228-c1.c1", 0xbfc99efe, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"proto_228-c2.c2", 0x69788082, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
};
static const RomRegion regions_ghostlop[] = {
    {"cslot1:maincpu", 1048576, 0, chips_ghostlop_cslot1_maincpu, N(chips_ghostlop_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_ghostlop_cslot1_fixed, N(chips_ghostlop_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_ghostlop_cslot1_audiocpu, N(chips_ghostlop_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_ghostlop_cslot1_ymsnd_adpcma, N(chips_ghostlop_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 8388608, 0, chips_ghostlop_cslot1_sprites, N(chips_ghostlop_cslot1_sprites)},
};
static const RomLoad chips_magdrop2_cslot1_maincpu[] = {
    {"221-p1.p1", 0x7be82353, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_magdrop2_cslot1_fixed[] = {
    {"221-s1.s1", 0x2a4063a3, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_magdrop2_cslot1_audiocpu[] = {
    {"221-m1.m1", 0xbddae628, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"221-m1.m1", 0xbddae628, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_magdrop2_cslot1_ymsnd_adpcma[] = {
    {"221-v1.v1", 0x7e5e53e4, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_magdrop2_cslot1_sprites[] = {
    {"221-c1.c1", 0x1f862a14, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"221-c2.c2", 0x14b90536, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
};
static const RomRegion regions_magdrop2[] = {
    {"cslot1:maincpu", 1048576, 0, chips_magdrop2_cslot1_maincpu, N(chips_magdrop2_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_magdrop2_cslot1_fixed, N(chips_magdrop2_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_magdrop2_cslot1_audiocpu, N(chips_magdrop2_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_magdrop2_cslot1_ymsnd_adpcma, N(chips_magdrop2_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 8388608, 0, chips_magdrop2_cslot1_sprites, N(chips_magdrop2_cslot1_sprites)},
};
static const RomLoad chips_magdrop3_cslot1_maincpu[] = {
    {"233-p1.p1", 0x931e17fa, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_magdrop3_cslot1_fixed[] = {
    {"233-s1.s1", 0x7399e68a, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_magdrop3_cslot1_audiocpu[] = {
    {"233-m1.m1", 0x5beaf34e, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"233-m1.m1", 0x5beaf34e, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_magdrop3_cslot1_ymsnd_adpcma[] = {
    {"233-v1.v1", 0x58839298, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"233-v2.v2", 0xd5e30df4, 524288, 0, 4194304, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_magdrop3_cslot1_sprites[] = {
    {"233-c1.c1", 0x65e3f4c4, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"233-c2.c2", 0x35dea6c9, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
    {"233-c3.c3", 0x0ba2c502, 4194304, 0, 8388608, 4194304, ROM_BYTE16, 0},
    {"233-c4.c4", 0x70dbbd6d, 4194304, 0, 8388609, 4194304, ROM_BYTE16, 0},
};
static const RomRegion regions_magdrop3[] = {
    {"cslot1:maincpu", 1048576, 0, chips_magdrop3_cslot1_maincpu, N(chips_magdrop3_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_magdrop3_cslot1_fixed, N(chips_magdrop3_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_magdrop3_cslot1_audiocpu, N(chips_magdrop3_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 4718592, 0, chips_magdrop3_cslot1_ymsnd_adpcma, N(chips_magdrop3_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 16777216, 0, chips_magdrop3_cslot1_sprites, N(chips_magdrop3_cslot1_sprites)},
};
static const RomLoad chips_nitd_cslot1_maincpu[] = {
    {"260-p1.p1", 0x61361082, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_nitd_cslot1_audiocpu[] = {
    {"260-m1.m1", 0x6407c5e5, 524288, 0, 0, 524288, ROM_LINEAR, 0},
    {"260-m1.m1", 0x6407c5e5, 524288, 0, 65536, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_nitd_cslot1_ymsnd_adpcma[] = {
    {"260-v1.v1", 0x24b0480c, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
};
static const RomLoad chips_nitd_cslot1_sprites[] = {
    {"260-c1.c1", 0x147b0c7f, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"260-c2.c2", 0xd2b04b0d, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_nitd[] = {
    {"cslot1:maincpu", 1048576, 0, chips_nitd_cslot1_maincpu, N(chips_nitd_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 131072, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 0, chips_nitd_cslot1_audiocpu, N(chips_nitd_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 4194304, 0, chips_nitd_cslot1_ymsnd_adpcma, N(chips_nitd_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 16777216, 0, chips_nitd_cslot1_sprites, N(chips_nitd_cslot1_sprites)},
};
static const RomLoad chips_nitdbl_cslot1_maincpu[] = {
    {"nitd-p1.bin", 0x1a05bd1b, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_nitdbl_cslot1_fixed[] = {
    {"nitd-s1.bin", 0xdd3bf47c, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_nitdbl_cslot1_ymsnd_adpcma[] = {
    {"nitd-v1.bin", 0x79008868, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"nitd-v2.bin", 0x728558f9, 2097152, 0, 2097152, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_nitdbl_cslot1_sprites[] = {
    {"nitd-c1.bin", 0xb4353190, 2097152, 0, 0, 2097152, ROM_BYTE16, 0},
    {"nitd-c2.bin", 0x6e27511f, 2097152, 0, 1, 2097152, ROM_BYTE16, 0},
    {"nitd-c3.bin", 0x472cf075, 2097152, 0, 4194304, 2097152, ROM_BYTE16, 0},
    {"nitd-c4.bin", 0x4c3926e6, 2097152, 0, 4194305, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_nitdbl[] = {
    {"cslot1:maincpu", 1048576, 0, chips_nitdbl_cslot1_maincpu, N(chips_nitdbl_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_nitdbl_cslot1_fixed, N(chips_nitdbl_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 0, chips_nitd_cslot1_audiocpu, N(chips_nitd_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 4194304, 0, chips_nitdbl_cslot1_ymsnd_adpcma, N(chips_nitdbl_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 8388608, 0, chips_nitdbl_cslot1_sprites, N(chips_nitdbl_cslot1_sprites)},
};
static const RomLoad chips_gururin_cslot1_maincpu[] = {
    {"067-p1.p1", 0x4cea8a49, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_gururin_cslot1_fixed[] = {
    {"067-s1.s1", 0xb119e1eb, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_gururin_cslot1_audiocpu[] = {
    {"067-m1.m1", 0x9e3c6328, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"067-m1.m1", 0x9e3c6328, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_gururin_cslot1_ymsnd_adpcma[] = {
    {"067-v1.v1", 0xcf23afd0, 524288, 0, 0, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_gururin_cslot1_sprites[] = {
    {"067-c1.c1", 0x35866126, 2097152, 0, 0, 2097152, ROM_BYTE16, 0},
    {"067-c2.c2", 0x9db64084, 2097152, 0, 1, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_gururin[] = {
    {"cslot1:maincpu", 1048576, 0, chips_gururin_cslot1_maincpu, N(chips_gururin_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_gururin_cslot1_fixed, N(chips_gururin_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_gururin_cslot1_audiocpu, N(chips_gururin_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 524288, 0, chips_gururin_cslot1_ymsnd_adpcma, N(chips_gururin_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 4194304, 0, chips_gururin_cslot1_sprites, N(chips_gururin_cslot1_sprites)},
};
static const RomLoad chips_miexchng_cslot1_maincpu[] = {
    {"231-p1.p1", 0x61be1810, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_miexchng_cslot1_fixed[] = {
    {"231-s1.s1", 0xfe0c0c53, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_miexchng_cslot1_audiocpu[] = {
    {"231-m1.m1", 0xde41301b, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"231-m1.m1", 0xde41301b, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_miexchng_cslot1_ymsnd_adpcma[] = {
    {"231-v1.v1", 0x113fb898, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
};
static const RomLoad chips_miexchng_cslot1_sprites[] = {
    {"231-c1.c1", 0x6c403ba3, 2097152, 0, 0, 2097152, ROM_BYTE16, 0},
    {"231-c2.c2", 0x554bcd9b, 2097152, 0, 1, 2097152, ROM_BYTE16, 0},
    {"231-c3.c3", 0x4f6f7a63, 1048576, 0, 4194304, 1048576, ROM_BYTE16, 0},
    {"231-c4.c4", 0x2e35e71b, 1048576, 0, 4194305, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_miexchng[] = {
    {"cslot1:maincpu", 1048576, 0, chips_miexchng_cslot1_maincpu, N(chips_miexchng_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_miexchng_cslot1_fixed, N(chips_miexchng_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_miexchng_cslot1_audiocpu, N(chips_miexchng_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 4194304, 0, chips_miexchng_cslot1_ymsnd_adpcma, N(chips_miexchng_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 6291456, 0, chips_miexchng_cslot1_sprites, N(chips_miexchng_cslot1_sprites)},
};
static const RomLoad chips_dragonsh_cslot1_maincpu[] = {
    {"ep2.bin", 0xf25c71ad, 524288, 0, 0, 524288, ROM_BYTE16, 0},
    {"ep1.bin", 0xf353448c, 524288, 0, 1, 524288, ROM_BYTE16, 0},
};
static const RomLoad chips_dragonsh_cslot1_fixed[] = {
    {"s1.s1", 0x706477a7, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_dragonsh_cslot1_audiocpu[] = {
    {NULL, 24, 0, 0, 56, 1, ROM_FILL, 0},
    {NULL, 254, 0, 0, 57, 1, ROM_FILL, 0},
};
static const RomLoad chips_dragonsh_cslot1_ymsnd_adpcma[] = {
    {"sram.v1", 0x0, 2097152, 0, 0, 2097152, ROM_UNDUMPED, 0},
};
static const RomLoad chips_dragonsh_cslot1_sprites[] = {
    {"no3.bin", 0x81821826, 16777216, 0, 0, 16777216, ROM_BYTE16, 0},
    {"no4.bin", 0x3601d568, 16777216, 0, 1, 16777216, ROM_BYTE16, 0},
};
static const RomRegion regions_dragonsh[] = {
    {"cslot1:maincpu", 1048576, 0, chips_dragonsh_cslot1_maincpu, N(chips_dragonsh_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_dragonsh_cslot1_fixed, N(chips_dragonsh_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 255, chips_dragonsh_cslot1_audiocpu, N(chips_dragonsh_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_dragonsh_cslot1_ymsnd_adpcma, N(chips_dragonsh_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 33554432, 0, chips_dragonsh_cslot1_sprites, N(chips_dragonsh_cslot1_sprites)},
};
static const RomLoad chips_panicbom_cslot1_maincpu[] = {
    {"073-p1.p1", 0xadc356ad, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_panicbom_cslot1_fixed[] = {
    {"073-s1.s1", 0xb876de7e, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_panicbom_cslot1_audiocpu[] = {
    {"073-m1.m1", 0x3cdf5d88, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"073-m1.m1", 0x3cdf5d88, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_panicbom_cslot1_ymsnd_adpcma[] = {
    {"073-v1.v1", 0x7fc86d2f, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"073-v2.v2", 0x082adfc7, 1048576, 0, 2097152, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_panicbom_cslot1_sprites[] = {
    {"073-c1.c1", 0x8582e1b5, 1048576, 0, 0, 1048576, ROM_BYTE16, 0},
    {"073-c2.c2", 0xe15a093b, 1048576, 0, 1, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_panicbom[] = {
    {"cslot1:maincpu", 1048576, 0, chips_panicbom_cslot1_maincpu, N(chips_panicbom_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_panicbom_cslot1_fixed, N(chips_panicbom_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_panicbom_cslot1_audiocpu, N(chips_panicbom_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 3145728, 0, chips_panicbom_cslot1_ymsnd_adpcma, N(chips_panicbom_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 2097152, 0, chips_panicbom_cslot1_sprites, N(chips_panicbom_cslot1_sprites)},
};
static const RomLoad chips_kabukikl_cslot1_maincpu[] = {
    {"092-p1.p1", 0x28ec9b77, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"092-p1.p1", 0x28ec9b77, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_kabukikl_cslot1_fixed[] = {
    {"092-s1.s1", 0xa3d68ee2, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_kabukikl_cslot1_audiocpu[] = {
    {"092-m1.m1", 0x91957ef6, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"092-m1.m1", 0x91957ef6, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_kabukikl_cslot1_ymsnd_adpcma[] = {
    {"092-v1.v1", 0x69e90596, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"092-v2.v2", 0x7abdb75d, 2097152, 0, 2097152, 2097152, ROM_LINEAR, 0},
    {"092-v3.v3", 0xeccc98d3, 2097152, 0, 4194304, 2097152, ROM_LINEAR, 0},
    {"092-v4.v4", 0xa7c9c949, 1048576, 0, 6291456, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_kabukikl_cslot1_sprites[] = {
    {"092-c1.c1", 0x2a9fab01, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"092-c2.c2", 0x6d2bac02, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
    {"092-c3.c3", 0x5da735d6, 4194304, 0, 8388608, 4194304, ROM_BYTE16, 0},
    {"092-c4.c4", 0xde07f997, 4194304, 0, 8388609, 4194304, ROM_BYTE16, 0},
};
static const RomRegion regions_kabukikl[] = {
    {"cslot1:maincpu", 2097152, 0, chips_kabukikl_cslot1_maincpu, N(chips_kabukikl_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_kabukikl_cslot1_fixed, N(chips_kabukikl_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_kabukikl_cslot1_audiocpu, N(chips_kabukikl_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 7340032, 0, chips_kabukikl_cslot1_ymsnd_adpcma, N(chips_kabukikl_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 16777216, 0, chips_kabukikl_cslot1_sprites, N(chips_kabukikl_cslot1_sprites)},
};
static const RomLoad chips_neobombe_cslot1_maincpu[] = {
    {"093-p1.p1", 0xa1a71d0d, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_neobombe_cslot1_fixed[] = {
    {"093-s1.s1", 0x4b3fa119, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_neobombe_cslot1_audiocpu[] = {
    {"093-m1.m1", 0xe81e780b, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"093-m1.m1", 0xe81e780b, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_neobombe_cslot1_ymsnd_adpcma[] = {
    {"093-v1.v1", 0x02abd4b0, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"093-v2.v2", 0xa92b8b3d, 2097152, 0, 4194304, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_neobombe_cslot1_sprites[] = {
    {"093-c1.c1", 0xd1f328f8, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"093-c2.c2", 0x82c49540, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
    {"093-c3.c3", 0xe37578c5, 524288, 0, 8388608, 524288, ROM_BYTE16, 0},
    {"093-c4.c4", 0x59826783, 524288, 0, 8388609, 524288, ROM_BYTE16, 0},
};
static const RomRegion regions_neobombe[] = {
    {"cslot1:maincpu", 1048576, 0, chips_neobombe_cslot1_maincpu, N(chips_neobombe_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_neobombe_cslot1_fixed, N(chips_neobombe_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_neobombe_cslot1_audiocpu, N(chips_neobombe_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 6291456, 0, chips_neobombe_cslot1_ymsnd_adpcma, N(chips_neobombe_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 9437184, 0, chips_neobombe_cslot1_sprites, N(chips_neobombe_cslot1_sprites)},
};
static const RomLoad chips_minasan_cslot1_maincpu[] = {
    {"027-p1.p1", 0xc8381327, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_minasan_cslot1_fixed[] = {
    {"027-s1.s1", 0xe5824baa, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_minasan_cslot1_audiocpu[] = {
    {"027-m1.m1", 0xadd5a226, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"027-m1.m1", 0xadd5a226, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_minasan_cslot1_ymsnd_adpcma[] = {
    {"027-v11.v11", 0x59ad4459, 1048576, 0, 0, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_minasan_cslot1_ymsnd_adpcmb[] = {
    {"027-v21.v21", 0xdf5b4eeb, 1048576, 0, 0, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_minasan_cslot1_sprites[] = {
    {"027-c1.c1", 0xd0086f94, 1048576, 0, 0, 1048576, ROM_BYTE16, 0},
    {"027-c2.c2", 0xda61f5a6, 1048576, 0, 1, 1048576, ROM_BYTE16, 0},
    {"027-c3.c3", 0x08df1228, 1048576, 0, 2097152, 1048576, ROM_BYTE16, 0},
    {"027-c4.c4", 0x54e87696, 1048576, 0, 2097153, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_minasan[] = {
    {"cslot1:maincpu", 1048576, 0, chips_minasan_cslot1_maincpu, N(chips_minasan_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_minasan_cslot1_fixed, N(chips_minasan_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_minasan_cslot1_audiocpu, N(chips_minasan_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 1048576, 0, chips_minasan_cslot1_ymsnd_adpcma, N(chips_minasan_cslot1_ymsnd_adpcma)},
    {"cslot1:ymsnd:adpcmb", 1048576, 0, chips_minasan_cslot1_ymsnd_adpcmb, N(chips_minasan_cslot1_ymsnd_adpcmb)},
    {"cslot1:sprites", 4194304, 0, chips_minasan_cslot1_sprites, N(chips_minasan_cslot1_sprites)},
};
static const RomLoad chips_bakatono_cslot1_maincpu[] = {
    {"036-p1.p1", 0x1c66b6fa, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_bakatono_cslot1_fixed[] = {
    {"036-s1.s1", 0xf3ef4485, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_bakatono_cslot1_audiocpu[] = {
    {"036-m1.m1", 0xf1385b96, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"036-m1.m1", 0xf1385b96, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_bakatono_cslot1_ymsnd_adpcma[] = {
    {"036-v1.v1", 0x1c335dce, 1048576, 0, 0, 1048576, ROM_LINEAR, 0},
    {"036-v2.v2", 0xbbf79342, 1048576, 0, 1048576, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_bakatono_cslot1_sprites[] = {
    {"036-c1.c1", 0xfe7f1010, 1048576, 0, 0, 1048576, ROM_BYTE16, 0},
    {"036-c2.c2", 0xbbf003f5, 1048576, 0, 1, 1048576, ROM_BYTE16, 0},
    {"036-c3.c3", 0x9ac0708e, 1048576, 0, 2097152, 1048576, ROM_BYTE16, 0},
    {"036-c4.c4", 0xf2577d22, 1048576, 0, 2097153, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_bakatono[] = {
    {"cslot1:maincpu", 1048576, 0, chips_bakatono_cslot1_maincpu, N(chips_bakatono_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_bakatono_cslot1_fixed, N(chips_bakatono_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_bakatono_cslot1_audiocpu, N(chips_bakatono_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_bakatono_cslot1_ymsnd_adpcma, N(chips_bakatono_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 4194304, 0, chips_bakatono_cslot1_sprites, N(chips_bakatono_cslot1_sprites)},
};
static const RomLoad chips_turfmast_cslot1_maincpu[] = {
    {"200-p1.p1", 0x28c83048, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"200-p1.p1", 0x28c83048, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_turfmast_cslot1_fixed[] = {
    {"200-s1.s1", 0x9a5402b2, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_turfmast_cslot1_audiocpu[] = {
    {"200-m1.m1", 0x9994ac00, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"200-m1.m1", 0x9994ac00, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_turfmast_cslot1_ymsnd_adpcma[] = {
    {"200-v1.v1", 0x00fd48d2, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"200-v2.v2", 0x082acb31, 2097152, 0, 2097152, 2097152, ROM_LINEAR, 0},
    {"200-v3.v3", 0x7abca053, 2097152, 0, 4194304, 2097152, ROM_LINEAR, 0},
    {"200-v4.v4", 0x6c7b4902, 2097152, 0, 6291456, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_turfmast_cslot1_sprites[] = {
    {"200-c1.c1", 0x8e7bf41a, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"200-c2.c2", 0x5a65a8ce, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
};
static const RomRegion regions_turfmast[] = {
    {"cslot1:maincpu", 2097152, 0, chips_turfmast_cslot1_maincpu, N(chips_turfmast_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_turfmast_cslot1_fixed, N(chips_turfmast_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_turfmast_cslot1_audiocpu, N(chips_turfmast_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 8388608, 0, chips_turfmast_cslot1_ymsnd_adpcma, N(chips_turfmast_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 8388608, 0, chips_turfmast_cslot1_sprites, N(chips_turfmast_cslot1_sprites)},
};
static const RomLoad chips_mslug_cslot1_maincpu[] = {
    {"201-p1.p1", 0x08d8daa5, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"201-p1.p1", 0x08d8daa5, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_mslug_cslot1_fixed[] = {
    {"201-s1.s1", 0x2f55958d, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_mslug_cslot1_audiocpu[] = {
    {"201-m1.m1", 0xc28b3253, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"201-m1.m1", 0xc28b3253, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_mslug_cslot1_ymsnd_adpcma[] = {
    {"201-v1.v1", 0x23d22ed1, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"201-v2.v2", 0x472cf9db, 4194304, 0, 4194304, 4194304, ROM_LINEAR, 0},
};
static const RomLoad chips_mslug_cslot1_sprites[] = {
    {"201-c1.c1", 0x72813676, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"201-c2.c2", 0x96f62574, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
    {"201-c3.c3", 0x5121456a, 4194304, 0, 8388608, 4194304, ROM_BYTE16, 0},
    {"201-c4.c4", 0xf4ad59a3, 4194304, 0, 8388609, 4194304, ROM_BYTE16, 0},
};
static const RomRegion regions_mslug[] = {
    {"cslot1:maincpu", 2097152, 0, chips_mslug_cslot1_maincpu, N(chips_mslug_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_mslug_cslot1_fixed, N(chips_mslug_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_mslug_cslot1_audiocpu, N(chips_mslug_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 8388608, 0, chips_mslug_cslot1_ymsnd_adpcma, N(chips_mslug_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 16777216, 0, chips_mslug_cslot1_sprites, N(chips_mslug_cslot1_sprites)},
};
static const RomLoad chips_mvstemp_cslot1_maincpu[] = {
    {"mvs-ph", 0xc461c209, 65536, 0, 0, 65536, ROM_BYTE16, 0},
    {"mvs-pl", 0xf82c3595, 65536, 0, 1, 65536, ROM_BYTE16, 0},
};
static const RomLoad chips_mvstemp_cslot1_audiocpu[] = {
    {"s-800h", 0x307fffb2, 65536, 0, 0, 65536, ROM_LINEAR, 0},
    {"s-800h", 0x307fffb2, 65536, 0, 65536, 65536, ROM_LINEAR, 0},
};
static const RomLoad chips_mvstemp_cslot1_hd64180[] = {
    {"mvs64p", 0x42a1d73a, 65536, 0, 0, 65536, ROM_LINEAR, 0},
};
static const RomLoad chips_mvstemp_cslot1_pld[] = {
    {"ic6.bin", 0x7e3da063, 279, 0, 0, 279, ROM_LINEAR, 0},
    {"ic12.bin", 0xb4f3c5ae, 279, 0, 0, 279, ROM_LINEAR, 0},
};
static const RomRegion regions_mvstemp[] = {
    {"cslot1:maincpu", 2097152, 0, chips_mvstemp_cslot1_maincpu, N(chips_mvstemp_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, NULL, 0},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 131072, 0, chips_mvstemp_cslot1_audiocpu, N(chips_mvstemp_cslot1_audiocpu)},
    {"cslot1:hd64180", 2097152, 0, chips_mvstemp_cslot1_hd64180, N(chips_mvstemp_cslot1_hd64180)},
    {"cslot1:pld", 279, 0, chips_mvstemp_cslot1_pld, N(chips_mvstemp_cslot1_pld)},
    {"cslot1:ymsnd:adpcma", 8388608, 0, NULL, 0},
    {"cslot1:sprites", 16777216, 0, NULL, 0},
};
static const RomLoad chips_zedblade_cslot1_maincpu[] = {
    {"076-p1.p1", 0xd7c1effd, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_zedblade_cslot1_fixed[] = {
    {"076-s1.s1", 0xf4c25dd5, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_zedblade_cslot1_audiocpu[] = {
    {"076-m1.m1", 0x7b5f3d0a, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"076-m1.m1", 0x7b5f3d0a, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_zedblade_cslot1_ymsnd_adpcma[] = {
    {"076-v1.v1", 0x1a21d90c, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"076-v2.v2", 0xb61686c3, 2097152, 0, 2097152, 2097152, ROM_LINEAR, 0},
    {"076-v3.v3", 0xb90658fa, 1048576, 0, 4194304, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_zedblade_cslot1_sprites[] = {
    {"076-c1.c1", 0x4d9cb038, 2097152, 0, 0, 2097152, ROM_BYTE16, 0},
    {"076-c2.c2", 0x09233884, 2097152, 0, 1, 2097152, ROM_BYTE16, 0},
    {"076-c3.c3", 0xd06431e3, 2097152, 0, 4194304, 2097152, ROM_BYTE16, 0},
    {"076-c4.c4", 0x4b1c089b, 2097152, 0, 4194305, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_zedblade[] = {
    {"cslot1:maincpu", 1048576, 0, chips_zedblade_cslot1_maincpu, N(chips_zedblade_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_zedblade_cslot1_fixed, N(chips_zedblade_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_zedblade_cslot1_audiocpu, N(chips_zedblade_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 5242880, 0, chips_zedblade_cslot1_ymsnd_adpcma, N(chips_zedblade_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 8388608, 0, chips_zedblade_cslot1_sprites, N(chips_zedblade_cslot1_sprites)},
};
static const RomLoad chips_s1945p_cslot1_maincpu[] = {
    {"254-p1.p1", 0xff8efcff, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"254-p2.sp2", 0xefdfd4dd, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_s1945p_cslot1_audiocpu[] = {
    {"254-m1.m1", 0x994b4487, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"254-m1.m1", 0x994b4487, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_s1945p_cslot1_ymsnd_adpcma[] = {
    {"254-v1.v1", 0x844f58fb, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"254-v2.v2", 0xd9a248f0, 4194304, 0, 4194304, 4194304, ROM_LINEAR, 0},
    {"254-v3.v3", 0x0b0d2d33, 4194304, 0, 8388608, 4194304, ROM_LINEAR, 0},
    {"254-v4.v4", 0x6d13dc91, 4194304, 0, 12582912, 4194304, ROM_LINEAR, 0},
};
static const RomLoad chips_s1945p_cslot1_sprites[] = {
    {"254-c1.c1", 0xae6fc8ef, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"254-c2.c2", 0x436fa176, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
    {"254-c3.c3", 0xe53ff2dc, 8388608, 0, 16777216, 8388608, ROM_BYTE16, 0},
    {"254-c4.c4", 0x818672f0, 8388608, 0, 16777217, 8388608, ROM_BYTE16, 0},
    {"254-c5.c5", 0x4580eacd, 8388608, 0, 33554432, 8388608, ROM_BYTE16, 0},
    {"254-c6.c6", 0xe34970fc, 8388608, 0, 33554433, 8388608, ROM_BYTE16, 0},
    {"254-c7.c7", 0xf2323239, 8388608, 0, 50331648, 8388608, ROM_BYTE16, 0},
    {"254-c8.c8", 0x66848c7d, 8388608, 0, 50331649, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_s1945p[] = {
    {"cslot1:maincpu", 5242880, 0, chips_s1945p_cslot1_maincpu, N(chips_s1945p_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 131072, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_s1945p_cslot1_audiocpu, N(chips_s1945p_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_s1945p_cslot1_ymsnd_adpcma, N(chips_s1945p_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_s1945p_cslot1_sprites, N(chips_s1945p_cslot1_sprites)},
};
static const RomLoad chips_quizkof_cslot1_maincpu[] = {
    {"080-p1.p1", 0x4440315e, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_quizkof_cslot1_fixed[] = {
    {"080-s1.s1", 0xd7b86102, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_quizkof_cslot1_audiocpu[] = {
    {"080-m1.m1", 0xf5f44172, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"080-m1.m1", 0xf5f44172, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_quizkof_cslot1_ymsnd_adpcma[] = {
    {"080-v1.v1", 0x0be18f60, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"080-v2.v2", 0x4abde3ff, 2097152, 0, 2097152, 2097152, ROM_LINEAR, 0},
    {"080-v3.v3", 0xf02844e2, 2097152, 0, 4194304, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_quizkof_cslot1_sprites[] = {
    {"080-c1.c1", 0xea1d764a, 2097152, 0, 0, 2097152, ROM_BYTE16, 0},
    {"080-c2.c2", 0xd331d4a4, 2097152, 0, 1, 2097152, ROM_BYTE16, 0},
    {"080-c3.c3", 0xb4851bfe, 2097152, 0, 4194304, 2097152, ROM_BYTE16, 0},
    {"080-c4.c4", 0xca6f5460, 2097152, 0, 4194305, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_quizkof[] = {
    {"cslot1:maincpu", 1048576, 0, chips_quizkof_cslot1_maincpu, N(chips_quizkof_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_quizkof_cslot1_fixed, N(chips_quizkof_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_quizkof_cslot1_audiocpu, N(chips_quizkof_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 6291456, 0, chips_quizkof_cslot1_ymsnd_adpcma, N(chips_quizkof_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 8388608, 0, chips_quizkof_cslot1_sprites, N(chips_quizkof_cslot1_sprites)},
};
static const RomLoad chips_quizkofk_cslot1_maincpu[] = {
    {"vic-080-p1.p1", 0x2589488e, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_quizkofk_cslot1_fixed[] = {
    {"vic-080-s1.s1", 0xaf72c30f, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_quizkofk_cslot1_audiocpu[] = {
    {"vic-080-m1.m1", 0x4f157e9a, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"vic-080-m1.m1", 0x4f157e9a, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_quizkofk_cslot1_ymsnd_adpcma[] = {
    {"080-v1.v1", 0x0be18f60, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"vic-080-v2.v2", 0x719fee5b, 2097152, 0, 2097152, 2097152, ROM_LINEAR, 0},
    {"vic-080-v3.v3", 0x64b7efde, 2097152, 0, 4194304, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_quizkofk_cslot1_sprites[] = {
    {"vic-080-c1.c1", 0x94d90170, 2097152, 0, 0, 2097152, ROM_BYTE16, 0},
    {"vic-080-c2.c2", 0x297f25a1, 2097152, 0, 1, 2097152, ROM_BYTE16, 0},
    {"vic-080-c3.c3", 0xcf484c4f, 2097152, 0, 4194304, 2097152, ROM_BYTE16, 0},
    {"vic-080-c4.c4", 0x36e5d997, 2097152, 0, 4194305, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_quizkofk[] = {
    {"cslot1:maincpu", 1048576, 0, chips_quizkofk_cslot1_maincpu, N(chips_quizkofk_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_quizkofk_cslot1_fixed, N(chips_quizkofk_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_quizkofk_cslot1_audiocpu, N(chips_quizkofk_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 6291456, 0, chips_quizkofk_cslot1_ymsnd_adpcma, N(chips_quizkofk_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 8388608, 0, chips_quizkofk_cslot1_sprites, N(chips_quizkofk_cslot1_sprites)},
};
static const RomLoad chips_stakwin_cslot1_maincpu[] = {
    {"088-p1.p1", 0xbd5814f6, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"088-p1.p1", 0xbd5814f6, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_stakwin_cslot1_fixed[] = {
    {"088-s1.s1", 0x073cb208, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_stakwin_cslot1_audiocpu[] = {
    {"088-m1.m1", 0x2fe1f499, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"088-m1.m1", 0x2fe1f499, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_stakwin_cslot1_ymsnd_adpcma[] = {
    {"088-v1.v1", 0xb7785023, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_stakwin_cslot1_sprites[] = {
    {"088-c1.c1", 0x6e733421, 2097152, 0, 0, 2097152, ROM_BYTE16, 0},
    {"088-c2.c2", 0x4d865347, 2097152, 0, 1, 2097152, ROM_BYTE16, 0},
    {"088-c3.c3", 0x8fa5a9eb, 2097152, 0, 4194304, 2097152, ROM_BYTE16, 0},
    {"088-c4.c4", 0x4604f0dc, 2097152, 0, 4194305, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_stakwin[] = {
    {"cslot1:maincpu", 2097152, 0, chips_stakwin_cslot1_maincpu, N(chips_stakwin_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_stakwin_cslot1_fixed, N(chips_stakwin_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_stakwin_cslot1_audiocpu, N(chips_stakwin_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_stakwin_cslot1_ymsnd_adpcma, N(chips_stakwin_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 8388608, 0, chips_stakwin_cslot1_sprites, N(chips_stakwin_cslot1_sprites)},
};
static const RomLoad chips_stakwindev_cslot1_maincpu[] = {
    {"sp1.sp1", 0x96b58fa4, 524288, 0, 1, 524288, ROM_BYTE16, 0},
    {"sp2.sp2", 0x4e7202ee, 524288, 0, 0, 524288, ROM_BYTE16, 0},
};
static const RomLoad chips_stakwindev_cslot1_fixed[] = {
    {"s1.s1", 0x2193d089, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_stakwindev_cslot1_audiocpu[] = {
    {"m1.m1", 0xdaedbcd7, 524288, 0, 0, 524288, ROM_LINEAR, 0},
    {"m1.m1", 0xdaedbcd7, 524288, 0, 65536, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_stakwindev_cslot1_ymsnd_adpcma[] = {
    {"v1.v1", 0xac590b85, 524288, 0, 0, 524288, ROM_LINEAR, 0},
    {"v2.v2", 0x23ad8a91, 524288, 0, 524288, 524288, ROM_LINEAR, 0},
    {"v3.v3", 0xe2d216b6, 524288, 0, 1048576, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_stakwindev_cslot1_sprites[] = {
    {"c1.c1", 0xfb2f29d3, 524288, 0, 0, 524288, ROM_BYTE32, 0},
    {"c2.c2", 0x6108e6db, 524288, 0, 2, 524288, ROM_BYTE32, 0},
    {"c3.c3", 0x702a21b1, 524288, 0, 1, 524288, ROM_BYTE32, 0},
    {"c4.c4", 0x3223b05f, 524288, 0, 3, 524288, ROM_BYTE32, 0},
    {"c5.c5", 0x36b93e77, 524288, 0, 2097152, 524288, ROM_BYTE32, 0},
    {"c6.c6", 0xa7a104c8, 524288, 0, 2097154, 524288, ROM_BYTE32, 0},
    {"c7.c7", 0xf0d8b2ca, 524288, 0, 2097153, 524288, ROM_BYTE32, 0},
    {"c8.c8", 0x3bdd06eb, 524288, 0, 2097155, 524288, ROM_BYTE32, 0},
    {"c9.c9", 0x25621e44, 524288, 0, 4194304, 524288, ROM_BYTE32, 0},
    {"c10.c10", 0x17b2115e, 524288, 0, 4194306, 524288, ROM_BYTE32, 0},
    {"c11.c11", 0x7d3cd161, 524288, 0, 4194305, 524288, ROM_BYTE32, 0},
    {"c12.c12", 0xc6970ed6, 524288, 0, 4194307, 524288, ROM_BYTE32, 0},
};
static const RomRegion regions_stakwindev[] = {
    {"cslot1:maincpu", 2097152, 0, chips_stakwindev_cslot1_maincpu, N(chips_stakwindev_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_stakwindev_cslot1_fixed, N(chips_stakwindev_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 0, chips_stakwindev_cslot1_audiocpu, N(chips_stakwindev_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_stakwindev_cslot1_ymsnd_adpcma, N(chips_stakwindev_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 8388608, 0, chips_stakwindev_cslot1_sprites, N(chips_stakwindev_cslot1_sprites)},
};
static const RomLoad chips_ragnagrd_cslot1_maincpu[] = {
    {"218-p1.p1", 0xca372303, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"218-p1.p1", 0xca372303, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_ragnagrd_cslot1_fixed[] = {
    {"218-s1.s1", 0x7d402f9a, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_ragnagrd_cslot1_audiocpu[] = {
    {"218-m1.m1", 0x17028bcf, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"218-m1.m1", 0x17028bcf, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_ragnagrd_cslot1_ymsnd_adpcma[] = {
    {"218-v1.v1", 0x61eee7f4, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"218-v2.v2", 0x6104e20b, 4194304, 0, 4194304, 4194304, ROM_LINEAR, 0},
};
static const RomLoad chips_ragnagrd_cslot1_sprites[] = {
    {"218-c1.c1", 0xc31500a4, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"218-c2.c2", 0x98aba1f9, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
    {"218-c3.c3", 0x833c163a, 4194304, 0, 8388608, 4194304, ROM_BYTE16, 0},
    {"218-c4.c4", 0xc1a30f69, 4194304, 0, 8388609, 4194304, ROM_BYTE16, 0},
    {"218-c5.c5", 0x6b6de0ff, 4194304, 0, 16777216, 4194304, ROM_BYTE16, 0},
    {"218-c6.c6", 0x94beefcf, 4194304, 0, 16777217, 4194304, ROM_BYTE16, 0},
    {"218-c7.c7", 0xde6f9b28, 4194304, 0, 25165824, 4194304, ROM_BYTE16, 0},
    {"218-c8.c8", 0xd9b311f6, 4194304, 0, 25165825, 4194304, ROM_BYTE16, 0},
};
static const RomRegion regions_ragnagrd[] = {
    {"cslot1:maincpu", 2097152, 0, chips_ragnagrd_cslot1_maincpu, N(chips_ragnagrd_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_ragnagrd_cslot1_fixed, N(chips_ragnagrd_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_ragnagrd_cslot1_audiocpu, N(chips_ragnagrd_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 8388608, 0, chips_ragnagrd_cslot1_ymsnd_adpcma, N(chips_ragnagrd_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 33554432, 0, chips_ragnagrd_cslot1_sprites, N(chips_ragnagrd_cslot1_sprites)},
};
static const RomLoad chips_pgoal_cslot1_maincpu[] = {
    {"219-p1.p1", 0x6af0e574, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"219-p1.p1", 0x6af0e574, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_pgoal_cslot1_fixed[] = {
    {"219-s1.s1", 0x002f3c88, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_pgoal_cslot1_audiocpu[] = {
    {"219-m1.m1", 0x958efdc8, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"219-m1.m1", 0x958efdc8, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_pgoal_cslot1_ymsnd_adpcma[] = {
    {"219-v1.v1", 0xd0ae33d9, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
};
static const RomLoad chips_pgoal_cslot1_sprites[] = {
    {"219-c1.c1", 0x67fec4dc, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"219-c2.c2", 0x86ed01f2, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
    {"219-c3.c3", 0x5fdad0a5, 2097152, 0, 8388608, 2097152, ROM_BYTE16, 0},
    {"219-c4.c4", 0xf57b4a1c, 2097152, 0, 8388609, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_pgoal[] = {
    {"cslot1:maincpu", 2097152, 0, chips_pgoal_cslot1_maincpu, N(chips_pgoal_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_pgoal_cslot1_fixed, N(chips_pgoal_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_pgoal_cslot1_audiocpu, N(chips_pgoal_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 4194304, 0, chips_pgoal_cslot1_ymsnd_adpcma, N(chips_pgoal_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 12582912, 0, chips_pgoal_cslot1_sprites, N(chips_pgoal_cslot1_sprites)},
};
static const RomLoad chips_ironclad_cslot1_maincpu[] = {
    {"proto_220-p1.p1", 0x62a942c6, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"proto_220-p1.p1", 0x62a942c6, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_ironclad_cslot1_fixed[] = {
    {"proto_220-s1.s1", 0x372fe217, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_ironclad_cslot1_audiocpu[] = {
    {"proto_220-m1.m1", 0x3a08bb63, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"proto_220-m1.m1", 0x3a08bb63, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_ironclad_cslot1_ymsnd_adpcma[] = {
    {"proto_220-v1.v1", 0x8f30a215, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
};
static const RomLoad chips_ironclad_cslot1_sprites[] = {
    {"proto_220-c1.c1", 0x9aa2b7dc, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"proto_220-c2.c2", 0x8a2ad708, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
    {"proto_220-c3.c3", 0xd67fb15a, 4194304, 0, 8388608, 4194304, ROM_BYTE16, 0},
    {"proto_220-c4.c4", 0xe73ea38b, 4194304, 0, 8388609, 4194304, ROM_BYTE16, 0},
};
static const RomRegion regions_ironclad[] = {
    {"cslot1:maincpu", 2097152, 0, chips_ironclad_cslot1_maincpu, N(chips_ironclad_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_ironclad_cslot1_fixed, N(chips_ironclad_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_ironclad_cslot1_audiocpu, N(chips_ironclad_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 4194304, 0, chips_ironclad_cslot1_ymsnd_adpcma, N(chips_ironclad_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 16777216, 0, chips_ironclad_cslot1_sprites, N(chips_ironclad_cslot1_sprites)},
};
static const RomLoad chips_ironclado_cslot1_maincpu[] = {
    {"proto_220-p1o.p1", 0xce37e3a0, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"proto_220-p1o.p1", 0xce37e3a0, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomRegion regions_ironclado[] = {
    {"cslot1:maincpu", 2097152, 0, chips_ironclado_cslot1_maincpu, N(chips_ironclado_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_ironclad_cslot1_fixed, N(chips_ironclad_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_ironclad_cslot1_audiocpu, N(chips_ironclad_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 4194304, 0, chips_ironclad_cslot1_ymsnd_adpcma, N(chips_ironclad_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 16777216, 0, chips_ironclad_cslot1_sprites, N(chips_ironclad_cslot1_sprites)},
};
static const RomLoad chips_stakwin2_cslot1_maincpu[] = {
    {"227-p1.p1", 0xdaf101d2, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"227-p1.p1", 0xdaf101d2, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_stakwin2_cslot1_fixed[] = {
    {"227-s1.s1", 0x2a8c4462, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_stakwin2_cslot1_audiocpu[] = {
    {"227-m1.m1", 0xc8e5e0f9, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"227-m1.m1", 0xc8e5e0f9, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_stakwin2_cslot1_ymsnd_adpcma[] = {
    {"227-v1.v1", 0xb8f24181, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"227-v2.v2", 0xee39e260, 4194304, 0, 4194304, 4194304, ROM_LINEAR, 0},
};
static const RomLoad chips_stakwin2_cslot1_sprites[] = {
    {"227-c1.c1", 0x7d6c2af4, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"227-c2.c2", 0x7e402d39, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
    {"227-c3.c3", 0x93dfd660, 2097152, 0, 8388608, 2097152, ROM_BYTE16, 0},
    {"227-c4.c4", 0x7efea43a, 2097152, 0, 8388609, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_stakwin2[] = {
    {"cslot1:maincpu", 2097152, 0, chips_stakwin2_cslot1_maincpu, N(chips_stakwin2_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_stakwin2_cslot1_fixed, N(chips_stakwin2_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_stakwin2_cslot1_audiocpu, N(chips_stakwin2_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 8388608, 0, chips_stakwin2_cslot1_ymsnd_adpcma, N(chips_stakwin2_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 12582912, 0, chips_stakwin2_cslot1_sprites, N(chips_stakwin2_cslot1_sprites)},
};
static const RomLoad chips_shocktro_cslot1_maincpu[] = {
    {"238-pg1.p1", 0xefedf8dc, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"238-p2.sp2", 0x5b4a09c5, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_shocktro_cslot1_fixed[] = {
    {"238-s1.s1", 0x1f95cedb, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_shocktro_cslot1_audiocpu[] = {
    {"238-m1.m1", 0x075b9518, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"238-m1.m1", 0x075b9518, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_shocktro_cslot1_ymsnd_adpcma[] = {
    {"238-v1.v1", 0x260c0bef, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"238-v2.v2", 0x4ad7d59e, 2097152, 0, 4194304, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_shocktro_cslot1_sprites[] = {
    {"238-c1.c1", 0x90c6a181, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"238-c2.c2", 0x888720f0, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
    {"238-c3.c3", 0x2c393aa3, 4194304, 0, 8388608, 4194304, ROM_BYTE16, 0},
    {"238-c4.c4", 0xb9e909eb, 4194304, 0, 8388609, 4194304, ROM_BYTE16, 0},
    {"238-c5.c5", 0xc22c68eb, 4194304, 0, 16777216, 4194304, ROM_BYTE16, 0},
    {"238-c6.c6", 0x119323cd, 4194304, 0, 16777217, 4194304, ROM_BYTE16, 0},
    {"238-c7.c7", 0xa72ce7ed, 4194304, 0, 25165824, 4194304, ROM_BYTE16, 0},
    {"238-c8.c8", 0x1c7c2efb, 4194304, 0, 25165825, 4194304, ROM_BYTE16, 0},
};
static const RomRegion regions_shocktro[] = {
    {"cslot1:maincpu", 5242880, 0, chips_shocktro_cslot1_maincpu, N(chips_shocktro_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_shocktro_cslot1_fixed, N(chips_shocktro_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_shocktro_cslot1_audiocpu, N(chips_shocktro_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 6291456, 0, chips_shocktro_cslot1_ymsnd_adpcma, N(chips_shocktro_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 33554432, 0, chips_shocktro_cslot1_sprites, N(chips_shocktro_cslot1_sprites)},
};
static const RomLoad chips_shocktroa_cslot1_maincpu[] = {
    {"238-p1.p1", 0x5677456f, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"238-p2.sp2", 0x5b4a09c5, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomRegion regions_shocktroa[] = {
    {"cslot1:maincpu", 5242880, 0, chips_shocktroa_cslot1_maincpu, N(chips_shocktroa_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_shocktro_cslot1_fixed, N(chips_shocktro_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_shocktro_cslot1_audiocpu, N(chips_shocktro_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 6291456, 0, chips_shocktro_cslot1_ymsnd_adpcma, N(chips_shocktro_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 33554432, 0, chips_shocktro_cslot1_sprites, N(chips_shocktro_cslot1_sprites)},
};
static const RomLoad chips_shocktr2_cslot1_maincpu[] = {
    {"246-p1.p1", 0x6d4b7781, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"246-p2.sp2", 0x72ea04c3, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_shocktr2_cslot1_fixed[] = {
    {"246-s1.s1", 0x2a360637, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_shocktr2_cslot1_audiocpu[] = {
    {"246-m1.m1", 0xd0604ad1, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"246-m1.m1", 0xd0604ad1, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_shocktr2_cslot1_ymsnd_adpcma[] = {
    {"246-v1.v1", 0x16986fc6, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"246-v2.v2", 0xada41e83, 4194304, 0, 4194304, 4194304, ROM_LINEAR, 0},
    {"246-v3.v3", 0xa05ba5db, 2097152, 0, 8388608, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_shocktr2_cslot1_sprites[] = {
    {"246-c1.c1", 0x47ac9ec5, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"246-c2.c2", 0x7bcab64f, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
    {"246-c3.c3", 0xdb2f73e8, 8388608, 0, 16777216, 8388608, ROM_BYTE16, 0},
    {"246-c4.c4", 0x5503854e, 8388608, 0, 16777217, 8388608, ROM_BYTE16, 0},
    {"246-c5.c5", 0x055b3701, 8388608, 0, 33554432, 8388608, ROM_BYTE16, 0},
    {"246-c6.c6", 0x7e2caae1, 8388608, 0, 33554433, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_shocktr2[] = {
    {"cslot1:maincpu", 5242880, 0, chips_shocktr2_cslot1_maincpu, N(chips_shocktr2_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_shocktr2_cslot1_fixed, N(chips_shocktr2_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_shocktr2_cslot1_audiocpu, N(chips_shocktr2_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_shocktr2_cslot1_ymsnd_adpcma, N(chips_shocktr2_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 50331648, 0, chips_shocktr2_cslot1_sprites, N(chips_shocktr2_cslot1_sprites)},
};
static const RomLoad chips_lans2004_cslot1_maincpu[] = {
    {"lnsq-p1.bin", 0xb40a879a, 2097152, 0, 0, 2097152, ROM_SWAP16, 0},
    {"lnsq-p21.bin", 0xecdb2d42, 2097152, 0, 2097152, 2097152, ROM_SWAP16, 0},
    {"lnsq-p22.bin", 0xfac5e2e7, 2097152, 0, 4194304, 2097152, ROM_SWAP16, 0},
};
static const RomLoad chips_lans2004_cslot1_fixed[] = {
    {"lnsq-s1.bin", 0x39e82897, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_lans2004_cslot1_audiocpu[] = {
    {"246-m1.bin", 0xd0604ad1, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"246-m1.bin", 0xd0604ad1, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_lans2004_cslot1_ymsnd_adpcma[] = {
    {"lnsq-v1.bin", 0x4408ebc3, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"lnsq-v2.bin", 0x3d953975, 4194304, 0, 4194304, 4194304, ROM_LINEAR, 0},
    {"lnsq-v3.bin", 0x437d1d8e, 2097152, 0, 8388608, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_lans2004_cslot1_sprites[] = {
    {"lnsq-c1.bin", 0xb83de59f, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"lnsq-c2.bin", 0xe08969fd, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
    {"lnsq-c3.bin", 0x013f2cda, 8388608, 0, 16777216, 8388608, ROM_BYTE16, 0},
    {"lnsq-c4.bin", 0xd8c3a758, 8388608, 0, 16777217, 8388608, ROM_BYTE16, 0},
    {"lnsq-c5.bin", 0x75500b82, 8388608, 0, 33554432, 8388608, ROM_BYTE16, 0},
    {"lnsq-c6.bin", 0x670ac13b, 8388608, 0, 33554433, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_lans2004[] = {
    {"cslot1:maincpu", 6291456, 0, chips_lans2004_cslot1_maincpu, N(chips_lans2004_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_lans2004_cslot1_fixed, N(chips_lans2004_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_lans2004_cslot1_audiocpu, N(chips_lans2004_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 10485760, 0, chips_lans2004_cslot1_ymsnd_adpcma, N(chips_lans2004_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 50331648, 0, chips_lans2004_cslot1_sprites, N(chips_lans2004_cslot1_sprites)},
};
static const RomLoad chips_galaxyfg_cslot1_maincpu[] = {
    {"078-p1.p1", 0x45906309, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"078-p1.p1", 0x45906309, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_galaxyfg_cslot1_fixed[] = {
    {"078-s1.s1", 0x72f8923e, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_galaxyfg_cslot1_audiocpu[] = {
    {"078-m1.m1", 0x8e9e3b10, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"078-m1.m1", 0x8e9e3b10, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_galaxyfg_cslot1_ymsnd_adpcma[] = {
    {"078-v1.v1", 0xe3b735ac, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"078-v2.v2", 0x6a8e78c2, 2097152, 0, 2097152, 2097152, ROM_LINEAR, 0},
    {"078-v3.v3", 0x70bca656, 1048576, 0, 4194304, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_galaxyfg_cslot1_sprites[] = {
    {"078-c1.c1", 0xc890c7c0, 2097152, 0, 0, 2097152, ROM_BYTE16, 0},
    {"078-c2.c2", 0xb6d25419, 2097152, 0, 1, 2097152, ROM_BYTE16, 0},
    {"078-c3.c3", 0x9d87e761, 2097152, 0, 4194304, 2097152, ROM_BYTE16, 0},
    {"078-c4.c4", 0x765d7cb8, 2097152, 0, 4194305, 2097152, ROM_BYTE16, 0},
    {"078-c5.c5", 0xe6b77e6a, 2097152, 0, 8388608, 2097152, ROM_BYTE16, 0},
    {"078-c6.c6", 0xd779a181, 2097152, 0, 8388609, 2097152, ROM_BYTE16, 0},
    {"078-c7.c7", 0x4f27d580, 1048576, 0, 12582912, 1048576, ROM_BYTE16, 0},
    {"078-c8.c8", 0x0a7cc0d8, 1048576, 0, 12582913, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_galaxyfg[] = {
    {"cslot1:maincpu", 2097152, 0, chips_galaxyfg_cslot1_maincpu, N(chips_galaxyfg_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_galaxyfg_cslot1_fixed, N(chips_galaxyfg_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_galaxyfg_cslot1_audiocpu, N(chips_galaxyfg_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 5242880, 0, chips_galaxyfg_cslot1_ymsnd_adpcma, N(chips_galaxyfg_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 14680064, 0, chips_galaxyfg_cslot1_sprites, N(chips_galaxyfg_cslot1_sprites)},
};
static const RomLoad chips_wakuwak7_cslot1_maincpu[] = {
    {"225-p1.p1", 0xb14da766, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"225-p2.sp2", 0xfe190665, 2097152, 0, 1048576, 2097152, ROM_SWAP16, 0},
};
static const RomLoad chips_wakuwak7_cslot1_fixed[] = {
    {"225-s1.s1", 0x71c4b4b5, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_wakuwak7_cslot1_audiocpu[] = {
    {"225-m1.m1", 0x0634bba6, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"225-m1.m1", 0x0634bba6, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_wakuwak7_cslot1_ymsnd_adpcma[] = {
    {"225-v1.v1", 0x6195c6b4, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"225-v2.v2", 0x6159c5fe, 4194304, 0, 4194304, 4194304, ROM_LINEAR, 0},
};
static const RomLoad chips_wakuwak7_cslot1_sprites[] = {
    {"225-c1.c1", 0xee4fea54, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"225-c2.c2", 0x0c549e2d, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
    {"225-c3.c3", 0xaf0897c0, 4194304, 0, 8388608, 4194304, ROM_BYTE16, 0},
    {"225-c4.c4", 0x4c66527a, 4194304, 0, 8388609, 4194304, ROM_BYTE16, 0},
    {"225-c5.c5", 0x8ecea2b5, 4194304, 0, 16777216, 4194304, ROM_BYTE16, 0},
    {"225-c6.c6", 0x0eb11a6d, 4194304, 0, 16777217, 4194304, ROM_BYTE16, 0},
};
static const RomRegion regions_wakuwak7[] = {
    {"cslot1:maincpu", 3145728, 0, chips_wakuwak7_cslot1_maincpu, N(chips_wakuwak7_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_wakuwak7_cslot1_fixed, N(chips_wakuwak7_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_wakuwak7_cslot1_audiocpu, N(chips_wakuwak7_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 8388608, 0, chips_wakuwak7_cslot1_ymsnd_adpcma, N(chips_wakuwak7_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 25165824, 0, chips_wakuwak7_cslot1_sprites, N(chips_wakuwak7_cslot1_sprites)},
};
static const RomLoad chips_pbobblen_cslot1_maincpu[] = {
    {"d96-07.ep1", 0x6102ca14, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_pbobblen_cslot1_fixed[] = {
    {"d96-04.s1", 0x9caae538, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_pbobblen_cslot1_audiocpu[] = {
    {"d96-06.m1", 0xf424368a, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"d96-06.m1", 0xf424368a, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_pbobblen_cslot1_ymsnd_adpcma[] = {
    {"068-v1.v1", 0x2ced86df, 1048576, 0, 0, 1048576, ROM_LINEAR, 0},
    {"068-v2.v2", 0x970851ab, 1048576, 0, 1048576, 1048576, ROM_LINEAR, 0},
    {"d96-01.v3", 0x0840cbc4, 1048576, 0, 2097152, 1048576, ROM_LINEAR, 0},
    {"d96-05.v4", 0x0a548948, 524288, 0, 3145728, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_pbobblen_cslot1_sprites[] = {
    {"068-c1.c1", 0x7f250f76, 1048576, 0, 0, 1048576, ROM_BYTE16, 0},
    {"068-c2.c2", 0x20912873, 1048576, 0, 1, 1048576, ROM_BYTE16, 0},
    {"068-c3.c3", 0x4b641ba1, 1048576, 0, 2097152, 1048576, ROM_BYTE16, 0},
    {"068-c4.c4", 0x35072596, 1048576, 0, 2097153, 1048576, ROM_BYTE16, 0},
    {"d96-02.c5", 0xe89ad494, 524288, 0, 4194304, 524288, ROM_BYTE16, 0},
    {"d96-03.c6", 0x4b42d7eb, 524288, 0, 4194305, 524288, ROM_BYTE16, 0},
};
static const RomRegion regions_pbobblen[] = {
    {"cslot1:maincpu", 1048576, 0, chips_pbobblen_cslot1_maincpu, N(chips_pbobblen_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_pbobblen_cslot1_fixed, N(chips_pbobblen_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_pbobblen_cslot1_audiocpu, N(chips_pbobblen_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 3670016, 0, chips_pbobblen_cslot1_ymsnd_adpcma, N(chips_pbobblen_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 5242880, 0, chips_pbobblen_cslot1_sprites, N(chips_pbobblen_cslot1_sprites)},
};
static const RomLoad chips_pbobblenb_cslot1_maincpu[] = {
    {"u7", 0xac1e9ef3, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_pbobblenb_cslot1_fixed[] = {
    {"us1", 0x9caae538, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_pbobblenb_cslot1_audiocpu[] = {
    {"um1", 0xf424368a, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"um1", 0xf424368a, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_pbobblenb_cslot1_ymsnd_adpcma[] = {
    {"u8", 0x0840cbc4, 1048576, 0, 2097152, 1048576, ROM_LINEAR, 0},
    {"u9", 0x0a548948, 524288, 0, 3145728, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_pbobblenb_cslot1_sprites[] = {
    {"uc5", 0xe89ad494, 524288, 0, 0, 524288, ROM_BYTE16, 0},
    {"uc6", 0x4b42d7eb, 524288, 0, 1, 524288, ROM_BYTE16, 0},
};
static const RomRegion regions_pbobblenb[] = {
    {"cslot1:maincpu", 1048576, 0, chips_pbobblenb_cslot1_maincpu, N(chips_pbobblenb_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_pbobblenb_cslot1_fixed, N(chips_pbobblenb_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_pbobblenb_cslot1_audiocpu, N(chips_pbobblenb_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 3670016, 0, chips_pbobblenb_cslot1_ymsnd_adpcma, N(chips_pbobblenb_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 1048576, 0, chips_pbobblenb_cslot1_sprites, N(chips_pbobblenb_cslot1_sprites)},
};
static const RomLoad chips_pbobbl2n_cslot1_maincpu[] = {
    {"248-p1.p1", 0x9d6c0754, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_pbobbl2n_cslot1_fixed[] = {
    {"248-s1.s1", 0x0a3fee41, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_pbobbl2n_cslot1_audiocpu[] = {
    {"248-m1.m1", 0x883097a9, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"248-m1.m1", 0x883097a9, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_pbobbl2n_cslot1_ymsnd_adpcma[] = {
    {"248-v1.v1", 0x57fde1fa, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"248-v2.v2", 0x4b966ef3, 4194304, 0, 4194304, 4194304, ROM_LINEAR, 0},
};
static const RomLoad chips_pbobbl2n_cslot1_sprites[] = {
    {"248-c1.c1", 0xd9115327, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"248-c2.c2", 0x77f9fdac, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
    {"248-c3.c3", 0x8890bf7c, 1048576, 0, 8388608, 1048576, ROM_BYTE16, 0},
    {"248-c4.c4", 0x8efead3f, 1048576, 0, 8388609, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_pbobbl2n[] = {
    {"cslot1:maincpu", 1048576, 0, chips_pbobbl2n_cslot1_maincpu, N(chips_pbobbl2n_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_pbobbl2n_cslot1_fixed, N(chips_pbobbl2n_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_pbobbl2n_cslot1_audiocpu, N(chips_pbobbl2n_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 8388608, 0, chips_pbobbl2n_cslot1_ymsnd_adpcma, N(chips_pbobbl2n_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 10485760, 0, chips_pbobbl2n_cslot1_sprites, N(chips_pbobbl2n_cslot1_sprites)},
};
static const RomLoad chips_pnyaa_cslot1_maincpu[] = {
    {"pn202.p1", 0xbf34e71c, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_pnyaa_cslot1_audiocrypt[] = {
    {"m1.m1", 0xc7853ccd, 524288, 0, 0, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_pnyaa_cslot1_ymsnd_adpcma[] = {
    {"267-v1.v1", 0xe2e8e917, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
};
static const RomLoad chips_pnyaa_cslot1_sprites[] = {
    {"267-c1.c1", 0x5eebee65, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"267-c2.c2", 0x2b67187b, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_pnyaa[] = {
    {"cslot1:maincpu", 1048576, 0, chips_pnyaa_cslot1_maincpu, N(chips_pnyaa_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 131072, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 255, NULL, 0},
    {"cslot1:audiocrypt", 524288, 0, chips_pnyaa_cslot1_audiocrypt, N(chips_pnyaa_cslot1_audiocrypt)},
    {"cslot1:ymsnd:adpcma", 4194304, 0, chips_pnyaa_cslot1_ymsnd_adpcma, N(chips_pnyaa_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 16777216, 0, chips_pnyaa_cslot1_sprites, N(chips_pnyaa_cslot1_sprites)},
};
static const RomLoad chips_pnyaaa_cslot1_maincpu[] = {
    {"267-p1.p1", 0x112fe2c0, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_pnyaaa_cslot1_audiocrypt[] = {
    {"267-m1.m1", 0xc7853ccd, 524288, 0, 0, 524288, ROM_LINEAR, 0},
};
static const RomRegion regions_pnyaaa[] = {
    {"cslot1:maincpu", 1048576, 0, chips_pnyaaa_cslot1_maincpu, N(chips_pnyaaa_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 131072, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 255, NULL, 0},
    {"cslot1:audiocrypt", 524288, 0, chips_pnyaaa_cslot1_audiocrypt, N(chips_pnyaaa_cslot1_audiocrypt)},
    {"cslot1:ymsnd:adpcma", 4194304, 0, chips_pnyaa_cslot1_ymsnd_adpcma, N(chips_pnyaa_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 16777216, 0, chips_pnyaa_cslot1_sprites, N(chips_pnyaa_cslot1_sprites)},
};
static const RomLoad chips_marukodq_cslot1_maincpu[] = {
    {"206-p1.p1", 0xc33ed21e, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_marukodq_cslot1_fixed[] = {
    {"206-s1.s1", 0xf0b68780, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_marukodq_cslot1_audiocpu[] = {
    {"206-m1.m1", 0x0e22902e, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"206-m1.m1", 0x0e22902e, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_marukodq_cslot1_ymsnd_adpcma[] = {
    {"206-v1.v1", 0x5385eca8, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"206-v2.v2", 0xf8c55404, 2097152, 0, 2097152, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_marukodq_cslot1_sprites[] = {
    {"206-c1.c1", 0x846e4e8e, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"206-c2.c2", 0x1cba876d, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
    {"206-c3.c3", 0x79aa2b48, 1048576, 0, 8388608, 1048576, ROM_BYTE16, 0},
    {"206-c4.c4", 0x55e1314d, 1048576, 0, 8388609, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_marukodq[] = {
    {"cslot1:maincpu", 1048576, 0, chips_marukodq_cslot1_maincpu, N(chips_marukodq_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_marukodq_cslot1_fixed, N(chips_marukodq_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_marukodq_cslot1_audiocpu, N(chips_marukodq_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 4194304, 0, chips_marukodq_cslot1_ymsnd_adpcma, N(chips_marukodq_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 10485760, 0, chips_marukodq_cslot1_sprites, N(chips_marukodq_cslot1_sprites)},
};
static const RomLoad chips_doubledr_cslot1_maincpu[] = {
    {"082-p1.p1", 0x34ab832a, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"082-p1.p1", 0x34ab832a, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_doubledr_cslot1_fixed[] = {
    {"082-s1.s1", 0xbef995c5, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_doubledr_cslot1_audiocpu[] = {
    {"082-m1.m1", 0x10b144de, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"082-m1.m1", 0x10b144de, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_doubledr_cslot1_ymsnd_adpcma[] = {
    {"082-v1.v1", 0xcc1128e4, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"082-v2.v2", 0xc3ff5554, 2097152, 0, 2097152, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_doubledr_cslot1_sprites[] = {
    {"082-c1.c1", 0xb478c725, 2097152, 0, 0, 2097152, ROM_BYTE16, 0},
    {"082-c2.c2", 0x2857da32, 2097152, 0, 1, 2097152, ROM_BYTE16, 0},
    {"082-c3.c3", 0x8b0d378e, 2097152, 0, 4194304, 2097152, ROM_BYTE16, 0},
    {"082-c4.c4", 0xc7d2f596, 2097152, 0, 4194305, 2097152, ROM_BYTE16, 0},
    {"082-c5.c5", 0xec87bff6, 2097152, 0, 8388608, 2097152, ROM_BYTE16, 0},
    {"082-c6.c6", 0x844a8a11, 2097152, 0, 8388609, 2097152, ROM_BYTE16, 0},
    {"082-c7.c7", 0x727c4d02, 1048576, 0, 12582912, 1048576, ROM_BYTE16, 0},
    {"082-c8.c8", 0x69a5fa37, 1048576, 0, 12582913, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_doubledr[] = {
    {"cslot1:maincpu", 2097152, 0, chips_doubledr_cslot1_maincpu, N(chips_doubledr_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_doubledr_cslot1_fixed, N(chips_doubledr_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_doubledr_cslot1_audiocpu, N(chips_doubledr_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 4194304, 0, chips_doubledr_cslot1_ymsnd_adpcma, N(chips_doubledr_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 14680064, 0, chips_doubledr_cslot1_sprites, N(chips_doubledr_cslot1_sprites)},
};
static const RomLoad chips_gowcaizr_cslot1_maincpu[] = {
    {"094-p1.p1", 0x33019545, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"094-p1.p1", 0x33019545, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_gowcaizr_cslot1_fixed[] = {
    {"094-s1.s1", 0x2f8748a2, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_gowcaizr_cslot1_audiocpu[] = {
    {"094-m1.m1", 0x78c851cb, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"094-m1.m1", 0x78c851cb, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_gowcaizr_cslot1_ymsnd_adpcma[] = {
    {"094-v1.v1", 0x6c31223c, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"094-v2.v2", 0x8edb776c, 2097152, 0, 2097152, 2097152, ROM_LINEAR, 0},
    {"094-v3.v3", 0xc63b9285, 1048576, 0, 4194304, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_gowcaizr_cslot1_sprites[] = {
    {"094-c1.c1", 0x042f6af5, 2097152, 0, 0, 2097152, ROM_BYTE16, 0},
    {"094-c2.c2", 0x0fbcd046, 2097152, 0, 1, 2097152, ROM_BYTE16, 0},
    {"094-c3.c3", 0x58bfbaa1, 2097152, 0, 4194304, 2097152, ROM_BYTE16, 0},
    {"094-c4.c4", 0x9451ee73, 2097152, 0, 4194305, 2097152, ROM_BYTE16, 0},
    {"094-c5.c5", 0xff9cf48c, 2097152, 0, 8388608, 2097152, ROM_BYTE16, 0},
    {"094-c6.c6", 0x31bbd918, 2097152, 0, 8388609, 2097152, ROM_BYTE16, 0},
    {"094-c7.c7", 0x2091ec04, 2097152, 0, 12582912, 2097152, ROM_BYTE16, 0},
    {"094-c8.c8", 0xd80dd241, 2097152, 0, 12582913, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_gowcaizr[] = {
    {"cslot1:maincpu", 2097152, 0, chips_gowcaizr_cslot1_maincpu, N(chips_gowcaizr_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_gowcaizr_cslot1_fixed, N(chips_gowcaizr_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_gowcaizr_cslot1_audiocpu, N(chips_gowcaizr_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 5242880, 0, chips_gowcaizr_cslot1_ymsnd_adpcma, N(chips_gowcaizr_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 16777216, 0, chips_gowcaizr_cslot1_sprites, N(chips_gowcaizr_cslot1_sprites)},
};
static const RomLoad chips_sdodgeb_cslot1_maincpu[] = {
    {"208-p1.p1", 0x127f3d32, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"208-p1.p1", 0x127f3d32, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_sdodgeb_cslot1_fixed[] = {
    {"208-s1.s1", 0x64abd6b3, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_sdodgeb_cslot1_audiocpu[] = {
    {"208-m1.m1", 0x0a5f3325, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"208-m1.m1", 0x0a5f3325, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_sdodgeb_cslot1_ymsnd_adpcma[] = {
    {"208-v1.v1", 0xe7899a24, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
};
static const RomLoad chips_sdodgeb_cslot1_sprites[] = {
    {"208-c1.c1", 0x93d8619b, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"208-c2.c2", 0x1c737bb6, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
    {"208-c3.c3", 0x14cb1703, 2097152, 0, 8388608, 2097152, ROM_BYTE16, 0},
    {"208-c4.c4", 0xc7165f19, 2097152, 0, 8388609, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_sdodgeb[] = {
    {"cslot1:maincpu", 2097152, 0, chips_sdodgeb_cslot1_maincpu, N(chips_sdodgeb_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_sdodgeb_cslot1_fixed, N(chips_sdodgeb_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_sdodgeb_cslot1_audiocpu, N(chips_sdodgeb_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 4194304, 0, chips_sdodgeb_cslot1_ymsnd_adpcma, N(chips_sdodgeb_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 12582912, 0, chips_sdodgeb_cslot1_sprites, N(chips_sdodgeb_cslot1_sprites)},
};
static const RomLoad chips_twsoc96_cslot1_maincpu[] = {
    {"086-p1.p1", 0x03e20ab6, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_twsoc96_cslot1_fixed[] = {
    {"086-s1.s1", 0x6f5e2b3a, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_twsoc96_cslot1_audiocpu[] = {
    {"086-m1.m1", 0xcb82bc5d, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"086-m1.m1", 0xcb82bc5d, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_twsoc96_cslot1_ymsnd_adpcma[] = {
    {"086-v1.v1", 0x97bf1986, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"086-v2.v2", 0xb7eb05df, 2097152, 0, 2097152, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_twsoc96_cslot1_sprites[] = {
    {"086-c1.c1", 0x2611bc2a, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"086-c2.c2", 0x6b0d6827, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
    {"086-c3.c3", 0x750ddc0c, 1048576, 0, 8388608, 1048576, ROM_BYTE16, 0},
    {"086-c4.c4", 0x7a6e7d82, 1048576, 0, 8388609, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_twsoc96[] = {
    {"cslot1:maincpu", 1048576, 0, chips_twsoc96_cslot1_maincpu, N(chips_twsoc96_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_twsoc96_cslot1_fixed, N(chips_twsoc96_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_twsoc96_cslot1_audiocpu, N(chips_twsoc96_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 4194304, 0, chips_twsoc96_cslot1_ymsnd_adpcma, N(chips_twsoc96_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 10485760, 0, chips_twsoc96_cslot1_sprites, N(chips_twsoc96_cslot1_sprites)},
};
static const RomLoad chips_fightfev_cslot1_maincpu[] = {
    {"060-p1.p1", 0x2a104b50, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_fightfev_cslot1_fixed[] = {
    {"060-s1.s1", 0xd62a72e9, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_fightfev_cslot1_audiocpu[] = {
    {"060-m1.m1", 0x0b7c4e65, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"060-m1.m1", 0x0b7c4e65, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_fightfev_cslot1_ymsnd_adpcma[] = {
    {"060-v1.v1", 0xf417c215, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"060-v2.v2", 0xefcff7cf, 1048576, 0, 2097152, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_fightfev_cslot1_sprites[] = {
    {"060-c1.c1", 0x8908fff9, 2097152, 0, 0, 2097152, ROM_BYTE16, 0},
    {"060-c2.c2", 0xc6649492, 2097152, 0, 1, 2097152, ROM_BYTE16, 0},
    {"060-c3.c3", 0x0956b437, 2097152, 0, 4194304, 2097152, ROM_BYTE16, 0},
    {"060-c4.c4", 0x026f3b62, 2097152, 0, 4194305, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_fightfev[] = {
    {"cslot1:maincpu", 1048576, 0, chips_fightfev_cslot1_maincpu, N(chips_fightfev_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_fightfev_cslot1_fixed, N(chips_fightfev_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_fightfev_cslot1_audiocpu, N(chips_fightfev_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 3145728, 0, chips_fightfev_cslot1_ymsnd_adpcma, N(chips_fightfev_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 8388608, 0, chips_fightfev_cslot1_sprites, N(chips_fightfev_cslot1_sprites)},
};
static const RomLoad chips_fightfeva_cslot1_maincpu[] = {
    {"060-p1.p1", 0x2a104b50, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"1.sp2", 0x3032041b, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomRegion regions_fightfeva[] = {
    {"cslot1:maincpu", 1048576, 0, chips_fightfeva_cslot1_maincpu, N(chips_fightfeva_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_fightfev_cslot1_fixed, N(chips_fightfev_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_fightfev_cslot1_audiocpu, N(chips_fightfev_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 3145728, 0, chips_fightfev_cslot1_ymsnd_adpcma, N(chips_fightfev_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 8388608, 0, chips_fightfev_cslot1_sprites, N(chips_fightfev_cslot1_sprites)},
};
static const RomLoad chips_pspikes2_cslot1_maincpu[] = {
    {"068-pg1.p1", 0x105a408f, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_pspikes2_cslot1_fixed[] = {
    {"068-sg1.s1", 0x18082299, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_pspikes2_cslot1_audiocpu[] = {
    {"068-mg1.m1", 0xb1c7911e, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"068-mg1.m1", 0xb1c7911e, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_pspikes2_cslot1_ymsnd_adpcma[] = {
    {"068-v1.v1", 0x2ced86df, 1048576, 0, 0, 1048576, ROM_LINEAR, 0},
    {"068-v2.v2", 0x970851ab, 1048576, 0, 1048576, 1048576, ROM_LINEAR, 0},
    {"068-v3.v3", 0x81ff05aa, 1048576, 0, 2097152, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_pspikes2_cslot1_sprites[] = {
    {"068-c1.c1", 0x7f250f76, 1048576, 0, 0, 1048576, ROM_BYTE16, 0},
    {"068-c2.c2", 0x20912873, 1048576, 0, 1, 1048576, ROM_BYTE16, 0},
    {"068-c3.c3", 0x4b641ba1, 1048576, 0, 2097152, 1048576, ROM_BYTE16, 0},
    {"068-c4.c4", 0x35072596, 1048576, 0, 2097153, 1048576, ROM_BYTE16, 0},
    {"068-c5.c5", 0x151dd624, 1048576, 0, 4194304, 1048576, ROM_BYTE16, 0},
    {"068-c6.c6", 0xa6722604, 1048576, 0, 4194305, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_pspikes2[] = {
    {"cslot1:maincpu", 1048576, 0, chips_pspikes2_cslot1_maincpu, N(chips_pspikes2_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_pspikes2_cslot1_fixed, N(chips_pspikes2_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_pspikes2_cslot1_audiocpu, N(chips_pspikes2_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 3145728, 0, chips_pspikes2_cslot1_ymsnd_adpcma, N(chips_pspikes2_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 6291456, 0, chips_pspikes2_cslot1_sprites, N(chips_pspikes2_cslot1_sprites)},
};
static const RomLoad chips_sonicwi2_cslot1_maincpu[] = {
    {"075-p1.p1", 0x92871738, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"075-p1.p1", 0x92871738, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_sonicwi2_cslot1_fixed[] = {
    {"075-s1.s1", 0xc9eec367, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_sonicwi2_cslot1_audiocpu[] = {
    {"075-m1.m1", 0xbb828df1, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"075-m1.m1", 0xbb828df1, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_sonicwi2_cslot1_ymsnd_adpcma[] = {
    {"075-v1.v1", 0x7577e949, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"075-v2.v2", 0x021760cd, 1048576, 0, 2097152, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_sonicwi2_cslot1_sprites[] = {
    {"075-c1.c1", 0x3278e73e, 2097152, 0, 0, 2097152, ROM_BYTE16, 0},
    {"075-c2.c2", 0xfe6355d6, 2097152, 0, 1, 2097152, ROM_BYTE16, 0},
    {"075-c3.c3", 0xc1b438f1, 2097152, 0, 4194304, 2097152, ROM_BYTE16, 0},
    {"075-c4.c4", 0x1f777206, 2097152, 0, 4194305, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_sonicwi2[] = {
    {"cslot1:maincpu", 2097152, 0, chips_sonicwi2_cslot1_maincpu, N(chips_sonicwi2_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_sonicwi2_cslot1_fixed, N(chips_sonicwi2_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_sonicwi2_cslot1_audiocpu, N(chips_sonicwi2_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 3145728, 0, chips_sonicwi2_cslot1_ymsnd_adpcma, N(chips_sonicwi2_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 8388608, 0, chips_sonicwi2_cslot1_sprites, N(chips_sonicwi2_cslot1_sprites)},
};
static const RomLoad chips_sonicwi3_cslot1_maincpu[] = {
    {"097-p1.p1", 0x0547121d, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"097-p1.p1", 0x0547121d, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_sonicwi3_cslot1_fixed[] = {
    {"097-s1.s1", 0x8dd66743, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_sonicwi3_cslot1_audiocpu[] = {
    {"097-m1.m1", 0xb20e4291, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"097-m1.m1", 0xb20e4291, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_sonicwi3_cslot1_ymsnd_adpcma[] = {
    {"097-v1.v1", 0x6f885152, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"097-v2.v2", 0x3359e868, 2097152, 0, 4194304, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_sonicwi3_cslot1_sprites[] = {
    {"097-c1.c1", 0x33d0d589, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"097-c2.c2", 0x186f8b43, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
    {"097-c3.c3", 0xc339fff5, 2097152, 0, 8388608, 2097152, ROM_BYTE16, 0},
    {"097-c4.c4", 0x84a40c6e, 2097152, 0, 8388609, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_sonicwi3[] = {
    {"cslot1:maincpu", 2097152, 0, chips_sonicwi3_cslot1_maincpu, N(chips_sonicwi3_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_sonicwi3_cslot1_fixed, N(chips_sonicwi3_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_sonicwi3_cslot1_audiocpu, N(chips_sonicwi3_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 6291456, 0, chips_sonicwi3_cslot1_ymsnd_adpcma, N(chips_sonicwi3_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 12582912, 0, chips_sonicwi3_cslot1_sprites, N(chips_sonicwi3_cslot1_sprites)},
};
static const RomLoad chips_popbounc_cslot1_maincpu[] = {
    {"237-p1.p1", 0xbe96e44f, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_popbounc_cslot1_fixed[] = {
    {"237-s1.s1", 0xb61cf595, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_popbounc_cslot1_audiocpu[] = {
    {"237-m1.m1", 0xd4c946dd, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"237-m1.m1", 0xd4c946dd, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_popbounc_cslot1_ymsnd_adpcma[] = {
    {"237-v1.v1", 0xedcb1beb, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_popbounc_cslot1_sprites[] = {
    {"237-c1.c1", 0xeda42d66, 2097152, 0, 0, 2097152, ROM_BYTE16, 0},
    {"237-c2.c2", 0x5e633c65, 2097152, 0, 1, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_popbounc[] = {
    {"cslot1:maincpu", 1048576, 0, chips_popbounc_cslot1_maincpu, N(chips_popbounc_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_popbounc_cslot1_fixed, N(chips_popbounc_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_popbounc_cslot1_audiocpu, N(chips_popbounc_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_popbounc_cslot1_ymsnd_adpcma, N(chips_popbounc_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 4194304, 0, chips_popbounc_cslot1_sprites, N(chips_popbounc_cslot1_sprites)},
};
static const RomLoad chips_froman2b_cslot1_maincpu[] = {
    {"098.p1", 0x09675541, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_froman2b_cslot1_fixed[] = {
    {"098.s1", 0x0e6a7c73, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_froman2b_cslot1_audiocpu[] = {
    {"098.m1", 0xda4878cf, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"098.m1", 0xda4878cf, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_froman2b_cslot1_ymsnd_adpcma[] = {
    {"098.v1", 0x6f8ccddc, 1048576, 0, 0, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_froman2b_cslot1_sprites[] = {
    {"098.c1", 0x29148bf7, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"098.c2", 0x226b1263, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
};
static const RomRegion regions_froman2b[] = {
    {"cslot1:maincpu", 1048576, 0, chips_froman2b_cslot1_maincpu, N(chips_froman2b_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_froman2b_cslot1_fixed, N(chips_froman2b_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_froman2b_cslot1_audiocpu, N(chips_froman2b_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 1048576, 0, chips_froman2b_cslot1_ymsnd_adpcma, N(chips_froman2b_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 8388608, 0, chips_froman2b_cslot1_sprites, N(chips_froman2b_cslot1_sprites)},
};
static const RomLoad chips_androdun_cslot1_maincpu[] = {
    {"049-p1.p1", 0x3b857da2, 524288, 0, 0, 524288, ROM_SWAP16, 0},
    {"049-p2.p2", 0x2f062209, 524288, 0, 524288, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_androdun_cslot1_fixed[] = {
    {"049-s1.s1", 0x6349de5d, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_androdun_cslot1_audiocpu[] = {
    {"049-m1.m1", 0xedd2acf4, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"049-m1.m1", 0xedd2acf4, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_androdun_cslot1_ymsnd_adpcma[] = {
    {"049-v1.v1", 0xce43cb89, 1048576, 0, 0, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_androdun_cslot1_sprites[] = {
    {"049-c1.c1", 0x7ace6db3, 1048576, 0, 0, 1048576, ROM_BYTE16, 0},
    {"049-c2.c2", 0xb17024f7, 1048576, 0, 1, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_androdun[] = {
    {"cslot1:maincpu", 1048576, 0, chips_androdun_cslot1_maincpu, N(chips_androdun_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_androdun_cslot1_fixed, N(chips_androdun_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_androdun_cslot1_audiocpu, N(chips_androdun_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 1048576, 0, chips_androdun_cslot1_ymsnd_adpcma, N(chips_androdun_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 2097152, 0, chips_androdun_cslot1_sprites, N(chips_androdun_cslot1_sprites)},
};
static const RomLoad chips_puzzledp_cslot1_maincpu[] = {
    {"202-p1.p1", 0x2b61415b, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_puzzledp_cslot1_fixed[] = {
    {"202-s1.s1", 0xcd19264f, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_puzzledp_cslot1_audiocpu[] = {
    {"202-m1.m1", 0x9c0291ea, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"202-m1.m1", 0x9c0291ea, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_puzzledp_cslot1_ymsnd_adpcma[] = {
    {"202-v1.v1", 0xdebeb8fb, 524288, 0, 0, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_puzzledp_cslot1_sprites[] = {
    {"202-c1.c1", 0xcc0095ef, 1048576, 0, 0, 1048576, ROM_BYTE16, 0},
    {"202-c2.c2", 0x42371307, 1048576, 0, 1, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_puzzledp[] = {
    {"cslot1:maincpu", 1048576, 0, chips_puzzledp_cslot1_maincpu, N(chips_puzzledp_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_puzzledp_cslot1_fixed, N(chips_puzzledp_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_puzzledp_cslot1_audiocpu, N(chips_puzzledp_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 524288, 0, chips_puzzledp_cslot1_ymsnd_adpcma, N(chips_puzzledp_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 2097152, 0, chips_puzzledp_cslot1_sprites, N(chips_puzzledp_cslot1_sprites)},
};
static const RomLoad chips_neomrdo_cslot1_maincpu[] = {
    {"207-p1.p1", 0x334ea51e, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_neomrdo_cslot1_fixed[] = {
    {"207-s1.s1", 0x6aebafce, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_neomrdo_cslot1_audiocpu[] = {
    {"207-m1.m1", 0xb5b74a95, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"207-m1.m1", 0xb5b74a95, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_neomrdo_cslot1_ymsnd_adpcma[] = {
    {"207-v1.v1", 0x4143c052, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_neomrdo_cslot1_sprites[] = {
    {"207-c1.c1", 0xc7541b9d, 2097152, 0, 0, 2097152, ROM_BYTE16, 0},
    {"207-c2.c2", 0xf57166d2, 2097152, 0, 1, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_neomrdo[] = {
    {"cslot1:maincpu", 1048576, 0, chips_neomrdo_cslot1_maincpu, N(chips_neomrdo_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_neomrdo_cslot1_fixed, N(chips_neomrdo_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_neomrdo_cslot1_audiocpu, N(chips_neomrdo_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_neomrdo_cslot1_ymsnd_adpcma, N(chips_neomrdo_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 4194304, 0, chips_neomrdo_cslot1_sprites, N(chips_neomrdo_cslot1_sprites)},
};
static const RomLoad chips_goalx3_cslot1_maincpu[] = {
    {"209-p1.p1", 0x2a019a79, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"209-p1.p1", 0x2a019a79, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_goalx3_cslot1_fixed[] = {
    {"209-s1.s1", 0xc0eaad86, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_goalx3_cslot1_audiocpu[] = {
    {"209-m1.m1", 0xcd758325, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"209-m1.m1", 0xcd758325, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_goalx3_cslot1_ymsnd_adpcma[] = {
    {"209-v1.v1", 0xef214212, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_goalx3_cslot1_sprites[] = {
    {"209-c1.c1", 0xb49d980e, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"209-c2.c2", 0x5649b015, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
    {"209-c3.c3", 0x5f91bace, 1048576, 0, 8388608, 1048576, ROM_BYTE16, 0},
    {"209-c4.c4", 0x1e9f76f2, 1048576, 0, 8388609, 1048576, ROM_BYTE16, 0},
};
static const RomRegion regions_goalx3[] = {
    {"cslot1:maincpu", 2097152, 0, chips_goalx3_cslot1_maincpu, N(chips_goalx3_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_goalx3_cslot1_fixed, N(chips_goalx3_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_goalx3_cslot1_audiocpu, N(chips_goalx3_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_goalx3_cslot1_ymsnd_adpcma, N(chips_goalx3_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 10485760, 0, chips_goalx3_cslot1_sprites, N(chips_goalx3_cslot1_sprites)},
};
static const RomLoad chips_neodrift_cslot1_maincpu[] = {
    {"213-p1.p1", 0xe397d798, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"213-p1.p1", 0xe397d798, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_neodrift_cslot1_fixed[] = {
    {"213-s1.s1", 0xb76b61bc, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_neodrift_cslot1_audiocpu[] = {
    {"213-m1.m1", 0x200045f1, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"213-m1.m1", 0x200045f1, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_neodrift_cslot1_ymsnd_adpcma[] = {
    {"213-v1.v1", 0xa421c076, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"213-v2.v2", 0x233c7dd9, 2097152, 0, 2097152, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_neodrift_cslot1_sprites[] = {
    {"213-c1.c1", 0x3edc8bd3, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"213-c2.c2", 0x46ae5f16, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
};
static const RomRegion regions_neodrift[] = {
    {"cslot1:maincpu", 2097152, 0, chips_neodrift_cslot1_maincpu, N(chips_neodrift_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_neodrift_cslot1_fixed, N(chips_neodrift_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_neodrift_cslot1_audiocpu, N(chips_neodrift_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 4194304, 0, chips_neodrift_cslot1_ymsnd_adpcma, N(chips_neodrift_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 8388608, 0, chips_neodrift_cslot1_sprites, N(chips_neodrift_cslot1_sprites)},
};
static const RomLoad chips_breakers_cslot1_maincpu[] = {
    {"230-p1.p1", 0xed24a6e6, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"230-p1.p1", 0xed24a6e6, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_breakers_cslot1_fixed[] = {
    {"230-s1.s1", 0x076fb64c, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_breakers_cslot1_audiocpu[] = {
    {"230-m1.m1", 0x3951a1c1, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"230-m1.m1", 0x3951a1c1, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_breakers_cslot1_ymsnd_adpcma[] = {
    {"230-v1.v1", 0x7f9ed279, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"230-v2.v2", 0x1d43e420, 4194304, 0, 4194304, 4194304, ROM_LINEAR, 0},
};
static const RomLoad chips_breakers_cslot1_sprites[] = {
    {"230-c1.c1", 0x68d4ae76, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"230-c2.c2", 0xfdee05cd, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
    {"230-c3.c3", 0x645077f3, 4194304, 0, 8388608, 4194304, ROM_BYTE16, 0},
    {"230-c4.c4", 0x63aeb74c, 4194304, 0, 8388609, 4194304, ROM_BYTE16, 0},
};
static const RomRegion regions_breakers[] = {
    {"cslot1:maincpu", 2097152, 0, chips_breakers_cslot1_maincpu, N(chips_breakers_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_breakers_cslot1_fixed, N(chips_breakers_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_breakers_cslot1_audiocpu, N(chips_breakers_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 8388608, 0, chips_breakers_cslot1_ymsnd_adpcma, N(chips_breakers_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 16777216, 0, chips_breakers_cslot1_sprites, N(chips_breakers_cslot1_sprites)},
};
static const RomLoad chips_puzzldpr_cslot1_maincpu[] = {
    {"235-p1.p1", 0xafed5de2, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_puzzldpr_cslot1_fixed[] = {
    {"235-s1.s1", 0x3b13a22f, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomRegion regions_puzzldpr[] = {
    {"cslot1:maincpu", 1048576, 0, chips_puzzldpr_cslot1_maincpu, N(chips_puzzldpr_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_puzzldpr_cslot1_fixed, N(chips_puzzldpr_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_puzzledp_cslot1_audiocpu, N(chips_puzzledp_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 524288, 0, chips_puzzledp_cslot1_ymsnd_adpcma, N(chips_puzzledp_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 2097152, 0, chips_puzzledp_cslot1_sprites, N(chips_puzzledp_cslot1_sprites)},
};
static const RomLoad chips_breakrev_cslot1_maincpu[] = {
    {"245-p1.p1", 0xc828876d, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"245-p1.p1", 0xc828876d, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_breakrev_cslot1_fixed[] = {
    {"245-s1.s1", 0xe7660a5d, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_breakrev_cslot1_audiocpu[] = {
    {"245-m1.m1", 0x00f31c66, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"245-m1.m1", 0x00f31c66, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_breakrev_cslot1_ymsnd_adpcma[] = {
    {"245-v1.v1", 0xe255446c, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"245-v2.v2", 0x9068198a, 4194304, 0, 4194304, 4194304, ROM_LINEAR, 0},
};
static const RomLoad chips_breakrev_cslot1_sprites[] = {
    {"245-c1.c1", 0x68d4ae76, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"245-c2.c2", 0xfdee05cd, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
    {"245-c3.c3", 0x645077f3, 4194304, 0, 8388608, 4194304, ROM_BYTE16, 0},
    {"245-c4.c4", 0x63aeb74c, 4194304, 0, 8388609, 4194304, ROM_BYTE16, 0},
    {"245-c5.c5", 0xb5f40e7f, 4194304, 0, 16777216, 4194304, ROM_BYTE16, 0},
    {"245-c6.c6", 0xd0337328, 4194304, 0, 16777217, 4194304, ROM_BYTE16, 0},
};
static const RomRegion regions_breakrev[] = {
    {"cslot1:maincpu", 2097152, 0, chips_breakrev_cslot1_maincpu, N(chips_breakrev_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_breakrev_cslot1_fixed, N(chips_breakrev_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_breakrev_cslot1_audiocpu, N(chips_breakrev_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 8388608, 0, chips_breakrev_cslot1_ymsnd_adpcma, N(chips_breakrev_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 25165824, 0, chips_breakrev_cslot1_sprites, N(chips_breakrev_cslot1_sprites)},
};
static const RomLoad chips_flipshot_cslot1_maincpu[] = {
    {"247-p1.p1", 0x95779094, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_flipshot_cslot1_fixed[] = {
    {"247-s1.s1", 0x6300185c, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_flipshot_cslot1_audiocpu[] = {
    {"247-m1.m1", 0xa9fe0144, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"247-m1.m1", 0xa9fe0144, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_flipshot_cslot1_ymsnd_adpcma[] = {
    {"247-v1.v1", 0x42ec743d, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_flipshot_cslot1_sprites[] = {
    {"247-c1.c1", 0xc9eedcb2, 2097152, 0, 0, 2097152, ROM_BYTE16, 0},
    {"247-c2.c2", 0x7d6d6e87, 2097152, 0, 1, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_flipshot[] = {
    {"cslot1:maincpu", 1048576, 0, chips_flipshot_cslot1_maincpu, N(chips_flipshot_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_flipshot_cslot1_fixed, N(chips_flipshot_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_flipshot_cslot1_audiocpu, N(chips_flipshot_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_flipshot_cslot1_ymsnd_adpcma, N(chips_flipshot_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 4194304, 0, chips_flipshot_cslot1_sprites, N(chips_flipshot_cslot1_sprites)},
};
static const RomLoad chips_ctomaday_cslot1_maincpu[] = {
    {"249-p1.p1", 0xc9386118, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"249-p1.p1", 0xc9386118, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_ctomaday_cslot1_fixed[] = {
    {"249-s1.s1", 0xdc9eb372, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_ctomaday_cslot1_audiocpu[] = {
    {"249-m1.m1", 0x80328a47, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"249-m1.m1", 0x80328a47, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_ctomaday_cslot1_ymsnd_adpcma[] = {
    {"249-v1.v1", 0xde7c8f27, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"249-v2.v2", 0xc8e40119, 1048576, 0, 4194304, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_ctomaday_cslot1_sprites[] = {
    {"249-c1.c1", 0x041fb8ee, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"249-c2.c2", 0x74f3cdf4, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
};
static const RomRegion regions_ctomaday[] = {
    {"cslot1:maincpu", 2097152, 0, chips_ctomaday_cslot1_maincpu, N(chips_ctomaday_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_ctomaday_cslot1_fixed, N(chips_ctomaday_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_ctomaday_cslot1_audiocpu, N(chips_ctomaday_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 5242880, 0, chips_ctomaday_cslot1_ymsnd_adpcma, N(chips_ctomaday_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 8388608, 0, chips_ctomaday_cslot1_sprites, N(chips_ctomaday_cslot1_sprites)},
};
static const RomLoad chips_ganryu_cslot1_maincpu[] = {
    {"252-p1.p1", 0x4b8ac4fb, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"252-p1.p1", 0x4b8ac4fb, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_ganryu_cslot1_audiocpu[] = {
    {"252-m1.m1", 0x30cc4099, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"252-m1.m1", 0x30cc4099, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_ganryu_cslot1_ymsnd_adpcma[] = {
    {"252-v1.v1", 0xe5946733, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
};
static const RomLoad chips_ganryu_cslot1_sprites[] = {
    {"252-c1.c1", 0x50ee7882, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"252-c2.c2", 0x62585474, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_ganryu[] = {
    {"cslot1:maincpu", 2097152, 0, chips_ganryu_cslot1_maincpu, N(chips_ganryu_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 131072, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_ganryu_cslot1_audiocpu, N(chips_ganryu_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 4194304, 0, chips_ganryu_cslot1_ymsnd_adpcma, N(chips_ganryu_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 16777216, 0, chips_ganryu_cslot1_sprites, N(chips_ganryu_cslot1_sprites)},
};
static const RomLoad chips_bangbead_cslot1_maincpu[] = {
    {"259-p1.p1", 0x88a37f8b, 2097152, 0, 1048576, 1048576, ROM_SWAP16, 0},
    {"259-p1.p1", 0x88a37f8b, 2097152, 1048576, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_bangbead_cslot1_audiocpu[] = {
    {"259-m1.m1", 0x85668ee9, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"259-m1.m1", 0x85668ee9, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_bangbead_cslot1_ymsnd_adpcma[] = {
    {"259-v1.v1", 0x088eb8ab, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"259-v2.v2", 0x97528fe9, 1048576, 0, 4194304, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_bangbead_cslot1_sprites[] = {
    {"259-c1.c1", 0x1f537f74, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"259-c2.c2", 0x0efd98ff, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_bangbead[] = {
    {"cslot1:maincpu", 2097152, 0, chips_bangbead_cslot1_maincpu, N(chips_bangbead_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 131072, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_bangbead_cslot1_audiocpu, N(chips_bangbead_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 5242880, 0, chips_bangbead_cslot1_ymsnd_adpcma, N(chips_bangbead_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 16777216, 0, chips_bangbead_cslot1_sprites, N(chips_bangbead_cslot1_sprites)},
};
static const RomLoad chips_b2b_cslot1_maincpu[] = {
    {"071.p1", 0x7687197d, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_b2b_cslot1_fixed[] = {
    {"071.s1", 0x44e5f154, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_b2b_cslot1_audiocpu[] = {
    {"071.m1", 0x6da739ad, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"071.m1", 0x6da739ad, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_b2b_cslot1_ymsnd_adpcma[] = {
    {"071.v1", 0x50feffb0, 1048576, 0, 0, 1048576, ROM_LINEAR, 0},
};
static const RomLoad chips_b2b_cslot1_sprites[] = {
    {"071.c1", 0x23d84a7a, 2097152, 0, 0, 2097152, ROM_BYTE16, 0},
    {"071.c2", 0xce7b6248, 2097152, 0, 1, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_b2b[] = {
    {"cslot1:maincpu", 1048576, 0, chips_b2b_cslot1_maincpu, N(chips_b2b_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_b2b_cslot1_fixed, N(chips_b2b_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_b2b_cslot1_audiocpu, N(chips_b2b_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 1048576, 0, chips_b2b_cslot1_ymsnd_adpcma, N(chips_b2b_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 4194304, 0, chips_b2b_cslot1_sprites, N(chips_b2b_cslot1_sprites)},
};
static const RomLoad chips_mslug4_cslot1_maincpu[] = {
    {"263-p1.p1", 0x27e4def3, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"263-p2.sp2", 0xfdb7aed8, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_mslug4_cslot1_audiocrypt[] = {
    {"263-m1.m1", 0x46ac8228, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_mslug4_cslot1_ymsnd_adpcma[] = {
    {"263-v1.v1", 0x01e9b9cd, 8388608, 0, 0, 8388608, ROM_LINEAR, 0},
    {"263-v2.v2", 0x4ab2bf81, 8388608, 0, 8388608, 8388608, ROM_LINEAR, 0},
};
static const RomLoad chips_mslug4_cslot1_sprites[] = {
    {"263-c1.c1", 0x84865f8a, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"263-c2.c2", 0x81df97f2, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
    {"263-c3.c3", 0x1a343323, 8388608, 0, 16777216, 8388608, ROM_BYTE16, 0},
    {"263-c4.c4", 0x942cfb44, 8388608, 0, 16777217, 8388608, ROM_BYTE16, 0},
    {"263-c5.c5", 0xa748854f, 8388608, 0, 33554432, 8388608, ROM_BYTE16, 0},
    {"263-c6.c6", 0x5c8ba116, 8388608, 0, 33554433, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_mslug4[] = {
    {"cslot1:maincpu", 5242880, 0, chips_mslug4_cslot1_maincpu, N(chips_mslug4_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 524288, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 255, NULL, 0},
    {"cslot1:audiocrypt", 524288, 0, chips_mslug4_cslot1_audiocrypt, N(chips_mslug4_cslot1_audiocrypt)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_mslug4_cslot1_ymsnd_adpcma, N(chips_mslug4_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 50331648, 0, chips_mslug4_cslot1_sprites, N(chips_mslug4_cslot1_sprites)},
};
static const RomLoad chips_mslug4h_cslot1_maincpu[] = {
    {"263-ph1.p1", 0xc67f5c8d, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"263-ph2.sp2", 0xbc3ec89e, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomRegion regions_mslug4h[] = {
    {"cslot1:maincpu", 5242880, 0, chips_mslug4h_cslot1_maincpu, N(chips_mslug4h_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 524288, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 255, NULL, 0},
    {"cslot1:audiocrypt", 524288, 0, chips_mslug4_cslot1_audiocrypt, N(chips_mslug4_cslot1_audiocrypt)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_mslug4_cslot1_ymsnd_adpcma, N(chips_mslug4_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 50331648, 0, chips_mslug4_cslot1_sprites, N(chips_mslug4_cslot1_sprites)},
};
static const RomLoad chips_ms4plus_cslot1_maincpu[] = {
    {"ms4-p1p.bin", 0x806a6e04, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"263-p2.sp2", 0xfdb7aed8, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_ms4plus_cslot1_fixed[] = {
    {"ms4-s1p.bin", 0x07ff87ce, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomRegion regions_ms4plus[] = {
    {"cslot1:maincpu", 5242880, 0, chips_ms4plus_cslot1_maincpu, N(chips_ms4plus_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_ms4plus_cslot1_fixed, N(chips_ms4plus_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 255, NULL, 0},
    {"cslot1:audiocrypt", 524288, 0, chips_mslug4_cslot1_audiocrypt, N(chips_mslug4_cslot1_audiocrypt)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_mslug4_cslot1_ymsnd_adpcma, N(chips_mslug4_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 50331648, 0, chips_mslug4_cslot1_sprites, N(chips_mslug4_cslot1_sprites)},
};
static const RomLoad chips_rotd_cslot1_maincpu[] = {
    {"264-p1.p1", 0xb8cc969d, 8388608, 0, 0, 8388608, ROM_SWAP16, 0},
};
static const RomLoad chips_rotd_cslot1_audiocrypt[] = {
    {"264-m1.m1", 0x4dbd7b43, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_rotd_cslot1_ymsnd_adpcma[] = {
    {"264-v1.v1", 0xfa005812, 8388608, 0, 0, 8388608, ROM_LINEAR, 0},
    {"264-v2.v2", 0xc3dc8bf0, 8388608, 0, 8388608, 8388608, ROM_LINEAR, 0},
};
static const RomLoad chips_rotd_cslot1_sprites[] = {
    {"264-c1.c1", 0x4f148fee, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"264-c2.c2", 0x7cf5ff72, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
    {"264-c3.c3", 0x64d84c98, 8388608, 0, 16777216, 8388608, ROM_BYTE16, 0},
    {"264-c4.c4", 0x2f394a95, 8388608, 0, 16777217, 8388608, ROM_BYTE16, 0},
    {"264-c5.c5", 0x6b99b978, 8388608, 0, 33554432, 8388608, ROM_BYTE16, 0},
    {"264-c6.c6", 0x847d5c7d, 8388608, 0, 33554433, 8388608, ROM_BYTE16, 0},
    {"264-c7.c7", 0x231d681e, 8388608, 0, 50331648, 8388608, ROM_BYTE16, 0},
    {"264-c8.c8", 0xc5edb5c4, 8388608, 0, 50331649, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_rotd[] = {
    {"cslot1:maincpu", 8388608, 0, chips_rotd_cslot1_maincpu, N(chips_rotd_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 131072, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 255, NULL, 0},
    {"cslot1:audiocrypt", 524288, 0, chips_rotd_cslot1_audiocrypt, N(chips_rotd_cslot1_audiocrypt)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_rotd_cslot1_ymsnd_adpcma, N(chips_rotd_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_rotd_cslot1_sprites, N(chips_rotd_cslot1_sprites)},
};
static const RomLoad chips_rotdh_cslot1_maincpu[] = {
    {"264-pk1.p1", 0xff2fa719, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"264-pk2.sp2", 0x0df2e112, 2097152, 0, 1048576, 2097152, ROM_SWAP16, 0},
};
static const RomRegion regions_rotdh[] = {
    {"cslot1:maincpu", 3145728, 0, chips_rotdh_cslot1_maincpu, N(chips_rotdh_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 131072, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 255, NULL, 0},
    {"cslot1:audiocrypt", 524288, 0, chips_rotd_cslot1_audiocrypt, N(chips_rotd_cslot1_audiocrypt)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_rotd_cslot1_ymsnd_adpcma, N(chips_rotd_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_rotd_cslot1_sprites, N(chips_rotd_cslot1_sprites)},
};
static const RomLoad chips_matrim_cslot1_maincpu[] = {
    {"266-p1.p1", 0x5d4c2dc7, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {"266-p2.sp2", 0xa14b1906, 4194304, 0, 1048576, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_matrim_cslot1_audiocrypt[] = {
    {"266-m1.m1", 0x456c3e6c, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_matrim_cslot1_ymsnd_adpcma[] = {
    {"266-v1.v1", 0xa4f83690, 8388608, 0, 0, 8388608, ROM_LINEAR, 0},
    {"266-v2.v2", 0xd0f69eda, 8388608, 0, 8388608, 8388608, ROM_LINEAR, 0},
};
static const RomLoad chips_matrim_cslot1_sprites[] = {
    {"266-c1.c1", 0x505f4e30, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"266-c2.c2", 0x3cb57482, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
    {"266-c3.c3", 0xf1cc6ad0, 8388608, 0, 16777216, 8388608, ROM_BYTE16, 0},
    {"266-c4.c4", 0x45b806b7, 8388608, 0, 16777217, 8388608, ROM_BYTE16, 0},
    {"266-c5.c5", 0x9a15dd6b, 8388608, 0, 33554432, 8388608, ROM_BYTE16, 0},
    {"266-c6.c6", 0x281cb939, 8388608, 0, 33554433, 8388608, ROM_BYTE16, 0},
    {"266-c7.c7", 0x4b71f780, 8388608, 0, 50331648, 8388608, ROM_BYTE16, 0},
    {"266-c8.c8", 0x29873d33, 8388608, 0, 50331649, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_matrim[] = {
    {"cslot1:maincpu", 5242880, 0, chips_matrim_cslot1_maincpu, N(chips_matrim_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 524288, 0, chips_svc_cslot1_fixed, N(chips_svc_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 255, NULL, 0},
    {"cslot1:audiocrypt", 524288, 0, chips_matrim_cslot1_audiocrypt, N(chips_matrim_cslot1_audiocrypt)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_matrim_cslot1_ymsnd_adpcma, N(chips_matrim_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_matrim_cslot1_sprites, N(chips_matrim_cslot1_sprites)},
};
static const RomLoad chips_matrimbl_cslot1_audiocpu[] = {
    {"mart-m1.bin", 0x3ea96ab1, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"mart-m1.bin", 0x3ea96ab1, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_matrimbl_cslot1_ymsnd_adpcma[] = {
    {"mart-v1.bin", 0x352b0a07, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"mart-v2.bin", 0x1e9bd59e, 4194304, 0, 4194304, 4194304, ROM_SWAP16, 0},
    {"mart-v3.bin", 0xe8362fcc, 4194304, 0, 8388608, 4194304, ROM_LINEAR, 0},
    {"mart-v4.bin", 0xc8c79b19, 4194304, 0, 12582912, 4194304, ROM_SWAP16, 0},
};
static const RomLoad chips_matrimbl_cslot1_sprites[] = {
    {"mart-c1.bin", 0xa5595656, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"mart-c2.bin", 0xc5f7c300, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
    {"mart-c3.bin", 0x574efd7d, 8388608, 0, 16777216, 8388608, ROM_BYTE16, 0},
    {"mart-c4.bin", 0x109d54d9, 8388608, 0, 16777217, 8388608, ROM_BYTE16, 0},
    {"mart-c5.bin", 0x15c9e882, 8388608, 0, 33554432, 8388608, ROM_BYTE16, 0},
    {"mart-c6.bin", 0x77497b97, 8388608, 0, 33554433, 8388608, ROM_BYTE16, 0},
    {"mart-c7.bin", 0xab481bb6, 8388608, 0, 50331648, 8388608, ROM_BYTE16, 0},
    {"mart-c8.bin", 0x906cf267, 8388608, 0, 50331649, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_matrimbl[] = {
    {"cslot1:maincpu", 5242880, 0, chips_matrim_cslot1_maincpu, N(chips_matrim_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 524288, 0, chips_svc_cslot1_fixed, N(chips_svc_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_matrimbl_cslot1_audiocpu, N(chips_matrimbl_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 16777216, 0, chips_matrimbl_cslot1_ymsnd_adpcma, N(chips_matrimbl_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 67108864, 0, chips_matrimbl_cslot1_sprites, N(chips_matrimbl_cslot1_sprites)},
};
static const RomLoad chips_jockeygp_cslot1_maincpu[] = {
    {"008-epr.p1", 0x2fb7f388, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
    {NULL, 255, 0, 0, 1048576, 1048576, ROM_FILL, 0},
};
static const RomLoad chips_jockeygp_cslot1_audiocrypt[] = {
    {"008-mg1.m1", 0xd163c690, 524288, 0, 0, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_jockeygp_cslot1_ymsnd_adpcma[] = {
    {"008-v1.v1", 0x443eadba, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_jockeygp_cslot1_sprites[] = {
    {"008-c1.c1", 0xa9acbf18, 8388608, 0, 0, 8388608, ROM_BYTE16, 0},
    {"008-c2.c2", 0x6289eef9, 8388608, 0, 1, 8388608, ROM_BYTE16, 0},
};
static const RomRegion regions_jockeygp[] = {
    {"cslot1:maincpu", 2097152, 0, chips_jockeygp_cslot1_maincpu, N(chips_jockeygp_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 131072, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 255, NULL, 0},
    {"cslot1:audiocrypt", 524288, 0, chips_jockeygp_cslot1_audiocrypt, N(chips_jockeygp_cslot1_audiocrypt)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_jockeygp_cslot1_ymsnd_adpcma, N(chips_jockeygp_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 16777216, 0, chips_jockeygp_cslot1_sprites, N(chips_jockeygp_cslot1_sprites)},
};
static const RomLoad chips_jockeygpa_cslot1_maincpu[] = {
    {"008-epr_a.p1", 0xb8f35532, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
};
static const RomRegion regions_jockeygpa[] = {
    {"cslot1:maincpu", 1048576, 0, chips_jockeygpa_cslot1_maincpu, N(chips_jockeygpa_cslot1_maincpu)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"cslot1:fixed", 131072, 0, chips_kof99_cslot1_fixed, N(chips_kof99_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 255, NULL, 0},
    {"cslot1:audiocrypt", 524288, 0, chips_jockeygp_cslot1_audiocrypt, N(chips_jockeygp_cslot1_audiocrypt)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_jockeygp_cslot1_ymsnd_adpcma, N(chips_jockeygp_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 16777216, 0, chips_jockeygp_cslot1_sprites, N(chips_jockeygp_cslot1_sprites)},
};
static const RomLoad chips_vliner_cslot1_maincpu[] = {
    {"epr_7a.p1", 0x052f93ed, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_vliner_cslot1_fixed[] = {
    {"s-1.s1", 0x972d8c31, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_vliner_cslot1_audiocpu[] = {
    {"m-1.m1", 0x9b92b7d1, 65536, 0, 0, 65536, ROM_LINEAR, 0},
    {"m-1.m1", 0x9b92b7d1, 65536, 0, 65536, 65536, ROM_LINEAR, 0},
};
static const RomLoad chips_vliner_cslot1_sprites[] = {
    {"c-1.c1", 0x5118f7c0, 524288, 0, 0, 524288, ROM_BYTE16, 0},
    {"c-2.c2", 0xefe9b33e, 524288, 0, 1, 524288, ROM_BYTE16, 0},
};
static const RomRegion regions_vliner[] = {
    {"cslot1:maincpu", 1048576, 0, chips_vliner_cslot1_maincpu, N(chips_vliner_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_vliner_cslot1_fixed, N(chips_vliner_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 131072, 0, chips_vliner_cslot1_audiocpu, N(chips_vliner_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, NULL, 0},
    {"cslot1:sprites", 4194304, 0, chips_vliner_cslot1_sprites, N(chips_vliner_cslot1_sprites)},
};
static const RomLoad chips_vliner7e_cslot1_maincpu[] = {
    {"epr_7e.p1", 0x49a94db5, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomRegion regions_vliner7e[] = {
    {"cslot1:maincpu", 1048576, 0, chips_vliner7e_cslot1_maincpu, N(chips_vliner7e_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_vliner_cslot1_fixed, N(chips_vliner_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 131072, 0, chips_vliner_cslot1_audiocpu, N(chips_vliner_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, NULL, 0},
    {"cslot1:sprites", 4194304, 0, chips_vliner_cslot1_sprites, N(chips_vliner_cslot1_sprites)},
};
static const RomLoad chips_vliner6e_cslot1_maincpu[] = {
    {"epr_6e.p1", 0x72a2c043, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomRegion regions_vliner6e[] = {
    {"cslot1:maincpu", 1048576, 0, chips_vliner6e_cslot1_maincpu, N(chips_vliner6e_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_vliner_cslot1_fixed, N(chips_vliner_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 131072, 0, chips_vliner_cslot1_audiocpu, N(chips_vliner_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, NULL, 0},
    {"cslot1:sprites", 4194304, 0, chips_vliner_cslot1_sprites, N(chips_vliner_cslot1_sprites)},
};
static const RomLoad chips_vliner54_cslot1_maincpu[] = {
    {"epr_54.p1", 0x172efc18, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomRegion regions_vliner54[] = {
    {"cslot1:maincpu", 1048576, 0, chips_vliner54_cslot1_maincpu, N(chips_vliner54_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_vliner_cslot1_fixed, N(chips_vliner_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 131072, 0, chips_vliner_cslot1_audiocpu, N(chips_vliner_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, NULL, 0},
    {"cslot1:sprites", 4194304, 0, chips_vliner_cslot1_sprites, N(chips_vliner_cslot1_sprites)},
};
static const RomLoad chips_vliner53_cslot1_maincpu[] = {
    {"epr_53.p1", 0xe263dce8, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomRegion regions_vliner53[] = {
    {"cslot1:maincpu", 1048576, 0, chips_vliner53_cslot1_maincpu, N(chips_vliner53_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_vliner_cslot1_fixed, N(chips_vliner_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 131072, 0, chips_vliner_cslot1_audiocpu, N(chips_vliner_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, NULL, 0},
    {"cslot1:sprites", 4194304, 0, chips_vliner_cslot1_sprites, N(chips_vliner_cslot1_sprites)},
};
static const RomLoad chips_diggerma_cslot1_maincpu[] = {
    {"dig-p1.bin", 0xeda433d7, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_diggerma_cslot1_fixed[] = {
    {"dig-s1.bin", 0x9b3168f0, 131072, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_diggerma_cslot1_audiocpu[] = {
    {"dig-m1.bin", 0xe777a234, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"dig-m1.bin", 0xe777a234, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_diggerma_cslot1_ymsnd_adpcma[] = {
    {"dig-v1.bin", 0xee15bda4, 524288, 0, 0, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_diggerma_cslot1_sprites[] = {
    {"dig-c1.bin", 0x3db0a4ed, 524288, 0, 0, 524288, ROM_BYTE16, 0},
    {"dig-c2.bin", 0x3e632161, 524288, 0, 1, 524288, ROM_BYTE16, 0},
};
static const RomRegion regions_diggerma[] = {
    {"cslot1:maincpu", 1048576, 0, chips_diggerma_cslot1_maincpu, N(chips_diggerma_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_diggerma_cslot1_fixed, N(chips_diggerma_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_diggerma_cslot1_audiocpu, N(chips_diggerma_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 2097152, 0, chips_diggerma_cslot1_ymsnd_adpcma, N(chips_diggerma_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 1048576, 0, chips_diggerma_cslot1_sprites, N(chips_diggerma_cslot1_sprites)},
};
static const RomLoad chips_sbp_cslot1_maincpu[] = {
    {"001-003-02a.u2", 0xd054d264, 524288, 0, 0, 524288, ROM_SWAP16, 0},
};
static const RomLoad chips_sbp_cslot1_fixed[] = {
    {"001-003-02b.u2", 0x2fd04b2a, 524288, 0, 0, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_sbp_cslot1_audiocpu[] = {
    {"001-003-01b.u1", 0x7b1f86f7, 524288, 0, 0, 524288, ROM_LINEAR, 0},
    {"001-003-01b.u1", 0x7b1f86f7, 524288, 0, 65536, 524288, ROM_LINEAR, 0},
};
static const RomLoad chips_sbp_cslot1_ymsnd_adpcma[] = {
    {"001-003-12a.u12", 0xc96723b9, 4194304, 0, 0, 4194304, ROM_LINEAR, 0},
    {"001-003-13a.u13", 0x08c339a5, 4194304, 0, 4194304, 4194304, ROM_LINEAR, 0},
};
static const RomLoad chips_sbp_cslot1_sprites[] = {
    {"001-003-03b.u3", 0x44791317, 2097152, 0, 0, 2097152, ROM_BYTE16, 0},
    {"001-003-04b.u4", 0xa3a1c0df, 2097152, 0, 1, 2097152, ROM_BYTE16, 0},
};
static const RomRegion regions_sbp[] = {
    {"cslot1:maincpu", 1048576, 0, chips_sbp_cslot1_maincpu, N(chips_sbp_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_sbp_cslot1_fixed, N(chips_sbp_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 589824, 0, chips_sbp_cslot1_audiocpu, N(chips_sbp_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 8388608, 0, chips_sbp_cslot1_ymsnd_adpcma, N(chips_sbp_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 4194304, 0, chips_sbp_cslot1_sprites, N(chips_sbp_cslot1_sprites)},
};
static const RomLoad chips_lasthope_cslot1_maincpu[] = {
    {"ngdt-300-p1.bin", 0x3776a88f, 1048576, 0, 0, 1048576, ROM_SWAP16, 0},
};
static const RomLoad chips_lasthope_cslot1_fixed[] = {
    {"ngdt-300-s1.bin", 0x0c0ff9e6, 65536, 0, 0, 65536, ROM_LINEAR, 0},
};
static const RomLoad chips_lasthope_cslot1_audiocpu[] = {
    {"ngdt-300-m1.bin", 0x113c870f, 131072, 0, 0, 131072, ROM_LINEAR, 0},
    {"ngdt-300-m1.bin", 0x113c870f, 131072, 0, 65536, 131072, ROM_LINEAR, 0},
};
static const RomLoad chips_lasthope_cslot1_ymsnd_adpcma[] = {
    {"ngdt-300-v1.bin", 0xb765bafe, 2097152, 0, 0, 2097152, ROM_LINEAR, 0},
    {"ngdt-300-v2.bin", 0x9fd0d559, 2097152, 0, 2097152, 2097152, ROM_LINEAR, 0},
    {"ngdt-300-v3.bin", 0x6d5107e2, 2097152, 0, 4194304, 2097152, ROM_LINEAR, 0},
};
static const RomLoad chips_lasthope_cslot1_sprites[] = {
    {"ngdt-300-c1.bin", 0x53ef41b5, 4194304, 0, 0, 4194304, ROM_BYTE16, 0},
    {"ngdt-300-c2.bin", 0xf9b15ab3, 4194304, 0, 1, 4194304, ROM_BYTE16, 0},
    {"ngdt-300-c3.bin", 0x50cc21cf, 4194304, 0, 8388608, 4194304, ROM_BYTE16, 0},
    {"ngdt-300-c4.bin", 0x8486ad9e, 4194304, 0, 8388609, 4194304, ROM_BYTE16, 0},
};
static const RomRegion regions_lasthope[] = {
    {"cslot1:maincpu", 1048576, 0, chips_lasthope_cslot1_maincpu, N(chips_lasthope_cslot1_maincpu)},
    {"cslot1:fixed", 131072, 0, chips_lasthope_cslot1_fixed, N(chips_lasthope_cslot1_fixed)},
    {"fixedbios", 131072, 0, chips_neogeo_fixedbios, N(chips_neogeo_fixedbios)},
    {"spritegen:zoomy", 131072, 0, chips_neogeo_spritegen_zoomy, N(chips_neogeo_spritegen_zoomy)},
    {"mainbios", 524288, 0, chips_neogeo_mainbios, N(chips_neogeo_mainbios)},
    {"audiobios", 131072, 0, chips_neogeo_audiobios, N(chips_neogeo_audiobios)},
    {"cslot1:audiocpu", 196608, 0, chips_lasthope_cslot1_audiocpu, N(chips_lasthope_cslot1_audiocpu)},
    {"cslot1:ymsnd:adpcma", 6291456, 0, chips_lasthope_cslot1_ymsnd_adpcma, N(chips_lasthope_cslot1_ymsnd_adpcma)},
    {"cslot1:sprites", 16777216, 0, chips_lasthope_cslot1_sprites, N(chips_lasthope_cslot1_sprites)},
};
const RomGame neogeo_games[] = {
    {"neogeo", NULL, "mv6f", "neogeo_mvs6", "empty_init", "ROT0", "Neo-Geo MV-6F", regions_neogeo, N(regions_neogeo), bios_neogeo, 31, 1},
    {"ng_mv4f", "neogeo", "mv4f", "neogeo_mvs", "empty_init", "ROT0", "Neo-Geo MV-4F", regions_neogeo, N(regions_neogeo), bios_neogeo, 31, 1},
    {"ng_mv2f", "neogeo", "mv2f", "neogeo_mvs", "empty_init", "ROT0", "Neo-Geo MV-2F", regions_neogeo, N(regions_neogeo), bios_neogeo, 31, 1},
    {"ng_mv1", "neogeo", "mv1", "neogeo", "empty_init", "ROT0", "Neo-Geo MV-1", regions_neogeo, N(regions_neogeo), bios_neogeo, 31, 1},
    {"ng_mv1f", "ng_mv1", "mv1f", "neogeo", "empty_init", "ROT0", "Neo-Geo MV-1F", regions_neogeo, N(regions_neogeo), bios_neogeo, 31, 1},
    {"ng_mv1fz", "ng_mv1", "mv1fz", "neogeo", "empty_init", "ROT0", "Neo-Geo MV-1FZ", regions_neogeo, N(regions_neogeo), bios_neogeo, 31, 1},
    {"aes", NULL, "aes_ntsc", "aes", "empty_init", "ROT0", "Neo-Geo AES (NTSC)", regions_aes, N(regions_aes), bios_aes, 14, 1},
    {"nam1975", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "NAM-1975 (NGM-001 ~ NGH-001)", regions_nam1975, N(regions_nam1975), bios_neogeo, 31, 1},
    {"bstars", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Baseball Stars Professional (NGM-002)", regions_bstars, N(regions_bstars), bios_neogeo, 31, 1},
    {"bstarsh", "bstars", "neobase", "neogeo", "empty_init", "ROT0", "Baseball Stars Professional (NGH-002)", regions_bstarsh, N(regions_bstarsh), bios_neogeo, 31, 1},
    {"tpgolf", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Top Player's Golf (NGM-003 ~ NGH-003)", regions_tpgolf, N(regions_tpgolf), bios_neogeo, 31, 1},
    {"mahretsu", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Mahjong Kyo Retsuden (NGM-004 ~ NGH-004)", regions_mahretsu, N(regions_mahretsu), bios_neogeo, 31, 1},
    {"ridhero", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Riding Hero (NGM-006 ~ NGH-006)", regions_ridhero, N(regions_ridhero), bios_neogeo, 31, 1},
    {"ridheroh", "ridhero", "neobase", "neogeo", "empty_init", "ROT0", "Riding Hero (set 2)", regions_ridheroh, N(regions_ridheroh), bios_neogeo, 31, 1},
    {"alpham2", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Alpha Mission II / ASO II - Last Guardian (NGM-007 ~ NGH-007)", regions_alpham2, N(regions_alpham2), bios_neogeo, 31, 1},
    {"alpham2p", "alpham2", "neobase", "neogeo", "empty_init", "ROT0", "Alpha Mission II / ASO II - Last Guardian (prototype)", regions_alpham2p, N(regions_alpham2p), bios_neogeo, 31, 1},
    {"cyberlip", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Cyber-Lip (NGM-010)", regions_cyberlip, N(regions_cyberlip), bios_neogeo, 31, 1},
    {"superspy", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "The Super Spy (NGM-011 ~ NGH-011)", regions_superspy, N(regions_superspy), bios_neogeo, 31, 1},
    {"mutnat", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Mutation Nation (NGM-014 ~ NGH-014)", regions_mutnat, N(regions_mutnat), bios_neogeo, 31, 1},
    {"kotm", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "King of the Monsters (set 1)", regions_kotm, N(regions_kotm), bios_neogeo, 31, 1},
    {"kotmh", "kotm", "neobase", "neogeo", "empty_init", "ROT0", "King of the Monsters (set 2)", regions_kotmh, N(regions_kotmh), bios_neogeo, 31, 1},
    {"sengoku", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Sengoku / Sengoku Denshou (NGM-017 ~ NGH-017)", regions_sengoku, N(regions_sengoku), bios_neogeo, 31, 1},
    {"sengokuh", "sengoku", "neobase", "neogeo", "empty_init", "ROT0", "Sengoku / Sengoku Denshou (NGH-017, US)", regions_sengokuh, N(regions_sengokuh), bios_neogeo, 31, 1},
    {"burningf", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Burning Fight (NGM-018 ~ NGH-018)", regions_burningf, N(regions_burningf), bios_neogeo, 31, 1},
    {"burningfh", "burningf", "neobase", "neogeo", "empty_init", "ROT0", "Burning Fight (NGH-018, US)", regions_burningfh, N(regions_burningfh), bios_neogeo, 31, 1},
    {"burningfpa", "burningf", "neobase", "neogeo", "empty_init", "ROT0", "Burning Fight (prototype, near final, ver 23.3, 910326)", regions_burningfpa, N(regions_burningfpa), bios_neogeo, 31, 1},
    {"burningfpb", "burningf", "neobase", "neogeo", "empty_init", "ROT0", "Burning Fight (prototype, newer, V07)", regions_burningfpb, N(regions_burningfpb), bios_neogeo, 31, 1},
    {"burningfp", "burningf", "neobase", "neogeo", "empty_init", "ROT0", "Burning Fight (prototype, older)", regions_burningfp, N(regions_burningfp), bios_neogeo, 31, 1},
    {"lbowling", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "League Bowling (NGM-019 ~ NGH-019)", regions_lbowling, N(regions_lbowling), bios_neogeo, 31, 1},
    {"gpilots", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Ghost Pilots (NGM-020 ~ NGH-020)", regions_gpilots, N(regions_gpilots), bios_neogeo, 31, 1},
    {"gpilotsh", "gpilots", "neobase", "neogeo", "empty_init", "ROT0", "Ghost Pilots (NGH-020, US)", regions_gpilotsh, N(regions_gpilotsh), bios_neogeo, 31, 1},
    {"gpilotsp", "gpilots", "neobase", "neogeo", "empty_init", "ROT0", "Ghost Pilots (prototype)", regions_gpilotsp, N(regions_gpilotsp), bios_neogeo, 31, 1},
    {"joyjoy", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Puzzled / Joy Joy Kid (NGM-021 ~ NGH-021)", regions_joyjoy, N(regions_joyjoy), bios_neogeo, 31, 1},
    {"quizdais", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Quiz Daisousa Sen - The Last Count Down (NGM-023 ~ NGH-023)", regions_quizdais, N(regions_quizdais), bios_neogeo, 31, 1},
    {"quizdaisk", "quizdais", "neobase", "neogeo", "empty_init", "ROT0", "Quiz Salibtamjeong - The Last Count Down (Korean localized Quiz Daisousa Sen)", regions_quizdaisk, N(regions_quizdaisk), bios_neogeo, 31, 1},
    {"lresort", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Last Resort", regions_lresort, N(regions_lresort), bios_neogeo, 31, 1},
    {"lresortp", "lresort", "neobase", "neogeo", "empty_init", "ROT0", "Last Resort (prototype)", regions_lresortp, N(regions_lresortp), bios_neogeo, 31, 1},
    {"eightman", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Eight Man (NGM-025 ~ NGH-025)", regions_eightman, N(regions_eightman), bios_neogeo, 31, 1},
    {"legendos", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Legend of Success Joe / Ashita no Joe Densetsu", regions_legendos, N(regions_legendos), bios_neogeo, 31, 1},
    {"2020bb", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "2020 Super Baseball (set 1)", regions_2020bb, N(regions_2020bb), bios_neogeo, 31, 1},
    {"2020bba", "2020bb", "neobase", "neogeo", "empty_init", "ROT0", "2020 Super Baseball (set 2)", regions_2020bba, N(regions_2020bba), bios_neogeo, 31, 1},
    {"2020bbh", "2020bb", "neobase", "neogeo", "empty_init", "ROT0", "2020 Super Baseball (set 3)", regions_2020bbh, N(regions_2020bbh), bios_neogeo, 31, 1},
    {"socbrawl", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Soccer Brawl (NGM-031)", regions_socbrawl, N(regions_socbrawl), bios_neogeo, 31, 1},
    {"socbrawlh", "socbrawl", "neobase", "neogeo", "empty_init", "ROT0", "Soccer Brawl (NGH-031)", regions_socbrawlh, N(regions_socbrawlh), bios_neogeo, 31, 1},
    {"fatfury1", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Fatal Fury - King of Fighters / Garou Densetsu - Shukumei no Tatakai (NGM-033 ~ NGH-033)", regions_fatfury1, N(regions_fatfury1), bios_neogeo, 31, 1},
    {"roboarmy", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Robo Army", regions_roboarmy, N(regions_roboarmy), bios_neogeo, 31, 1},
    {"roboarmya", "roboarmy", "neobase", "neogeo", "empty_init", "ROT0", "Robo Army (NGM-032 ~ NGH-032)", regions_roboarmya, N(regions_roboarmya), bios_neogeo, 31, 1},
    {"fbfrenzy", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Football Frenzy (NGM-034 ~ NGH-034)", regions_fbfrenzy, N(regions_fbfrenzy), bios_neogeo, 31, 1},
    {"kotm2", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "King of the Monsters 2 - The Next Thing (NGM-039 ~ NGH-039)", regions_kotm2, N(regions_kotm2), bios_neogeo, 31, 1},
    {"kotm2a", "kotm2", "neobase", "neogeo", "empty_init", "ROT0", "King of the Monsters 2 - The Next Thing (older)", regions_kotm2a, N(regions_kotm2a), bios_neogeo, 31, 1},
    {"kotm2p", "kotm2", "neobase", "neogeo", "empty_init", "ROT0", "King of the Monsters 2 - The Next Thing (prototype)", regions_kotm2p, N(regions_kotm2p), bios_neogeo, 31, 1},
    {"sengoku2", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Sengoku 2 / Sengoku Denshou 2", regions_sengoku2, N(regions_sengoku2), bios_neogeo, 31, 1},
    {"bstars2", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Baseball Stars 2", regions_bstars2, N(regions_bstars2), bios_neogeo, 31, 1},
    {"quizdai2", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Quiz Meitantei Neo & Geo - Quiz Daisousa Sen part 2 (NGM-042 ~ NGH-042)", regions_quizdai2, N(regions_quizdai2), bios_neogeo, 31, 1},
    {"3countb", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "3 Count Bout / Fire Suplex (NGM-043 ~ NGH-043)", regions_3countb, N(regions_3countb), bios_neogeo, 31, 1},
    {"aof", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Art of Fighting / Ryuuko no Ken (NGM-044 ~ NGH-044)", regions_aof, N(regions_aof), bios_neogeo, 31, 1},
    {"samsho", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Samurai Shodown / Samurai Spirits (NGM-045)", regions_samsho, N(regions_samsho), bios_neogeo, 31, 1},
    {"samshoh", "samsho", "neobase", "neogeo", "empty_init", "ROT0", "Samurai Shodown / Samurai Spirits (NGH-045)", regions_samshoh, N(regions_samshoh), bios_neogeo, 31, 1},
    {"tophuntr", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Top Hunter - Roddy & Cathy (NGM-046)", regions_tophuntr, N(regions_tophuntr), bios_neogeo, 31, 1},
    {"tophuntrh", "tophuntr", "neobase", "neogeo", "empty_init", "ROT0", "Top Hunter - Roddy & Cathy (NGH-046)", regions_tophuntrh, N(regions_tophuntrh), bios_neogeo, 31, 1},
    {"fatfury2", "neogeo", "fatfur2", "neogeo", "empty_init", "ROT0", "Fatal Fury 2 / Garou Densetsu 2 - Arata-naru Tatakai (NGM-047 ~ NGH-047)", regions_fatfury2, N(regions_fatfury2), bios_neogeo, 31, 1},
    {"ssideki", "neogeo", "fatfur2", "neogeo", "empty_init", "ROT0", "Super Sidekicks / Tokuten Ou", regions_ssideki, N(regions_ssideki), bios_neogeo, 31, 1},
    {"kof94", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "The King of Fighters '94 (NGM-055 ~ NGH-055)", regions_kof94, N(regions_kof94), bios_neogeo, 31, 1},
    {"aof2", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Art of Fighting 2 / Ryuuko no Ken 2 (NGM-056)", regions_aof2, N(regions_aof2), bios_neogeo, 31, 1},
    {"aof2a", "aof2", "neobase", "neogeo", "empty_init", "ROT0", "Art of Fighting 2 / Ryuuko no Ken 2 (NGH-056)", regions_aof2a, N(regions_aof2a), bios_neogeo, 31, 1},
    {"fatfursp", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Fatal Fury Special / Garou Densetsu Special (NGM-058 ~ NGH-058, set 1)", regions_fatfursp, N(regions_fatfursp), bios_neogeo, 31, 1},
    {"fatfurspa", "fatfursp", "neobase", "neogeo", "empty_init", "ROT0", "Fatal Fury Special / Garou Densetsu Special (NGM-058 ~ NGH-058, set 2)", regions_fatfurspa, N(regions_fatfurspa), bios_neogeo, 31, 1},
    {"savagere", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Savage Reign / Fu'un Mokushiroku - Kakutou Sousei", regions_savagere, N(regions_savagere), bios_neogeo, 31, 1},
    {"ssideki2", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Super Sidekicks 2 - The World Championship / Tokuten Ou 2 - Real Fight Football (NGM-061 ~ NGH-061)", regions_ssideki2, N(regions_ssideki2), bios_neogeo, 31, 1},
    {"samsho2", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Samurai Shodown II / Shin Samurai Spirits - Haohmaru Jigokuhen (NGM-063 ~ NGH-063)", regions_samsho2, N(regions_samsho2), bios_neogeo, 31, 1},
    {"samsho2k", "samsho2", "neobase", "neogeo", "empty_init", "ROT0", "Saulabi Spirits / Jin Saulabi Tu Hon (Korean release of Samurai Shodown II, set 1)", regions_samsho2k, N(regions_samsho2k), bios_neogeo, 31, 1},
    {"samsho2ka", "samsho2", "neobase", "neogeo", "empty_init", "ROT0", "Saulabi Spirits / Jin Saulabi Tu Hon (Korean release of Samurai Shodown II, set 2)", regions_samsho2ka, N(regions_samsho2ka), bios_neogeo, 31, 1},
    {"fatfury3", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Fatal Fury 3 - Road to the Final Victory / Garou Densetsu 3 - Haruka-naru Tatakai (NGM-069 ~ NGH-069)", regions_fatfury3, N(regions_fatfury3), bios_neogeo, 31, 1},
    {"ssideki3", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Super Sidekicks 3 - The Next Glory / Tokuten Ou 3 - Eikou e no Chousen", regions_ssideki3, N(regions_ssideki3), bios_neogeo, 31, 1},
    {"kof95", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "The King of Fighters '95 (NGM-084)", regions_kof95, N(regions_kof95), bios_neogeo, 31, 1},
    {"kof95a", "kof95", "neobase", "neogeo", "empty_init", "ROT0", "The King of Fighters '95 (NGM-084, alt board)", regions_kof95a, N(regions_kof95a), bios_neogeo, 31, 1},
    {"kof95h", "kof95", "neobase", "neogeo", "empty_init", "ROT0", "The King of Fighters '95 (NGH-084)", regions_kof95h, N(regions_kof95h), bios_neogeo, 31, 1},
    {"samsho3", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Samurai Shodown III / Samurai Spirits - Zankurou Musouken (NGM-087)", regions_samsho3, N(regions_samsho3), bios_neogeo, 31, 1},
    {"samsho3h", "samsho3", "neobase", "neogeo", "empty_init", "ROT0", "Samurai Shodown III / Samurai Spirits - Zankurou Musouken (NGH-087)", regions_samsho3h, N(regions_samsho3h), bios_neogeo, 31, 1},
    {"fswords", "samsho3", "neobase", "neogeo", "empty_init", "ROT0", "Fighters Swords (Korean release of Samurai Shodown III)", regions_fswords, N(regions_fswords), bios_neogeo, 31, 1},
    {"rbff1", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Real Bout Fatal Fury / Real Bout Garou Densetsu (NGM-095 ~ NGH-095)", regions_rbff1, N(regions_rbff1), bios_neogeo, 31, 1},
    {"rbff1a", "rbff1", "neobase", "neogeo", "empty_init", "ROT0", "Real Bout Fatal Fury / Real Bout Garou Densetsu (bug fix revision)", regions_rbff1a, N(regions_rbff1a), bios_neogeo, 31, 1},
    {"rbff1k", "rbff1", "neobase", "neogeo", "empty_init", "ROT0", "Real Bout Fatal Fury / Real Bout Garou Densetsu (Korean release)", regions_rbff1k, N(regions_rbff1k), bios_neogeo, 31, 1},
    {"rbff1ka", "rbff1", "neobase", "neogeo", "empty_init", "ROT0", "Real Bout Fatal Fury / Real Bout Garou Densetsu (Korean release, bug fix revision)", regions_rbff1ka, N(regions_rbff1ka), bios_neogeo, 31, 1},
    {"aof3", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Art of Fighting 3 - The Path of the Warrior / Art of Fighting - Ryuuko no Ken Gaiden", regions_aof3, N(regions_aof3), bios_neogeo, 31, 1},
    {"aof3k", "aof3", "neobase", "neogeo", "empty_init", "ROT0", "Art of Fighting 3 - The Path of the Warrior (Korean release)", regions_aof3k, N(regions_aof3k), bios_neogeo, 31, 1},
    {"kof96", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "The King of Fighters '96 (NGM-214)", regions_kof96, N(regions_kof96), bios_neogeo, 31, 1},
    {"kof96a", "kof96", "neobase", "neogeo", "empty_init", "ROT0", "The King of Fighters '96 (bug fix revision)", regions_kof96a, N(regions_kof96a), bios_neogeo, 31, 1},
    {"kof96h", "kof96", "neobase", "neogeo", "empty_init", "ROT0", "The King of Fighters '96 (NGH-214)", regions_kof96h, N(regions_kof96h), bios_neogeo, 31, 1},
    {"ssideki4", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "The Ultimate 11 - The SNK Football Championship / Tokuten Ou - Honoo no Libero", regions_ssideki4, N(regions_ssideki4), bios_neogeo, 31, 1},
    {"kizuna", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Kizuna Encounter - Super Tag Battle / Fu'un Super Tag Battle", regions_kizuna, N(regions_kizuna), bios_neogeo, 31, 1},
    {"kizuna4p", "kizuna", "kizuna4p", "kizuna4p", "empty_init", "ROT0", "Kizuna Encounter - Super Tag Battle 4 Way Battle Version / Fu'un Super Tag Battle Special Version", regions_kizuna4p, N(regions_kizuna4p), bios_kizuna4p, 2, 1},
    {"samsho4", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Samurai Shodown IV - Amakusa's Revenge / Samurai Spirits - Amakusa Kourin (NGM-222 ~ NGH-222)", regions_samsho4, N(regions_samsho4), bios_neogeo, 31, 1},
    {"samsho4k", "samsho4", "neobase", "neogeo", "empty_init", "ROT0", "Paewang Jeonseol / Legend of a Warrior (Korean censored Samurai Shodown IV)", regions_samsho4k, N(regions_samsho4k), bios_neogeo, 31, 1},
    {"rbffspec", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Real Bout Fatal Fury Special / Real Bout Garou Densetsu Special", regions_rbffspec, N(regions_rbffspec), bios_neogeo, 31, 1},
    {"rbffspeck", "rbffspec", "neobase", "neogeo", "empty_init", "ROT0", "Real Bout Fatal Fury Special / Real Bout Garou Densetsu Special (Korean release)", regions_rbffspeck, N(regions_rbffspeck), bios_neogeo, 31, 1},
    {"kof97", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "The King of Fighters '97 (NGM-2320)", regions_kof97, N(regions_kof97), bios_neogeo, 31, 1},
    {"kof97h", "kof97", "neobase", "neogeo", "empty_init", "ROT0", "The King of Fighters '97 (NGH-2320)", regions_kof97h, N(regions_kof97h), bios_neogeo, 31, 1},
    {"kof97k", "kof97", "neobase", "neogeo", "empty_init", "ROT0", "The King of Fighters '97 (Korean release)", regions_kof97k, N(regions_kof97k), bios_neogeo, 31, 1},
    {"kof97pls", "kof97", "neobase", "neogeo", "empty_init", "ROT0", "The King of Fighters '97 Plus (bootleg)", regions_kof97pls, N(regions_kof97pls), bios_neogeo, 31, 1},
    {"kof97oro", "kof97", "kof97oro", "neogeo", "empty_init", "ROT0", "The King of Fighters '97 Chongchu Jianghu Plus 2003 (bootleg)", regions_kof97oro, N(regions_kof97oro), bios_neogeo, 31, 1},
    {"kog", "kof97", "kog", "neogeo", "empty_init", "ROT0", "King of Gladiator (bootleg of The King of Fighters '97)", regions_kog, N(regions_kog), bios_neogeo, 31, 1},
    {"lastblad", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "The Last Blade / Bakumatsu Roman - Gekka no Kenshi (NGM-2340)", regions_lastblad, N(regions_lastblad), bios_neogeo, 31, 1},
    {"lastbladh", "lastblad", "neobase", "neogeo", "empty_init", "ROT0", "The Last Blade / Bakumatsu Roman - Gekka no Kenshi (NGH-2340)", regions_lastbladh, N(regions_lastbladh), bios_neogeo, 31, 1},
    {"lastsold", "lastblad", "neobase", "neogeo", "empty_init", "ROT0", "The Last Soldier (Korean release of The Last Blade)", regions_lastsold, N(regions_lastsold), bios_neogeo, 31, 1},
    {"irrmaze", "neogeo", "irrmaze", "neogeo", "empty_init", "ROT0", "The Irritating Maze / Ultra Denryu Iraira Bou", regions_irrmaze, N(regions_irrmaze), bios_irrmaze, 10, 1},
    {"rbff2", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Real Bout Fatal Fury 2 - The Newcomers / Real Bout Garou Densetsu 2 - The Newcomers (NGM-2400)", regions_rbff2, N(regions_rbff2), bios_neogeo, 31, 1},
    {"rbff2h", "rbff2", "neobase", "neogeo", "empty_init", "ROT0", "Real Bout Fatal Fury 2 - The Newcomers / Real Bout Garou Densetsu 2 - The Newcomers (NGH-2400)", regions_rbff2h, N(regions_rbff2h), bios_neogeo, 31, 1},
    {"rbff2k", "rbff2", "neobase", "neogeo", "empty_init", "ROT0", "Real Bout Fatal Fury 2 - The Newcomers (Korean release)", regions_rbff2k, N(regions_rbff2k), bios_neogeo, 31, 1},
    {"mslug2", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Metal Slug 2 - Super Vehicle-001/II (NGM-2410 ~ NGH-2410)", regions_mslug2, N(regions_mslug2), bios_neogeo, 31, 1},
    {"mslug2t", "mslug2", "neobase", "neogeo", "empty_init", "ROT0", "Metal Slug 2 Turbo (NGM-9410) (hack)", regions_mslug2t, N(regions_mslug2t), bios_neogeo, 31, 1},
    {"kof98", "neogeo", "kof98", "neogeo", "empty_init", "ROT0", "The King of Fighters '98 - The Slugfest / King of Fighters '98 - Dream Match Never Ends (NGM-2420)", regions_kof98, N(regions_kof98), bios_neogeo, 31, 1},
    {"kof98a", "kof98", "kof98", "neogeo", "empty_init", "ROT0", "The King of Fighters '98 - The Slugfest / King of Fighters '98 - Dream Match Never Ends (NGM-2420, alt board)", regions_kof98a, N(regions_kof98a), bios_neogeo, 31, 1},
    {"kof98k", "kof98", "kof98", "neogeo", "empty_init", "ROT0", "The King of Fighters '98 - The Slugfest / King of Fighters '98 - Dream Match Never Ends (Korean board, set 1)", regions_kof98k, N(regions_kof98k), bios_neogeo, 31, 1},
    {"kof98ka", "kof98", "kof98", "neogeo", "empty_init", "ROT0", "The King of Fighters '98 - The Slugfest / King of Fighters '98 - Dream Match Never Ends (Korean board, set 2)", regions_kof98ka, N(regions_kof98ka), bios_neogeo, 31, 1},
    {"kof98h", "kof98", "neobase", "neogeo", "empty_init", "ROT0", "The King of Fighters '98 - The Slugfest / King of Fighters '98 - Dream Match Never Ends (NGH-2420)", regions_kof98h, N(regions_kof98h), bios_neogeo, 31, 1},
    {"lastbld2", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "The Last Blade 2 / Bakumatsu Roman - Dai Ni Maku Gekka no Kenshi (NGM-2430 ~ NGH-2430)", regions_lastbld2, N(regions_lastbld2), bios_neogeo, 31, 1},
    {"neocup98", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Neo-Geo Cup '98 - The Road to the Victory", regions_neocup98, N(regions_neocup98), bios_neogeo, 31, 1},
    {"mslugx", "neogeo", "mslugx", "neogeo", "empty_init", "ROT0", "Metal Slug X - Super Vehicle-001 (NGM-2500 ~ NGH-2500)", regions_mslugx, N(regions_mslugx), bios_neogeo, 31, 1},
    {"kof99", "neogeo", "kof99", "neogeo", "empty_init", "ROT0", "The King of Fighters '99 - Millennium Battle (NGM-2510)", regions_kof99, N(regions_kof99), bios_neogeo, 31, 1},
    {"kof99h", "kof99", "kof99", "neogeo", "empty_init", "ROT0", "The King of Fighters '99 - Millennium Battle (NGH-2510)", regions_kof99h, N(regions_kof99h), bios_neogeo, 31, 1},
    {"kof99e", "kof99", "kof99", "neogeo", "empty_init", "ROT0", "The King of Fighters '99 - Millennium Battle (earlier)", regions_kof99e, N(regions_kof99e), bios_neogeo, 31, 1},
    {"kof99k", "kof99", "kof99", "neogeo", "empty_init", "ROT0", "The King of Fighters '99 - Millennium Battle (Korean release)", regions_kof99k, N(regions_kof99k), bios_neogeo, 31, 1},
    {"kof99ka", "kof99", "kof99k", "neogeo", "empty_init", "ROT0", "The King of Fighters '99 - Millennium Battle (Korean release, non-encrypted program)", regions_kof99ka, N(regions_kof99ka), bios_neogeo, 31, 1},
    {"kof99p", "kof99", "neobase", "neogeo", "empty_init", "ROT0", "The King of Fighters '99 - Millennium Battle (prototype)", regions_kof99p, N(regions_kof99p), bios_neogeo, 31, 1},
    {"garou", "neogeo", "garou", "neogeo", "empty_init", "ROT0", "Garou - Mark of the Wolves (NGM-2530)", regions_garou, N(regions_garou), bios_neogeo, 31, 1},
    {"garouh", "garou", "garouh", "neogeo", "empty_init", "ROT0", "Garou - Mark of the Wolves (NGM-2530 ~ NGH-2530)", regions_garouh, N(regions_garouh), bios_neogeo, 31, 1},
    {"garouha", "garou", "garou", "neogeo", "empty_init", "ROT0", "Garou - Mark of the Wolves (NGH-2530)", regions_garouha, N(regions_garouha), bios_neogeo, 31, 1},
    {"garoup", "garou", "neobase", "neogeo", "empty_init", "ROT0", "Garou - Mark of the Wolves (prototype)", regions_garoup, N(regions_garoup), bios_neogeo, 31, 1},
    {"garoubl", "garou", "garoubl", "neogeo", "empty_init", "ROT0", "Garou - Mark of the Wolves (bootleg)", regions_garoubl, N(regions_garoubl), bios_neogeo, 31, 1},
    {"mslug3", "neogeo", "mslug3", "neogeo", "empty_init", "ROT0", "Metal Slug 3 (NGM-2560)", regions_mslug3, N(regions_mslug3), bios_neogeo, 31, 1},
    {"mslug3a", "mslug3", "mslug3a", "neogeo", "empty_init", "ROT0", "Metal Slug 3 (NGM-2560, earlier)", regions_mslug3a, N(regions_mslug3a), bios_neogeo, 31, 1},
    {"mslug3h", "mslug3", "mslug3h", "neogeo", "empty_init", "ROT0", "Metal Slug 3 (NGH-2560)", regions_mslug3h, N(regions_mslug3h), bios_neogeo, 31, 1},
    {"mslug3b6", "mslug3", "mslug3b6", "neogeo", "empty_init", "ROT0", "Metal Slug 6 (bootleg of Metal Slug 3)", regions_mslug3b6, N(regions_mslug3b6), bios_neogeo, 31, 1},
    {"kof2000", "neogeo", "kof2000", "neogeo", "empty_init", "ROT0", "The King of Fighters 2000 (NGM-2570 ~ NGH-2570)", regions_kof2000, N(regions_kof2000), bios_neogeo, 31, 1},
    {"kof2000n", "kof2000", "kof2000n", "neogeo", "empty_init", "ROT0", "The King of Fighters 2000 (not encrypted)", regions_kof2000n, N(regions_kof2000n), bios_neogeo, 31, 1},
    {"zupapa", "neogeo", "zupapa", "neogeo", "empty_init", "ROT0", "Zupapa!", regions_zupapa, N(regions_zupapa), bios_neogeo, 31, 1},
    {"sengoku3", "neogeo", "sengoku3", "neogeo", "empty_init", "ROT0", "Sengoku 3 / Sengoku Densho 2001 (set 1)", regions_sengoku3, N(regions_sengoku3), bios_neogeo, 31, 1},
    {"sengoku3a", "sengoku3", "sengoku3", "neogeo", "empty_init", "ROT0", "Sengoku 3 / Sengoku Densho 2001 (set 2)", regions_sengoku3a, N(regions_sengoku3a), bios_neogeo, 31, 1},
    {"kof2001", "neogeo", "kof2001", "neogeo", "empty_init", "ROT0", "The King of Fighters 2001 (NGM-262?)", regions_kof2001, N(regions_kof2001), bios_neogeo, 31, 1},
    {"kof2001h", "kof2001", "kof2001", "neogeo", "empty_init", "ROT0", "The King of Fighters 2001 (NGH-2621)", regions_kof2001h, N(regions_kof2001h), bios_neogeo, 31, 1},
    {"cthd2003", "kof2001", "cthd2k3", "neogeo", "empty_init", "ROT0", "Crouching Tiger Hidden Dragon 2003 (hack of The King of Fighters 2001)", regions_cthd2003, N(regions_cthd2003), bios_neogeo, 31, 1},
    {"ct2k3sp", "kof2001", "ct2k3sp", "neogeo", "empty_init", "ROT0", "Crouching Tiger Hidden Dragon 2003 Super Plus (hack of The King of Fighters 2001)", regions_ct2k3sp, N(regions_ct2k3sp), bios_neogeo, 31, 1},
    {"ct2k3sa", "kof2001", "ct2k3sa", "neogeo", "empty_init", "ROT0", "Crouching Tiger Hidden Dragon 2003 Super Plus (hack of The King of Fighters 2001, alternate)", regions_ct2k3sa, N(regions_ct2k3sa), bios_neogeo, 31, 1},
    {"kof2002", "neogeo", "kof2002", "neogeo", "empty_init", "ROT0", "The King of Fighters 2002 (NGM-2650 ~ NGH-2650)", regions_kof2002, N(regions_kof2002), bios_neogeo, 31, 1},
    {"kof2002b", "kof2002", "kof2002b", "neogeo", "empty_init", "ROT0", "The King of Fighters 2002 (bootleg)", regions_kof2002b, N(regions_kof2002b), bios_neogeo, 31, 1},
    {"kf2k2pls", "kof2002", "kf2k2pls", "neogeo", "empty_init", "ROT0", "The King of Fighters 2002 Plus (bootleg set 1)", regions_kf2k2pls, N(regions_kf2k2pls), bios_neogeo, 31, 1},
    {"kf2k2pla", "kof2002", "kf2k2pls", "neogeo", "empty_init", "ROT0", "The King of Fighters 2002 Plus (bootleg set 2)", regions_kf2k2pla, N(regions_kf2k2pla), bios_neogeo, 31, 1},
    {"kf2k2mp", "kof2002", "kf2k2mp", "neogeo", "empty_init", "ROT0", "The King of Fighters 2002 Magic Plus (bootleg)", regions_kf2k2mp, N(regions_kf2k2mp), bios_neogeo, 31, 1},
    {"kf2k2mp2", "kof2002", "kf2k2mp2", "neogeo", "empty_init", "ROT0", "The King of Fighters 2002 Magic Plus II (bootleg)", regions_kf2k2mp2, N(regions_kf2k2mp2), bios_neogeo, 31, 1},
    {"kof10th", "kof2002", "kof10th", "neogeo", "empty_init", "ROT0", "The King of Fighters 10th Anniversary (bootleg of The King of Fighters 2002)", regions_kof10th, N(regions_kof10th), bios_neogeo, 31, 1},
    {"kf10thep", "kof2002", "kf10thep", "neogeo", "empty_init", "ROT0", "The King of Fighters 10th Anniversary Extra Plus (bootleg of The King of Fighters 2002)", regions_kf10thep, N(regions_kf10thep), bios_neogeo, 31, 1},
    {"kf2k5uni", "kof2002", "kf2k5uni", "neogeo", "empty_init", "ROT0", "The King of Fighters 10th Anniversary 2005 Unique (bootleg of The King of Fighters 2002)", regions_kf2k5uni, N(regions_kf2k5uni), bios_neogeo, 31, 1},
    {"kof2k4se", "kof2002", "kof2k4se", "neogeo", "empty_init", "ROT0", "The King of Fighters Special Edition 2004 (bootleg of The King of Fighters 2002)", regions_kof2k4se, N(regions_kof2k4se), bios_neogeo, 31, 1},
    {"mslug5", "neogeo", "mslug5", "neogeo", "empty_init", "ROT0", "Metal Slug 5 (NGM-2680)", regions_mslug5, N(regions_mslug5), bios_neogeo, 31, 1},
    {"mslug5h", "mslug5", "mslug5", "neogeo", "empty_init", "ROT0", "Metal Slug 5 (NGH-2680)", regions_mslug5h, N(regions_mslug5h), bios_neogeo, 31, 1},
    {"ms5plus", "mslug5", "ms5plus", "neogeo", "empty_init", "ROT0", "Metal Slug 5 Plus (bootleg)", regions_ms5plus, N(regions_ms5plus), bios_neogeo, 31, 1},
    {"mslug5b", "mslug5", "mslug5b", "neogeo", "empty_init", "ROT0", "Metal Slug 5 (bootleg)", regions_mslug5b, N(regions_mslug5b), bios_neogeo, 31, 1},
    {"svc", "neogeo", "svc", "neogeo", "empty_init", "ROT0", "SNK vs. Capcom - SVC Chaos (NGM-2690 ~ NGH-2690)", regions_svc, N(regions_svc), bios_neogeo, 31, 1},
    {"svcboot", "svc", "svcboot", "neogeo", "empty_init", "ROT0", "SNK vs. Capcom - SVC Chaos (bootleg)", regions_svcboot, N(regions_svcboot), bios_neogeo, 31, 1},
    {"svcplus", "svc", "svcplus", "neogeo", "empty_init", "ROT0", "SNK vs. Capcom - SVC Chaos Plus (bootleg set 1)", regions_svcplus, N(regions_svcplus), bios_neogeo, 31, 1},
    {"svcplusa", "svc", "svcplusa", "neogeo", "empty_init", "ROT0", "SNK vs. Capcom - SVC Chaos Plus (bootleg set 2)", regions_svcplusa, N(regions_svcplusa), bios_neogeo, 31, 1},
    {"svcsplus", "svc", "svcsplus", "neogeo", "empty_init", "ROT0", "SNK vs. Capcom - SVC Chaos Super Plus (bootleg)", regions_svcsplus, N(regions_svcsplus), bios_neogeo, 31, 1},
    {"samsho5", "neogeo", "samsho5", "neogeo", "empty_init", "ROT0", "Samurai Shodown V / Samurai Spirits Zero (NGM-2700, set 1)", regions_samsho5, N(regions_samsho5), bios_neogeo, 31, 1},
    {"samsho5a", "samsho5", "samsho5", "neogeo", "empty_init", "ROT0", "Samurai Shodown V / Samurai Spirits Zero (NGM-2700, set 2)", regions_samsho5a, N(regions_samsho5a), bios_neogeo, 31, 1},
    {"samsho5h", "samsho5", "samsho5", "neogeo", "empty_init", "ROT0", "Samurai Shodown V / Samurai Spirits Zero (NGH-2700)", regions_samsho5h, N(regions_samsho5h), bios_neogeo, 31, 1},
    {"samsho5b", "samsho5", "samsho5b", "neogeo", "empty_init", "ROT0", "Samurai Shodown V / Samurai Spirits Zero (bootleg)", regions_samsho5b, N(regions_samsho5b), bios_neogeo, 31, 1},
    {"kof2003", "neogeo", "kof2003", "neogeo", "empty_init", "ROT0", "The King of Fighters 2003 (NGM-2710, Export)", regions_kof2003, N(regions_kof2003), bios_neogeo, 31, 1},
    {"kof2003h", "kof2003", "kof2003h", "neogeo", "empty_init", "ROT0", "The King of Fighters 2003 (NGH-2710)", regions_kof2003h, N(regions_kof2003h), bios_neogeo, 31, 1},
    {"kf2k3bl", "kof2003", "kf2k3bl", "neogeo", "empty_init", "ROT0", "The King of Fighters 2003 (bootleg set 1)", regions_kf2k3bl, N(regions_kf2k3bl), bios_neogeo, 31, 1},
    {"kf2k3bla", "kof2003", "kf2k3pl", "neogeo", "empty_init", "ROT0", "The King of Fighters 2003 (bootleg set 2)", regions_kf2k3bla, N(regions_kf2k3bla), bios_neogeo, 31, 1},
    {"kf2k3pl", "kof2003", "kf2k3pl", "neogeo", "empty_init", "ROT0", "The King of Fighters 2004 Plus / Hero (bootleg of The King of Fighters 2003)", regions_kf2k3pl, N(regions_kf2k3pl), bios_neogeo, 31, 1},
    {"kf2k3upl", "kof2003", "kf2k3upl", "neogeo", "empty_init", "ROT0", "The King of Fighters 2004 Ultra Plus (bootleg of The King of Fighters 2003)", regions_kf2k3upl, N(regions_kf2k3upl), bios_neogeo, 31, 1},
    {"samsh5sp", "neogeo", "samsh5sp", "neogeo", "empty_init", "ROT0", "Samurai Shodown V Special / Samurai Spirits Zero Special (NGM-2720)", regions_samsh5sp, N(regions_samsh5sp), bios_neogeo, 31, 1},
    {"samsh5sph", "samsh5sp", "samsh5sp", "neogeo", "empty_init", "ROT0", "Samurai Shodown V Special / Samurai Spirits Zero Special (NGH-2720, 2nd release, less censored)", regions_samsh5sph, N(regions_samsh5sph), bios_neogeo, 31, 1},
    {"samsh5spho", "samsh5sp", "samsh5sp", "neogeo", "empty_init", "ROT0", "Samurai Shodown V Special / Samurai Spirits Zero Special (NGH-2720, 1st release, censored)", regions_samsh5spho, N(regions_samsh5spho), bios_neogeo, 31, 1},
    {"maglord", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Magician Lord (NGM-005)", regions_maglord, N(regions_maglord), bios_neogeo, 31, 1},
    {"maglordh", "maglord", "neobase", "neogeo", "empty_init", "ROT0", "Magician Lord (NGH-005)", regions_maglordh, N(regions_maglordh), bios_neogeo, 31, 1},
    {"ncombat", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Ninja Combat (NGM-009)", regions_ncombat, N(regions_ncombat), bios_neogeo, 31, 1},
    {"ncombath", "ncombat", "neobase", "neogeo", "empty_init", "ROT0", "Ninja Combat (NGH-009)", regions_ncombath, N(regions_ncombath), bios_neogeo, 31, 1},
    {"bjourney", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Blue's Journey / Raguy (ALM-001 ~ ALH-001)", regions_bjourney, N(regions_bjourney), bios_neogeo, 31, 1},
    {"bjourneyh", "bjourney", "neobase", "neogeo", "empty_init", "ROT0", "Blue's Journey / Raguy (ALH-001)", regions_bjourneyh, N(regions_bjourneyh), bios_neogeo, 31, 1},
    {"crsword", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Crossed Swords (ALM-002 ~ ALH-002)", regions_crsword, N(regions_crsword), bios_neogeo, 31, 1},
    {"trally", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Thrash Rally (ALM-003 ~ ALH-003)", regions_trally, N(regions_trally), bios_neogeo, 31, 1},
    {"ncommand", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Ninja Commando", regions_ncommand, N(regions_ncommand), bios_neogeo, 31, 1},
    {"wh1", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "World Heroes (ALM-005)", regions_wh1, N(regions_wh1), bios_neogeo, 31, 1},
    {"wh1h", "wh1", "neobase", "neogeo", "empty_init", "ROT0", "World Heroes (ALH-005)", regions_wh1h, N(regions_wh1h), bios_neogeo, 31, 1},
    {"wh1ha", "wh1", "neobase", "neogeo", "empty_init", "ROT0", "World Heroes (set 3)", regions_wh1ha, N(regions_wh1ha), bios_neogeo, 31, 1},
    {"wh2", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "World Heroes 2 (ALM-006 ~ ALH-006)", regions_wh2, N(regions_wh2), bios_neogeo, 31, 1},
    {"wh2h", "wh2", "neobase", "neogeo", "empty_init", "ROT0", "World Heroes 2 (ALH-006)", regions_wh2h, N(regions_wh2h), bios_neogeo, 31, 1},
    {"wh2j", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "World Heroes 2 Jet (ADM-007 ~ ADH-007)", regions_wh2j, N(regions_wh2j), bios_neogeo, 31, 1},
    {"aodk", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Aggressors of Dark Kombat / Tsuukai GANGAN Koushinkyoku (ADM-008 ~ ADH-008)", regions_aodk, N(regions_aodk), bios_neogeo, 31, 1},
    {"whp", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "World Heroes Perfect", regions_whp, N(regions_whp), bios_neogeo, 31, 1},
    {"moshougi", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Shougi no Tatsujin - Master of Shougi", regions_moshougi, N(regions_moshougi), bios_neogeo, 31, 1},
    {"overtop", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Over Top", regions_overtop, N(regions_overtop), bios_neogeo, 31, 1},
    {"ninjamas", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Ninja Master's - Haoh-ninpo-cho", regions_ninjamas, N(regions_ninjamas), bios_neogeo, 31, 1},
    {"twinspri", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Twinkle Star Sprites", regions_twinspri, N(regions_twinspri), bios_neogeo, 31, 1},
    {"zintrckb", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Zintrick / Oshidashi Zentrix (bootleg of CD version)", regions_zintrckb, N(regions_zintrckb), bios_neogeo, 31, 1},
    {"crswd2bl", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Crossed Swords 2 (bootleg of CD version)", regions_crswd2bl, N(regions_crswd2bl), bios_neogeo, 31, 1},
    {"viewpoin", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Viewpoint", regions_viewpoin, N(regions_viewpoin), bios_neogeo, 31, 1},
    {"viewpoinp", "viewpoin", "neobase", "neogeo", "empty_init", "ROT0", "Viewpoint (prototype)", regions_viewpoinp, N(regions_viewpoinp), bios_neogeo, 31, 1},
    {"janshin", "neogeo", "neogeo_mj", "neogeo_mj", "empty_init", "ROT0", "Janshin Densetsu - Quest of Jongmaster", regions_janshin, N(regions_janshin), bios_neogeo, 31, 10},
    {"pulstar", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Pulstar", regions_pulstar, N(regions_pulstar), bios_neogeo, 31, 1},
    {"blazstar", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Blazing Star", regions_blazstar, N(regions_blazstar), bios_neogeo, 31, 1},
    {"preisle2", "neogeo", "preisle2", "neogeo", "empty_init", "ROT0", "Prehistoric Isle 2", regions_preisle2, N(regions_preisle2), bios_neogeo, 31, 1},
    {"spinmast", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Spin Master / Miracle Adventure", regions_spinmast, N(regions_spinmast), bios_neogeo, 31, 1},
    {"wjammers", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Windjammers / Flying Power Disc", regions_wjammers, N(regions_wjammers), bios_neogeo, 31, 1},
    {"karnovr", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Karnov's Revenge / Fighter's History Dynamite", regions_karnovr, N(regions_karnovr), bios_neogeo, 31, 1},
    {"strhoop", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Street Hoop / Street Slam / Dunk Dream (DEM-004 ~ DEH-004)", regions_strhoop, N(regions_strhoop), bios_neogeo, 31, 1},
    {"ghostlop", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Ghostlop (prototype)", regions_ghostlop, N(regions_ghostlop), bios_neogeo, 31, 1},
    {"magdrop2", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Magical Drop II", regions_magdrop2, N(regions_magdrop2), bios_neogeo, 31, 1},
    {"magdrop3", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Magical Drop III", regions_magdrop3, N(regions_magdrop3), bios_neogeo, 31, 1},
    {"nitd", "neogeo", "nitd", "neogeo", "empty_init", "ROT0", "Nightmare in the Dark", regions_nitd, N(regions_nitd), bios_neogeo, 31, 1},
    {"nitdbl", "nitd", "neobase", "neogeo", "empty_init", "ROT0", "Nightmare in the Dark (bootleg)", regions_nitdbl, N(regions_nitdbl), bios_neogeo, 31, 1},
    {"gururin", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Gururin", regions_gururin, N(regions_gururin), bios_neogeo, 31, 1},
    {"miexchng", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Money Puzzle Exchanger / Money Idol Exchanger", regions_miexchng, N(regions_miexchng), bios_neogeo, 31, 1},
    {"dragonsh", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Dragon's Heaven (development board)", regions_dragonsh, N(regions_dragonsh), bios_neogeo, 31, 1},
    {"panicbom", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Panic Bomber", regions_panicbom, N(regions_panicbom), bios_neogeo, 31, 1},
    {"kabukikl", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Far East of Eden - Kabuki Klash / Tengai Makyou - Shin Den", regions_kabukikl, N(regions_kabukikl), bios_neogeo, 31, 1},
    {"neobombe", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Neo Bomberman", regions_neobombe, N(regions_neobombe), bios_neogeo, 31, 1},
    {"minasan", "neogeo", "neogeo_mj", "neogeo_mj", "empty_init", "ROT0", "Minasan no Okagesamadesu! Dai Sugoroku Taikai (MOM-001 ~ MOH-001)", regions_minasan, N(regions_minasan), bios_neogeo, 31, 10},
    {"bakatono", "neogeo", "neogeo_mj", "neogeo_mj", "empty_init", "ROT0", "Bakatonosama Mahjong Manyuuki (MOM-002 ~ MOH-002)", regions_bakatono, N(regions_bakatono), bios_neogeo, 31, 10},
    {"turfmast", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Neo Turf Masters / Big Tournament Golf", regions_turfmast, N(regions_turfmast), bios_neogeo, 31, 1},
    {"mslug", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Metal Slug - Super Vehicle-001", regions_mslug, N(regions_mslug), bios_neogeo, 31, 1},
    {"mvstemp", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "MVS-TEMP 'SubSystem Ver1.4' (Nazca development board)", regions_mvstemp, N(regions_mvstemp), bios_neogeo, 31, 1},
    {"zedblade", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Zed Blade / Operation Ragnarok", regions_zedblade, N(regions_zedblade), bios_neogeo, 31, 1},
    {"s1945p", "neogeo", "s1945p", "neogeo", "empty_init", "ROT0", "Strikers 1945 Plus", regions_s1945p, N(regions_s1945p), bios_neogeo, 31, 1},
    {"quizkof", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Quiz King of Fighters (SAM-080 ~ SAH-080)", regions_quizkof, N(regions_quizkof), bios_neogeo, 31, 1},
    {"quizkofk", "quizkof", "neobase", "neogeo", "empty_init", "ROT0", "Quiz King of Fighters (Korea)", regions_quizkofk, N(regions_quizkofk), bios_neogeo, 31, 1},
    {"stakwin", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Stakes Winner / Stakes Winner - GI Kinzen Seiha e no Michi", regions_stakwin, N(regions_stakwin), bios_neogeo, 31, 1},
    {"stakwindev", "stakwin", "neobase", "neogeo", "empty_init", "ROT0", "Stakes Winner / Stakes Winner - GI Kinzen Seiha e no Michi (early development board)", regions_stakwindev, N(regions_stakwindev), bios_neogeo, 31, 1},
    {"ragnagrd", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Ragnagard / Shin-Oh-Ken", regions_ragnagrd, N(regions_ragnagrd), bios_neogeo, 31, 1},
    {"pgoal", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Pleasure Goal / Futsal - 5 on 5 Mini Soccer (NGM-219)", regions_pgoal, N(regions_pgoal), bios_neogeo, 31, 1},
    {"ironclad", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Choutetsu Brikin'ger / Iron Clad (prototype)", regions_ironclad, N(regions_ironclad), bios_neogeo, 31, 1},
    {"ironclado", "ironclad", "neobase", "neogeo", "empty_init", "ROT0", "Choutetsu Brikin'ger / Iron Clad (prototype, bootleg)", regions_ironclado, N(regions_ironclado), bios_neogeo, 31, 1},
    {"stakwin2", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Stakes Winner 2", regions_stakwin2, N(regions_stakwin2), bios_neogeo, 31, 1},
    {"shocktro", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Shock Troopers (set 1)", regions_shocktro, N(regions_shocktro), bios_neogeo, 31, 1},
    {"shocktroa", "shocktro", "neobase", "neogeo", "empty_init", "ROT0", "Shock Troopers (set 2)", regions_shocktroa, N(regions_shocktroa), bios_neogeo, 31, 1},
    {"shocktr2", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Shock Troopers - 2nd Squad", regions_shocktr2, N(regions_shocktr2), bios_neogeo, 31, 1},
    {"lans2004", "shocktr2", "lans2004", "neogeo", "empty_init", "ROT0", "Lansquenet 2004 (bootleg of Shock Troopers - 2nd Squad)", regions_lans2004, N(regions_lans2004), bios_neogeo, 31, 1},
    {"galaxyfg", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Galaxy Fight - Universal Warriors", regions_galaxyfg, N(regions_galaxyfg), bios_neogeo, 31, 1},
    {"wakuwak7", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Waku Waku 7", regions_wakuwak7, N(regions_wakuwak7), bios_neogeo, 31, 1},
    {"pbobblen", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Puzzle Bobble / Bust-A-Move (Neo-Geo, NGM-083)", regions_pbobblen, N(regions_pbobblen), bios_neogeo, 31, 1},
    {"pbobblenb", "pbobblen", "neobase", "neogeo", "empty_init", "ROT0", "Puzzle Bobble / Bust-A-Move (Neo-Geo, bootleg)", regions_pbobblenb, N(regions_pbobblenb), bios_neogeo, 31, 1},
    {"pbobbl2n", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Puzzle Bobble 2 / Bust-A-Move Again (Neo-Geo)", regions_pbobbl2n, N(regions_pbobbl2n), bios_neogeo, 31, 1},
    {"pnyaa", "neogeo", "pnyaa", "neogeo", "empty_init", "ROT0", "Pochi and Nyaa (Ver 2.02)", regions_pnyaa, N(regions_pnyaa), bios_neogeo, 31, 1},
    {"pnyaaa", "pnyaa", "pnyaa", "neogeo", "empty_init", "ROT0", "Pochi and Nyaa (Ver 2.00)", regions_pnyaaa, N(regions_pnyaaa), bios_neogeo, 31, 1},
    {"marukodq", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Chibi Maruko-chan: Maruko Deluxe Quiz", regions_marukodq, N(regions_marukodq), bios_neogeo, 31, 1},
    {"doubledr", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Double Dragon (Neo-Geo)", regions_doubledr, N(regions_doubledr), bios_neogeo, 31, 1},
    {"gowcaizr", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Voltage Fighter - Gowcaizer / Choujin Gakuen Gowcaizer", regions_gowcaizr, N(regions_gowcaizr), bios_neogeo, 31, 1},
    {"sdodgeb", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Super Dodge Ball / Kunio no Nekketsu Toukyuu Densetsu", regions_sdodgeb, N(regions_sdodgeb), bios_neogeo, 31, 1},
    {"twsoc96", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Tecmo World Soccer '96", regions_twsoc96, N(regions_twsoc96), bios_neogeo, 31, 1},
    {"fightfev", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Fight Fever / Wang Jung Wang (set 1)", regions_fightfev, N(regions_fightfev), bios_neogeo, 31, 1},
    {"fightfeva", "fightfev", "neobase", "neogeo", "empty_init", "ROT0", "Fight Fever / Wang Jung Wang (set 2)", regions_fightfeva, N(regions_fightfeva), bios_neogeo, 31, 1},
    {"pspikes2", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Power Spikes II (NGM-068)", regions_pspikes2, N(regions_pspikes2), bios_neogeo, 31, 1},
    {"sonicwi2", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Aero Fighters 2 / Sonic Wings 2", regions_sonicwi2, N(regions_sonicwi2), bios_neogeo, 31, 1},
    {"sonicwi3", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Aero Fighters 3 / Sonic Wings 3", regions_sonicwi3, N(regions_sonicwi3), bios_neogeo, 31, 1},
    {"popbounc", "neogeo", "popbounc", "neogeo", "empty_init", "ROT0", "Pop 'n Bounce / Gapporin", regions_popbounc, N(regions_popbounc), bios_neogeo, 31, 1},
    {"froman2b", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Idol Mahjong Final Romance 2 (Neo-Geo, bootleg of CD version)", regions_froman2b, N(regions_froman2b), bios_neogeo, 31, 1},
    {"androdun", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Andro Dunos (NGM-049 ~ NGH-049)", regions_androdun, N(regions_androdun), bios_neogeo, 31, 1},
    {"puzzledp", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Puzzle De Pon!", regions_puzzledp, N(regions_puzzledp), bios_neogeo, 31, 1},
    {"neomrdo", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Neo Mr. Do!", regions_neomrdo, N(regions_neomrdo), bios_neogeo, 31, 1},
    {"goalx3", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Goal! Goal! Goal!", regions_goalx3, N(regions_goalx3), bios_neogeo, 31, 1},
    {"neodrift", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Neo Drift Out - New Technology", regions_neodrift, N(regions_neodrift), bios_neogeo, 31, 1},
    {"breakers", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Breakers", regions_breakers, N(regions_breakers), bios_neogeo, 31, 1},
    {"puzzldpr", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Puzzle De Pon! R!", regions_puzzldpr, N(regions_puzzldpr), bios_neogeo, 31, 1},
    {"breakrev", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Breakers Revenge", regions_breakrev, N(regions_breakrev), bios_neogeo, 31, 1},
    {"flipshot", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Flip Shot", regions_flipshot, N(regions_flipshot), bios_neogeo, 31, 1},
    {"ctomaday", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Captain Tomaday", regions_ctomaday, N(regions_ctomaday), bios_neogeo, 31, 1},
    {"ganryu", "neogeo", "ganryu", "neogeo", "empty_init", "ROT0", "Ganryu / Musashi Ganryuki", regions_ganryu, N(regions_ganryu), bios_neogeo, 31, 1},
    {"bangbead", "neogeo", "bangbead", "neogeo", "empty_init", "ROT0", "Bang Bead", regions_bangbead, N(regions_bangbead), bios_neogeo, 31, 1},
    {"b2b", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Bang Bang Busters (2010 NCI release)", regions_b2b, N(regions_b2b), bios_neogeo, 31, 1},
    {"mslug4", "neogeo", "mslug4", "neogeo", "empty_init", "ROT0", "Metal Slug 4 (NGM-2630)", regions_mslug4, N(regions_mslug4), bios_neogeo, 31, 1},
    {"mslug4h", "mslug4", "mslug4", "neogeo", "empty_init", "ROT0", "Metal Slug 4 (NGH-2630)", regions_mslug4h, N(regions_mslug4h), bios_neogeo, 31, 1},
    {"ms4plus", "mslug4", "ms4plus", "neogeo", "empty_init", "ROT0", "Metal Slug 4 Plus (bootleg)", regions_ms4plus, N(regions_ms4plus), bios_neogeo, 31, 1},
    {"rotd", "neogeo", "rotd", "neogeo", "empty_init", "ROT0", "Rage of the Dragons (NGM-2640?)", regions_rotd, N(regions_rotd), bios_neogeo, 31, 1},
    {"rotdh", "rotd", "rotd", "neogeo", "empty_init", "ROT0", "Rage of the Dragons (NGH-2640?)", regions_rotdh, N(regions_rotdh), bios_neogeo, 31, 1},
    {"matrim", "neogeo", "matrim", "neogeo", "empty_init", "ROT0", "Matrimelee / Shin Gouketsuji Ichizoku Toukon (NGM-2660 ~ NGH-2660)", regions_matrim, N(regions_matrim), bios_neogeo, 31, 1},
    {"matrimbl", "matrim", "matrimbl", "neogeo", "empty_init", "ROT0", "Matrimelee / Shin Gouketsuji Ichizoku Toukon (bootleg)", regions_matrimbl, N(regions_matrimbl), bios_neogeo, 31, 1},
    {"jockeygp", "neogeo", "jockeygp", "jockeygp", "empty_init", "ROT0", "Jockey Grand Prix (set 1)", regions_jockeygp, N(regions_jockeygp), bios_neogeo, 31, 1},
    {"jockeygpa", "jockeygp", "jockeygp", "jockeygp", "empty_init", "ROT0", "Jockey Grand Prix (set 2)", regions_jockeygpa, N(regions_jockeygpa), bios_neogeo, 31, 1},
    {"vliner", "neogeo", "vliner", "vliner", "empty_init", "ROT0", "V-Liner (v0.7a)", regions_vliner, N(regions_vliner), bios_neogeo, 31, 1},
    {"vliner7e", "vliner", "vliner", "vliner", "empty_init", "ROT0", "V-Liner (v0.7e)", regions_vliner7e, N(regions_vliner7e), bios_neogeo, 31, 1},
    {"vliner6e", "vliner", "vliner", "vliner", "empty_init", "ROT0", "V-Liner (v0.6e)", regions_vliner6e, N(regions_vliner6e), bios_neogeo, 31, 1},
    {"vliner54", "vliner", "vliner", "vliner", "empty_init", "ROT0", "V-Liner (v0.54)", regions_vliner54, N(regions_vliner54), bios_neogeo, 31, 1},
    {"vliner53", "vliner", "vliner", "vliner", "empty_init", "ROT0", "V-Liner (v0.53)", regions_vliner53, N(regions_vliner53), bios_neogeo, 31, 1},
    {"diggerma", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Digger Man (prototype)", regions_diggerma, N(regions_diggerma), bios_neogeo, 31, 1},
    {"sbp", "neogeo", "sbp", "neogeo", "empty_init", "ROT0", "Super Bubble Pop", regions_sbp, N(regions_sbp), bios_neogeo, 31, 1},
    {"lasthope", "neogeo", "neobase", "neogeo", "empty_init", "ROT0", "Last Hope (bootleg AES to MVS conversion, no coin support)", regions_lasthope, N(regions_lasthope), bios_neogeo, 31, 1},
};
const size_t neogeo_game_count = N(neogeo_games);
