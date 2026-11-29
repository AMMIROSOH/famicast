# Neo Geo AES compatibility

Test budget is 1184 frames (20 emulated seconds) per set from power-on, with the
default BIOS of the AES (NEOGEO_MODE=aes, no memory card). Boot progress means the last frame is not one colour and differs from the frame
halfway through. This probe does not verify gameplay or sound.
The detail column compares the last frame with MAME 0.289's frame of the same number, from its aes driver (the cartridge from its neogeo software list).

275 boot progress, 1 no picture, 3 still picture, 3 undumped chip across 282 sets.
254 last frames match MAME pixel for pixel.

| Set | Board | Result | Detail |
| --- | --- | --- | --- |
| `2020bb` | `neobase` | Boot progress | matches MAME |
| `2020bba` | `neobase` | Boot progress | matches MAME |
| `2020bbh` | `neobase` | Boot progress | matches MAME |
| `3countb` | `neobase` | Boot progress | matches MAME |
| `alpham2` | `neobase` | Boot progress | matches MAME |
| `alpham2p` | `neobase` | Boot progress | matches MAME |
| `androdun` | `neobase` | Boot progress | matches MAME |
| `aodk` | `neobase` | Boot progress | matches MAME |
| `aof` | `neobase` | Boot progress | matches MAME |
| `aof2` | `neobase` | Boot progress | matches MAME |
| `aof2a` | `neobase` | Boot progress | matches MAME |
| `aof3` | `neobase` | Boot progress | matches MAME |
| `aof3k` | `neobase` | Boot progress | matches MAME |
| `b2b` | `neobase` | Boot progress | matches MAME |
| `bakatono` | `neogeo_mj` | Boot progress | matches MAME |
| `bangbead` | `bangbead` | Boot progress | matches MAME |
| `bjourney` | `neobase` | Boot progress | matches MAME |
| `bjourneyh` | `neobase` | Boot progress | matches MAME |
| `blazstar` | `neobase` | Boot progress | matches MAME |
| `breakers` | `neobase` | Boot progress | matches MAME |
| `breakrev` | `neobase` | Boot progress | matches MAME |
| `bstars` | `neobase` | Boot progress | matches MAME |
| `bstars2` | `neobase` | Boot progress | matches MAME |
| `bstarsh` | `neobase` | Boot progress | matches MAME |
| `burningf` | `neobase` | Boot progress | matches MAME |
| `burningfh` | `neobase` | Boot progress | matches MAME |
| `burningfp` | `neobase` | Boot progress | matches MAME |
| `burningfpa` | `neobase` | Boot progress | matches MAME |
| `burningfpb` | `neobase` | Boot progress | matches MAME |
| `crswd2bl` | `neobase` | Boot progress | matches MAME |
| `crsword` | `neobase` | Boot progress | matches MAME |
| `ct2k3sa` | `ct2k3sa` | Boot progress | 100% of pixels as MAME |
| `ct2k3sp` | `ct2k3sp` | Boot progress | 100% of pixels as MAME |
| `cthd2003` | `cthd2k3` | Boot progress | 100% of pixels as MAME |
| `ctomaday` | `neobase` | Boot progress | matches MAME |
| `cyberlip` | `neobase` | Boot progress | matches MAME |
| `diggerma` | `neobase` | Boot progress | 17% of pixels as MAME |
| `doubledr` | `neobase` | Boot progress | matches MAME |
| `dragonsh` | `neobase` | Undumped chip | dragonsh cslot1:ymsnd:adpcma sram.v1: undumped in MAME |
| `eightman` | `neobase` | Boot progress | matches MAME |
| `fatfursp` | `neobase` | Boot progress | matches MAME |
| `fatfurspa` | `neobase` | Boot progress | matches MAME |
| `fatfury1` | `neobase` | Boot progress | matches MAME |
| `fatfury2` | `fatfur2` | Boot progress | matches MAME |
| `fatfury3` | `neobase` | Boot progress | matches MAME |
| `fbfrenzy` | `neobase` | Boot progress | matches MAME |
| `fightfev` | `neobase` | Boot progress | matches MAME |
| `fightfeva` | `neobase` | Boot progress | matches MAME |
| `flipshot` | `neobase` | Boot progress | matches MAME |
| `froman2b` | `neobase` | Boot progress | matches MAME |
| `fswords` | `neobase` | Boot progress | matches MAME |
| `galaxyfg` | `neobase` | Boot progress | matches MAME |
| `ganryu` | `ganryu` | Boot progress | matches MAME |
| `garou` | `garou` | Boot progress | matches MAME |
| `garoubl` | `garoubl` | Boot progress | matches MAME |
| `garouh` | `garouh` | Boot progress | matches MAME |
| `garouha` | `garou` | Boot progress | matches MAME |
| `garoup` | `neobase` | Boot progress | matches MAME |
| `ghostlop` | `neobase` | Boot progress | matches MAME |
| `goalx3` | `neobase` | Boot progress | matches MAME |
| `gowcaizr` | `neobase` | Boot progress | matches MAME |
| `gpilots` | `neobase` | Boot progress | matches MAME |
| `gpilotsh` | `neobase` | Boot progress | matches MAME |
| `gpilotsp` | `neobase` | Boot progress | matches MAME |
| `gururin` | `neobase` | Boot progress | matches MAME |
| `ironclad` | `neobase` | Boot progress | matches MAME |
| `ironclado` | `neobase` | Boot progress | matches MAME |
| `irrmaze` | `irrmaze` | Boot progress | matches MAME |
| `janshin` | `neogeo_mj` | Boot progress | matches MAME |
| `jockeygp` | `jockeygp` | Still picture | matches MAME |
| `jockeygpa` | `jockeygp` | Still picture | 100% of pixels as MAME |
| `joyjoy` | `neobase` | Boot progress | matches MAME |
| `kabukikl` | `neobase` | Boot progress | matches MAME |
| `karnovr` | `neobase` | Boot progress | matches MAME |
| `kf10thep` | `kf10thep` | Boot progress | 100% of pixels as MAME |
| `kf2k2mp` | `kf2k2mp` | Boot progress | matches MAME |
| `kf2k2mp2` | `kf2k2mp2` | Boot progress | matches MAME |
| `kf2k2pla` | `kf2k2pls` | Boot progress | matches MAME |
| `kf2k2pls` | `kf2k2pls` | Boot progress | matches MAME |
| `kf2k3bl` | `kf2k3bl` | Boot progress | matches MAME |
| `kf2k3bla` | `kf2k3pl` | Boot progress | matches MAME |
| `kf2k3pl` | `kf2k3pl` | Boot progress | matches MAME |
| `kf2k3upl` | `kf2k3upl` | Boot progress | matches MAME |
| `kf2k5uni` | `kf2k5uni` | Boot progress | 100% of pixels as MAME |
| `kizuna` | `neobase` | Boot progress | matches MAME |
| `kizuna4p` | `kizuna4p` | Boot progress | no MAME snapshot |
| `kof10th` | `kof10th` | Boot progress | 100% of pixels as MAME |
| `kof2000` | `kof2000` | Boot progress | matches MAME |
| `kof2000n` | `kof2000n` | Boot progress | matches MAME |
| `kof2001` | `kof2001` | Boot progress | matches MAME |
| `kof2001h` | `kof2001` | Boot progress | matches MAME |
| `kof2002` | `kof2002` | Boot progress | matches MAME |
| `kof2002b` | `kof2002b` | Boot progress | matches MAME |
| `kof2003` | `kof2003` | Boot progress | matches MAME |
| `kof2003h` | `kof2003h` | Boot progress | matches MAME |
| `kof2k4se` | `kof2k4se` | Boot progress | 85% of pixels as MAME |
| `kof94` | `neobase` | Boot progress | matches MAME |
| `kof95` | `neobase` | Boot progress | 62% of pixels as MAME |
| `kof95a` | `neobase` | Boot progress | matches MAME |
| `kof95h` | `neobase` | Boot progress | matches MAME |
| `kof96` | `neobase` | Boot progress | matches MAME |
| `kof96a` | `neobase` | Boot progress | matches MAME |
| `kof96h` | `neobase` | Boot progress | matches MAME |
| `kof97` | `neobase` | Boot progress | matches MAME |
| `kof97h` | `neobase` | Boot progress | matches MAME |
| `kof97k` | `neobase` | Boot progress | matches MAME |
| `kof97oro` | `kof97oro` | Boot progress | matches MAME |
| `kof97pls` | `neobase` | Boot progress | matches MAME |
| `kof98` | `kof98` | Boot progress | matches MAME |
| `kof98a` | `kof98` | Boot progress | matches MAME |
| `kof98h` | `neobase` | Boot progress | matches MAME |
| `kof98k` | `kof98` | Boot progress | matches MAME |
| `kof98ka` | `kof98` | Boot progress | matches MAME |
| `kof99` | `kof99` | Boot progress | matches MAME |
| `kof99e` | `kof99` | Boot progress | matches MAME |
| `kof99h` | `kof99` | Boot progress | matches MAME |
| `kof99k` | `kof99` | Boot progress | matches MAME |
| `kof99ka` | `kof99k` | Boot progress | matches MAME |
| `kof99p` | `neobase` | Boot progress | matches MAME |
| `kog` | `kog` | Boot progress | matches MAME |
| `kotm` | `neobase` | Boot progress | matches MAME |
| `kotm2` | `neobase` | Boot progress | matches MAME |
| `kotm2a` | `neobase` | Boot progress | matches MAME |
| `kotm2p` | `neobase` | Boot progress | matches MAME |
| `kotmh` | `neobase` | Boot progress | matches MAME |
| `lans2004` | `lans2004` | Boot progress | matches MAME |
| `lastblad` | `neobase` | Boot progress | matches MAME |
| `lastbladh` | `neobase` | Boot progress | matches MAME |
| `lastbld2` | `neobase` | Boot progress | matches MAME |
| `lasthope` | `neobase` | Boot progress | matches MAME |
| `lastsold` | `neobase` | Boot progress | matches MAME |
| `lbowling` | `neobase` | Undumped chip | lbowling mcu hd6301v1p_k78.com: undumped in MAME |
| `legendos` | `neobase` | Boot progress | matches MAME |
| `lresort` | `neobase` | Boot progress | matches MAME |
| `lresortp` | `neobase` | Boot progress | matches MAME |
| `magdrop2` | `neobase` | Boot progress | matches MAME |
| `magdrop3` | `neobase` | Boot progress | matches MAME |
| `maglord` | `neobase` | Boot progress | matches MAME |
| `maglordh` | `neobase` | Boot progress | matches MAME |
| `mahretsu` | `neobase` | Boot progress | matches MAME |
| `marukodq` | `neobase` | Boot progress | 100% of pixels as MAME |
| `matrim` | `matrim` | Boot progress | matches MAME |
| `matrimbl` | `matrimbl` | Boot progress | matches MAME |
| `miexchng` | `neobase` | Boot progress | matches MAME |
| `minasan` | `neogeo_mj` | Boot progress | matches MAME |
| `moshougi` | `neobase` | Boot progress | matches MAME |
| `ms4plus` | `ms4plus` | Boot progress | matches MAME |
| `ms5plus` | `ms5plus` | Boot progress | matches MAME |
| `mslug` | `neobase` | Boot progress | matches MAME |
| `mslug2` | `neobase` | Boot progress | 98% of pixels as MAME |
| `mslug2t` | `neobase` | Boot progress | no MAME snapshot |
| `mslug3` | `mslug3` | Boot progress | matches MAME |
| `mslug3a` | `mslug3a` | Boot progress | matches MAME |
| `mslug3b6` | `mslug3b6` | Boot progress | matches MAME |
| `mslug3h` | `mslug3h` | Boot progress | matches MAME |
| `mslug4` | `mslug4` | Boot progress | matches MAME |
| `mslug4h` | `mslug4` | Boot progress | matches MAME |
| `mslug5` | `mslug5` | Boot progress | matches MAME |
| `mslug5b` | `mslug5b` | Boot progress | matches MAME |
| `mslug5h` | `mslug5` | Boot progress | matches MAME |
| `mslugx` | `mslugx` | Boot progress | matches MAME |
| `mutnat` | `neobase` | Boot progress | matches MAME |
| `mvstemp` | `neobase` | No picture | uniform last frame |
| `nam1975` | `neobase` | Boot progress | matches MAME |
| `ncombat` | `neobase` | Boot progress | matches MAME |
| `ncombath` | `neobase` | Boot progress | matches MAME |
| `ncommand` | `neobase` | Boot progress | matches MAME |
| `neobombe` | `neobase` | Boot progress | matches MAME |
| `neocup98` | `neobase` | Boot progress | matches MAME |
| `neodrift` | `neobase` | Boot progress | matches MAME |
| `neomrdo` | `neobase` | Boot progress | matches MAME |
| `ninjamas` | `neobase` | Boot progress | matches MAME |
| `nitd` | `nitd` | Boot progress | matches MAME |
| `nitdbl` | `neobase` | Boot progress | matches MAME |
| `overtop` | `neobase` | Boot progress | matches MAME |
| `panicbom` | `neobase` | Boot progress | matches MAME |
| `pbobbl2n` | `neobase` | Boot progress | 99% of pixels as MAME |
| `pbobblen` | `neobase` | Boot progress | matches MAME |
| `pbobblenb` | `neobase` | Boot progress | matches MAME |
| `pgoal` | `neobase` | Boot progress | matches MAME |
| `pnyaa` | `pnyaa` | Boot progress | 100% of pixels as MAME |
| `pnyaaa` | `pnyaa` | Boot progress | 100% of pixels as MAME |
| `popbounc` | `popbounc` | Boot progress | matches MAME |
| `preisle2` | `preisle2` | Boot progress | matches MAME |
| `pspikes2` | `neobase` | Boot progress | matches MAME |
| `pulstar` | `neobase` | Boot progress | matches MAME |
| `puzzldpr` | `neobase` | Boot progress | matches MAME |
| `puzzledp` | `neobase` | Boot progress | matches MAME |
| `quizdai2` | `neobase` | Boot progress | matches MAME |
| `quizdais` | `neobase` | Boot progress | matches MAME |
| `quizdaisk` | `neobase` | Boot progress | matches MAME |
| `quizkof` | `neobase` | Boot progress | matches MAME |
| `quizkofk` | `neobase` | Boot progress | matches MAME |
| `ragnagrd` | `neobase` | Boot progress | matches MAME |
| `rbff1` | `neobase` | Boot progress | matches MAME |
| `rbff1a` | `neobase` | Boot progress | matches MAME |
| `rbff1k` | `neobase` | Boot progress | matches MAME |
| `rbff1ka` | `neobase` | Boot progress | matches MAME |
| `rbff2` | `neobase` | Boot progress | matches MAME |
| `rbff2h` | `neobase` | Boot progress | matches MAME |
| `rbff2k` | `neobase` | Boot progress | matches MAME |
| `rbffspec` | `neobase` | Boot progress | matches MAME |
| `rbffspeck` | `neobase` | Boot progress | matches MAME |
| `ridhero` | `neobase` | Boot progress | matches MAME |
| `ridheroh` | `neobase` | Boot progress | matches MAME |
| `roboarmy` | `neobase` | Boot progress | matches MAME |
| `roboarmya` | `neobase` | Boot progress | no MAME snapshot |
| `rotd` | `rotd` | Boot progress | matches MAME |
| `rotdh` | `rotd` | Boot progress | matches MAME |
| `s1945p` | `s1945p` | Boot progress | matches MAME |
| `samsh5sp` | `samsh5sp` | Boot progress | matches MAME |
| `samsh5sph` | `samsh5sp` | Boot progress | matches MAME |
| `samsh5spho` | `samsh5sp` | Boot progress | matches MAME |
| `samsho` | `neobase` | Boot progress | matches MAME |
| `samsho2` | `neobase` | Boot progress | matches MAME |
| `samsho2k` | `neobase` | Boot progress | matches MAME |
| `samsho2ka` | `neobase` | Boot progress | matches MAME |
| `samsho3` | `neobase` | Boot progress | matches MAME |
| `samsho3h` | `neobase` | Boot progress | matches MAME |
| `samsho4` | `neobase` | Boot progress | matches MAME |
| `samsho4k` | `neobase` | Boot progress | matches MAME |
| `samsho5` | `samsho5` | Boot progress | matches MAME |
| `samsho5a` | `samsho5` | Boot progress | matches MAME |
| `samsho5b` | `samsho5b` | Boot progress | matches MAME |
| `samsho5h` | `samsho5` | Boot progress | matches MAME |
| `samshoh` | `neobase` | Boot progress | matches MAME |
| `savagere` | `neobase` | Boot progress | matches MAME |
| `sbp` | `sbp` | Boot progress | matches MAME |
| `sdodgeb` | `neobase` | Boot progress | matches MAME |
| `sengoku` | `neobase` | Boot progress | matches MAME |
| `sengoku2` | `neobase` | Boot progress | matches MAME |
| `sengoku3` | `sengoku3` | Boot progress | matches MAME |
| `sengoku3a` | `sengoku3` | Boot progress | matches MAME |
| `sengokuh` | `neobase` | Boot progress | matches MAME |
| `shocktr2` | `neobase` | Boot progress | matches MAME |
| `shocktro` | `neobase` | Boot progress | matches MAME |
| `shocktroa` | `neobase` | Boot progress | matches MAME |
| `socbrawl` | `neobase` | Boot progress | matches MAME |
| `socbrawlh` | `neobase` | Boot progress | matches MAME |
| `sonicwi2` | `neobase` | Boot progress | matches MAME |
| `sonicwi3` | `neobase` | Boot progress | matches MAME |
| `spinmast` | `neobase` | Boot progress | matches MAME |
| `ssideki` | `fatfur2` | Boot progress | matches MAME |
| `ssideki2` | `neobase` | Boot progress | matches MAME |
| `ssideki3` | `neobase` | Boot progress | matches MAME |
| `ssideki4` | `neobase` | Boot progress | matches MAME |
| `stakwin` | `neobase` | Boot progress | matches MAME |
| `stakwin2` | `neobase` | Boot progress | matches MAME |
| `stakwindev` | `neobase` | Boot progress | 100% of pixels as MAME |
| `strhoop` | `neobase` | Boot progress | matches MAME |
| `superspy` | `neobase` | Boot progress | matches MAME |
| `svc` | `svc` | Boot progress | matches MAME |
| `svcboot` | `svcboot` | Boot progress | matches MAME |
| `svcplus` | `svcplus` | Boot progress | matches MAME |
| `svcplusa` | `svcplusa` | Boot progress | matches MAME |
| `svcsplus` | `svcsplus` | Boot progress | matches MAME |
| `tophuntr` | `neobase` | Boot progress | matches MAME |
| `tophuntrh` | `neobase` | Boot progress | matches MAME |
| `tpgolf` | `neobase` | Boot progress | matches MAME |
| `trally` | `neobase` | Undumped chip | trally mcu hd6301v1p_m58_neo-coma: undumped in MAME |
| `turfmast` | `neobase` | Boot progress | matches MAME |
| `twinspri` | `neobase` | Boot progress | matches MAME |
| `twsoc96` | `neobase` | Boot progress | matches MAME |
| `viewpoin` | `neobase` | Boot progress | matches MAME |
| `viewpoinp` | `neobase` | Boot progress | matches MAME |
| `vliner` | `vliner` | Boot progress | no MAME snapshot |
| `vliner53` | `vliner` | Boot progress | no MAME snapshot |
| `vliner54` | `vliner` | Boot progress | no MAME snapshot |
| `vliner6e` | `vliner` | Boot progress | no MAME snapshot |
| `vliner7e` | `vliner` | Boot progress | no MAME snapshot |
| `wakuwak7` | `neobase` | Boot progress | matches MAME |
| `wh1` | `neobase` | Boot progress | matches MAME |
| `wh1h` | `neobase` | Boot progress | matches MAME |
| `wh1ha` | `neobase` | Boot progress | matches MAME |
| `wh2` | `neobase` | Boot progress | matches MAME |
| `wh2h` | `neobase` | Boot progress | matches MAME |
| `wh2j` | `neobase` | Boot progress | matches MAME |
| `whp` | `neobase` | Boot progress | matches MAME |
| `wjammers` | `neobase` | Boot progress | matches MAME |
| `zedblade` | `neobase` | Still picture | matches MAME |
| `zintrckb` | `neobase` | Boot progress | matches MAME |
| `zupapa` | `zupapa` | Boot progress | matches MAME |
