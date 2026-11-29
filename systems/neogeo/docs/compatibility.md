# Neo Geo compatibility

Test budget is 1184 frames (20 emulated seconds) per set from power-on, with the
default BIOS. Boot progress means the last frame is not one colour and differs from the frame
halfway through. This probe does not verify gameplay or sound.
The detail column compares the last frame with MAME 0.289's frame of the same number.

278 boot progress, 1 no picture, 3 undumped chip across 282 sets.
27 last frames match MAME pixel for pixel.

| Set | Board | Result | Detail |
| --- | --- | --- | --- |
| `2020bb` | `neobase` | Boot progress | 14% of pixels as MAME |
| `2020bba` | `neobase` | Boot progress | 14% of pixels as MAME |
| `2020bbh` | `neobase` | Boot progress | 14% of pixels as MAME |
| `3countb` | `neobase` | Boot progress | 51% of pixels as MAME |
| `alpham2` | `neobase` | Boot progress | 100% of pixels as MAME |
| `alpham2p` | `neobase` | Boot progress | 100% of pixels as MAME |
| `androdun` | `neobase` | Boot progress | 50% of pixels as MAME |
| `aodk` | `neobase` | Boot progress | 98% of pixels as MAME |
| `aof` | `neobase` | Boot progress | 13% of pixels as MAME |
| `aof2` | `neobase` | Boot progress | 99% of pixels as MAME |
| `aof2a` | `neobase` | Boot progress | 99% of pixels as MAME |
| `aof3` | `neobase` | Boot progress | 98% of pixels as MAME |
| `aof3k` | `neobase` | Boot progress | 98% of pixels as MAME |
| `b2b` | `neobase` | Boot progress | 99% of pixels as MAME |
| `bakatono` | `neogeo_mj` | Boot progress | 99% of pixels as MAME |
| `bangbead` | `bangbead` | Boot progress | matches MAME |
| `bjourney` | `neobase` | Boot progress | 99% of pixels as MAME |
| `bjourneyh` | `neobase` | Boot progress | 99% of pixels as MAME |
| `blazstar` | `neobase` | Boot progress | 100% of pixels as MAME |
| `breakers` | `neobase` | Boot progress | 16% of pixels as MAME |
| `breakrev` | `neobase` | Boot progress | 30% of pixels as MAME |
| `bstars` | `neobase` | Boot progress | 87% of pixels as MAME |
| `bstars2` | `neobase` | Boot progress | 89% of pixels as MAME |
| `bstarsh` | `neobase` | Boot progress | 87% of pixels as MAME |
| `burningf` | `neobase` | Boot progress | matches MAME |
| `burningfh` | `neobase` | Boot progress | matches MAME |
| `burningfp` | `neobase` | Boot progress | 96% of pixels as MAME |
| `burningfpa` | `neobase` | Boot progress | 96% of pixels as MAME |
| `burningfpb` | `neobase` | Boot progress | 96% of pixels as MAME |
| `crswd2bl` | `neobase` | Boot progress | 68% of pixels as MAME |
| `crsword` | `neobase` | Boot progress | 79% of pixels as MAME |
| `ct2k3sa` | `ct2k3sa` | Boot progress | 44% of pixels as MAME |
| `ct2k3sp` | `ct2k3sp` | Boot progress | 44% of pixels as MAME |
| `cthd2003` | `cthd2k3` | Boot progress | 43% of pixels as MAME |
| `ctomaday` | `neobase` | Boot progress | 26% of pixels as MAME |
| `cyberlip` | `neobase` | Boot progress | 43% of pixels as MAME |
| `diggerma` | `neobase` | Boot progress | matches MAME |
| `doubledr` | `neobase` | Boot progress | 84% of pixels as MAME |
| `dragonsh` | `neobase` | Undumped chip | dragonsh cslot1:ymsnd:adpcma sram.v1: undumped in MAME |
| `eightman` | `neobase` | Boot progress | matches MAME |
| `fatfursp` | `neobase` | Boot progress | 76% of pixels as MAME |
| `fatfurspa` | `neobase` | Boot progress | 76% of pixels as MAME |
| `fatfury1` | `neobase` | Boot progress | 89% of pixels as MAME |
| `fatfury2` | `fatfur2` | Boot progress | 1% of pixels as MAME |
| `fatfury3` | `neobase` | Boot progress | 10% of pixels as MAME |
| `fbfrenzy` | `neobase` | Boot progress | matches MAME |
| `fightfev` | `neobase` | Boot progress | 84% of pixels as MAME |
| `fightfeva` | `neobase` | Boot progress | 84% of pixels as MAME |
| `flipshot` | `neobase` | Boot progress | 27% of pixels as MAME |
| `froman2b` | `neobase` | Boot progress | 75% of pixels as MAME |
| `fswords` | `neobase` | Boot progress | 95% of pixels as MAME |
| `galaxyfg` | `neobase` | Boot progress | 86% of pixels as MAME |
| `ganryu` | `ganryu` | Boot progress | 98% of pixels as MAME |
| `garou` | `garou` | Boot progress | 65% of pixels as MAME |
| `garoubl` | `garoubl` | Boot progress | 69% of pixels as MAME |
| `garouh` | `garouh` | Boot progress | 65% of pixels as MAME |
| `garouha` | `garou` | Boot progress | 65% of pixels as MAME |
| `garoup` | `neobase` | Boot progress | 84% of pixels as MAME |
| `ghostlop` | `neobase` | Boot progress | 77% of pixels as MAME |
| `goalx3` | `neobase` | Boot progress | 45% of pixels as MAME |
| `gowcaizr` | `neobase` | Boot progress | 37% of pixels as MAME |
| `gpilots` | `neobase` | Boot progress | matches MAME |
| `gpilotsh` | `neobase` | Boot progress | matches MAME |
| `gpilotsp` | `neobase` | Boot progress | matches MAME |
| `gururin` | `neobase` | Boot progress | 90% of pixels as MAME |
| `ironclad` | `neobase` | Boot progress | 32% of pixels as MAME |
| `ironclado` | `neobase` | Boot progress | 32% of pixels as MAME |
| `irrmaze` | `irrmaze` | Boot progress | MAME snapshot is 460x504 |
| `janshin` | `neogeo_mj` | Boot progress | matches MAME |
| `jockeygp` | `jockeygp` | Boot progress | 30% of pixels as MAME |
| `jockeygpa` | `jockeygp` | Boot progress | 77% of pixels as MAME |
| `joyjoy` | `neobase` | Boot progress | 98% of pixels as MAME |
| `kabukikl` | `neobase` | Boot progress | 97% of pixels as MAME |
| `karnovr` | `neobase` | Boot progress | 80% of pixels as MAME |
| `kf10thep` | `kf10thep` | Boot progress | 53% of pixels as MAME |
| `kf2k2mp` | `kf2k2mp` | Boot progress | 72% of pixels as MAME |
| `kf2k2mp2` | `kf2k2mp2` | Boot progress | 72% of pixels as MAME |
| `kf2k2pla` | `kf2k2pls` | Boot progress | 71% of pixels as MAME |
| `kf2k2pls` | `kf2k2pls` | Boot progress | 72% of pixels as MAME |
| `kf2k3bl` | `kf2k3bl` | Boot progress | 91% of pixels as MAME |
| `kf2k3bla` | `kf2k3pl` | Boot progress | 91% of pixels as MAME |
| `kf2k3pl` | `kf2k3pl` | Boot progress | 91% of pixels as MAME |
| `kf2k3upl` | `kf2k3upl` | Boot progress | 92% of pixels as MAME |
| `kf2k5uni` | `kf2k5uni` | Boot progress | 55% of pixels as MAME |
| `kizuna` | `neobase` | Boot progress | 61% of pixels as MAME |
| `kizuna4p` | `kizuna4p` | Boot progress | 37% of pixels as MAME |
| `kof10th` | `kof10th` | Boot progress | 32% of pixels as MAME |
| `kof2000` | `kof2000` | Boot progress | 5% of pixels as MAME |
| `kof2000n` | `kof2000n` | Boot progress | 5% of pixels as MAME |
| `kof2001` | `kof2001` | Boot progress | 66% of pixels as MAME |
| `kof2001h` | `kof2001` | Boot progress | 66% of pixels as MAME |
| `kof2002` | `kof2002` | Boot progress | 72% of pixels as MAME |
| `kof2002b` | `kof2002b` | Boot progress | 72% of pixels as MAME |
| `kof2003` | `kof2003` | Boot progress | 89% of pixels as MAME |
| `kof2003h` | `kof2003h` | Boot progress | 89% of pixels as MAME |
| `kof2k4se` | `kof2k4se` | Boot progress | 68% of pixels as MAME |
| `kof94` | `neobase` | Boot progress | 95% of pixels as MAME |
| `kof95` | `neobase` | Boot progress | 100% of pixels as MAME |
| `kof95a` | `neobase` | Boot progress | 97% of pixels as MAME |
| `kof95h` | `neobase` | Boot progress | 97% of pixels as MAME |
| `kof96` | `neobase` | Boot progress | 99% of pixels as MAME |
| `kof96a` | `neobase` | Boot progress | 99% of pixels as MAME |
| `kof96h` | `neobase` | Boot progress | 99% of pixels as MAME |
| `kof97` | `neobase` | Boot progress | 54% of pixels as MAME |
| `kof97h` | `neobase` | Boot progress | matches MAME |
| `kof97k` | `neobase` | Boot progress | matches MAME |
| `kof97oro` | `kof97oro` | Boot progress | 53% of pixels as MAME |
| `kof97pls` | `neobase` | Boot progress | matches MAME |
| `kof98` | `kof98` | Boot progress | 77% of pixels as MAME |
| `kof98a` | `kof98` | Boot progress | 77% of pixels as MAME |
| `kof98h` | `neobase` | Boot progress | 91% of pixels as MAME |
| `kof98k` | `kof98` | Boot progress | 77% of pixels as MAME |
| `kof98ka` | `kof98` | Boot progress | 77% of pixels as MAME |
| `kof99` | `kof99` | Boot progress | 38% of pixels as MAME |
| `kof99e` | `kof99` | Boot progress | 38% of pixels as MAME |
| `kof99h` | `kof99` | Boot progress | 38% of pixels as MAME |
| `kof99k` | `kof99` | Boot progress | 38% of pixels as MAME |
| `kof99ka` | `kof99k` | Boot progress | 38% of pixels as MAME |
| `kof99p` | `neobase` | Boot progress | 53% of pixels as MAME |
| `kog` | `kog` | Boot progress | 60% of pixels as MAME |
| `kotm` | `neobase` | Boot progress | matches MAME |
| `kotm2` | `neobase` | Boot progress | 93% of pixels as MAME |
| `kotm2a` | `neobase` | Boot progress | 93% of pixels as MAME |
| `kotm2p` | `neobase` | Boot progress | 93% of pixels as MAME |
| `kotmh` | `neobase` | Boot progress | matches MAME |
| `lans2004` | `lans2004` | Boot progress | 87% of pixels as MAME |
| `lastblad` | `neobase` | Boot progress | 86% of pixels as MAME |
| `lastbladh` | `neobase` | Boot progress | 90% of pixels as MAME |
| `lastbld2` | `neobase` | Boot progress | 1% of pixels as MAME |
| `lasthope` | `neobase` | Boot progress | 100% of pixels as MAME |
| `lastsold` | `neobase` | Boot progress | 68% of pixels as MAME |
| `lbowling` | `neobase` | Undumped chip | lbowling mcu hd6301v1p_k78.com: undumped in MAME |
| `legendos` | `neobase` | Boot progress | 93% of pixels as MAME |
| `lresort` | `neobase` | Boot progress | 73% of pixels as MAME |
| `lresortp` | `neobase` | Boot progress | 73% of pixels as MAME |
| `magdrop2` | `neobase` | Boot progress | 99% of pixels as MAME |
| `magdrop3` | `neobase` | Boot progress | 96% of pixels as MAME |
| `maglord` | `neobase` | Boot progress | 14% of pixels as MAME |
| `maglordh` | `neobase` | Boot progress | 14% of pixels as MAME |
| `mahretsu` | `neobase` | Boot progress | 50% of pixels as MAME |
| `marukodq` | `neobase` | Boot progress | 99% of pixels as MAME |
| `matrim` | `matrim` | Boot progress | 75% of pixels as MAME |
| `matrimbl` | `matrimbl` | Boot progress | 75% of pixels as MAME |
| `miexchng` | `neobase` | Boot progress | matches MAME |
| `minasan` | `neogeo_mj` | Boot progress | matches MAME |
| `moshougi` | `neobase` | Boot progress | 99% of pixels as MAME |
| `ms4plus` | `ms4plus` | Boot progress | 97% of pixels as MAME |
| `ms5plus` | `ms5plus` | Boot progress | 91% of pixels as MAME |
| `mslug` | `neobase` | Boot progress | 18% of pixels as MAME |
| `mslug2` | `neobase` | Boot progress | 69% of pixels as MAME |
| `mslug2t` | `neobase` | Boot progress | 79% of pixels as MAME |
| `mslug3` | `mslug3` | Boot progress | 16% of pixels as MAME |
| `mslug3a` | `mslug3a` | Boot progress | 16% of pixels as MAME |
| `mslug3b6` | `mslug3b6` | Boot progress | 96% of pixels as MAME |
| `mslug3h` | `mslug3h` | Boot progress | 16% of pixels as MAME |
| `mslug4` | `mslug4` | Boot progress | matches MAME |
| `mslug4h` | `mslug4` | Boot progress | matches MAME |
| `mslug5` | `mslug5` | Boot progress | 92% of pixels as MAME |
| `mslug5b` | `mslug5b` | Boot progress | 92% of pixels as MAME |
| `mslug5h` | `mslug5` | Boot progress | 92% of pixels as MAME |
| `mslugx` | `mslugx` | Boot progress | 93% of pixels as MAME |
| `mutnat` | `neobase` | Boot progress | 51% of pixels as MAME |
| `mvstemp` | `neobase` | No picture | uniform last frame |
| `nam1975` | `neobase` | Boot progress | 99% of pixels as MAME |
| `ncombat` | `neobase` | Boot progress | 88% of pixels as MAME |
| `ncombath` | `neobase` | Boot progress | 88% of pixels as MAME |
| `ncommand` | `neobase` | Boot progress | 90% of pixels as MAME |
| `neobombe` | `neobase` | Boot progress | 95% of pixels as MAME |
| `neocup98` | `neobase` | Boot progress | 14% of pixels as MAME |
| `neodrift` | `neobase` | Boot progress | 90% of pixels as MAME |
| `neomrdo` | `neobase` | Boot progress | 14% of pixels as MAME |
| `ninjamas` | `neobase` | Boot progress | 92% of pixels as MAME |
| `nitd` | `nitd` | Boot progress | 72% of pixels as MAME |
| `nitdbl` | `neobase` | Boot progress | 70% of pixels as MAME |
| `overtop` | `neobase` | Boot progress | 99% of pixels as MAME |
| `panicbom` | `neobase` | Boot progress | 98% of pixels as MAME |
| `pbobbl2n` | `neobase` | Boot progress | 66% of pixels as MAME |
| `pbobblen` | `neobase` | Boot progress | 99% of pixels as MAME |
| `pbobblenb` | `neobase` | Boot progress | 1% of pixels as MAME |
| `pgoal` | `neobase` | Boot progress | 97% of pixels as MAME |
| `pnyaa` | `pnyaa` | Boot progress | matches MAME |
| `pnyaaa` | `pnyaa` | Boot progress | matches MAME |
| `popbounc` | `popbounc` | Boot progress | 94% of pixels as MAME |
| `preisle2` | `preisle2` | Boot progress | 64% of pixels as MAME |
| `pspikes2` | `neobase` | Boot progress | 98% of pixels as MAME |
| `pulstar` | `neobase` | Boot progress | 84% of pixels as MAME |
| `puzzldpr` | `neobase` | Boot progress | 70% of pixels as MAME |
| `puzzledp` | `neobase` | Boot progress | 70% of pixels as MAME |
| `quizdai2` | `neobase` | Boot progress | 94% of pixels as MAME |
| `quizdais` | `neobase` | Boot progress | 48% of pixels as MAME |
| `quizdaisk` | `neobase` | Boot progress | 47% of pixels as MAME |
| `quizkof` | `neobase` | Boot progress | 24% of pixels as MAME |
| `quizkofk` | `neobase` | Boot progress | 24% of pixels as MAME |
| `ragnagrd` | `neobase` | Boot progress | 5% of pixels as MAME |
| `rbff1` | `neobase` | Boot progress | 12% of pixels as MAME |
| `rbff1a` | `neobase` | Boot progress | 12% of pixels as MAME |
| `rbff1k` | `neobase` | Boot progress | 12% of pixels as MAME |
| `rbff1ka` | `neobase` | Boot progress | 12% of pixels as MAME |
| `rbff2` | `neobase` | Boot progress | 98% of pixels as MAME |
| `rbff2h` | `neobase` | Boot progress | 98% of pixels as MAME |
| `rbff2k` | `neobase` | Boot progress | 98% of pixels as MAME |
| `rbffspec` | `neobase` | Boot progress | 89% of pixels as MAME |
| `rbffspeck` | `neobase` | Boot progress | 89% of pixels as MAME |
| `ridhero` | `neobase` | Boot progress | 98% of pixels as MAME |
| `ridheroh` | `neobase` | Boot progress | 97% of pixels as MAME |
| `roboarmy` | `neobase` | Boot progress | 4% of pixels as MAME |
| `roboarmya` | `neobase` | Boot progress | 4% of pixels as MAME |
| `rotd` | `rotd` | Boot progress | 84% of pixels as MAME |
| `rotdh` | `rotd` | Boot progress | 19% of pixels as MAME |
| `s1945p` | `s1945p` | Boot progress | 54% of pixels as MAME |
| `samsh5sp` | `samsh5sp` | Boot progress | 29% of pixels as MAME |
| `samsh5sph` | `samsh5sp` | Boot progress | 31% of pixels as MAME |
| `samsh5spho` | `samsh5sp` | Boot progress | 31% of pixels as MAME |
| `samsho` | `neobase` | Boot progress | 96% of pixels as MAME |
| `samsho2` | `neobase` | Boot progress | 7% of pixels as MAME |
| `samsho2k` | `neobase` | Boot progress | 48% of pixels as MAME |
| `samsho2ka` | `neobase` | Boot progress | 48% of pixels as MAME |
| `samsho3` | `neobase` | Boot progress | 95% of pixels as MAME |
| `samsho3h` | `neobase` | Boot progress | 95% of pixels as MAME |
| `samsho4` | `neobase` | Boot progress | 74% of pixels as MAME |
| `samsho4k` | `neobase` | Boot progress | matches MAME |
| `samsho5` | `samsho5` | Boot progress | 35% of pixels as MAME |
| `samsho5a` | `samsho5` | Boot progress | 35% of pixels as MAME |
| `samsho5b` | `samsho5b` | Boot progress | 35% of pixels as MAME |
| `samsho5h` | `samsho5` | Boot progress | 35% of pixels as MAME |
| `samshoh` | `neobase` | Boot progress | 96% of pixels as MAME |
| `savagere` | `neobase` | Boot progress | 32% of pixels as MAME |
| `sbp` | `sbp` | Boot progress | 96% of pixels as MAME |
| `sdodgeb` | `neobase` | Boot progress | 6% of pixels as MAME |
| `sengoku` | `neobase` | Boot progress | 25% of pixels as MAME |
| `sengoku2` | `neobase` | Boot progress | 99% of pixels as MAME |
| `sengoku3` | `sengoku3` | Boot progress | 66% of pixels as MAME |
| `sengoku3a` | `sengoku3` | Boot progress | 66% of pixels as MAME |
| `sengokuh` | `neobase` | Boot progress | 25% of pixels as MAME |
| `shocktr2` | `neobase` | Boot progress | 88% of pixels as MAME |
| `shocktro` | `neobase` | Boot progress | 98% of pixels as MAME |
| `shocktroa` | `neobase` | Boot progress | 98% of pixels as MAME |
| `socbrawl` | `neobase` | Boot progress | 42% of pixels as MAME |
| `socbrawlh` | `neobase` | Boot progress | 42% of pixels as MAME |
| `sonicwi2` | `neobase` | Boot progress | 66% of pixels as MAME |
| `sonicwi3` | `neobase` | Boot progress | 99% of pixels as MAME |
| `spinmast` | `neobase` | Boot progress | 16% of pixels as MAME |
| `ssideki` | `fatfur2` | Boot progress | 1% of pixels as MAME |
| `ssideki2` | `neobase` | Boot progress | 100% of pixels as MAME |
| `ssideki3` | `neobase` | Boot progress | matches MAME |
| `ssideki4` | `neobase` | Boot progress | matches MAME |
| `stakwin` | `neobase` | Boot progress | 12% of pixels as MAME |
| `stakwin2` | `neobase` | Boot progress | 85% of pixels as MAME |
| `stakwindev` | `neobase` | Boot progress | 99% of pixels as MAME |
| `strhoop` | `neobase` | Boot progress | 62% of pixels as MAME |
| `superspy` | `neobase` | Boot progress | 37% of pixels as MAME |
| `svc` | `svc` | Boot progress | 69% of pixels as MAME |
| `svcboot` | `svcboot` | Boot progress | 69% of pixels as MAME |
| `svcplus` | `svcplus` | Boot progress | 67% of pixels as MAME |
| `svcplusa` | `svcplusa` | Boot progress | 67% of pixels as MAME |
| `svcsplus` | `svcsplus` | Boot progress | 68% of pixels as MAME |
| `tophuntr` | `neobase` | Boot progress | 22% of pixels as MAME |
| `tophuntrh` | `neobase` | Boot progress | 22% of pixels as MAME |
| `tpgolf` | `neobase` | Boot progress | matches MAME |
| `trally` | `neobase` | Undumped chip | trally mcu hd6301v1p_m58_neo-coma: undumped in MAME |
| `turfmast` | `neobase` | Boot progress | 6% of pixels as MAME |
| `twinspri` | `neobase` | Boot progress | 21% of pixels as MAME |
| `twsoc96` | `neobase` | Boot progress | 6% of pixels as MAME |
| `viewpoin` | `neobase` | Boot progress | 95% of pixels as MAME |
| `viewpoinp` | `neobase` | Boot progress | 95% of pixels as MAME |
| `vliner` | `vliner` | Boot progress | 86% of pixels as MAME |
| `vliner53` | `vliner` | Boot progress | 86% of pixels as MAME |
| `vliner54` | `vliner` | Boot progress | 86% of pixels as MAME |
| `vliner6e` | `vliner` | Boot progress | 86% of pixels as MAME |
| `vliner7e` | `vliner` | Boot progress | 86% of pixels as MAME |
| `wakuwak7` | `neobase` | Boot progress | 92% of pixels as MAME |
| `wh1` | `neobase` | Boot progress | 79% of pixels as MAME |
| `wh1h` | `neobase` | Boot progress | 79% of pixels as MAME |
| `wh1ha` | `neobase` | Boot progress | 79% of pixels as MAME |
| `wh2` | `neobase` | Boot progress | 9% of pixels as MAME |
| `wh2h` | `neobase` | Boot progress | 9% of pixels as MAME |
| `wh2j` | `neobase` | Boot progress | 69% of pixels as MAME |
| `whp` | `neobase` | Boot progress | 100% of pixels as MAME |
| `wjammers` | `neobase` | Boot progress | 6% of pixels as MAME |
| `zedblade` | `neobase` | Boot progress | matches MAME |
| `zintrckb` | `neobase` | Boot progress | 83% of pixels as MAME |
| `zupapa` | `zupapa` | Boot progress | matches MAME |
