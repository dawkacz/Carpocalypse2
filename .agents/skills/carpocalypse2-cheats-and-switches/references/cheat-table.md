# Carmageddon II cheat table

`gKev_keys` in `src/carma2/common/controls.c` is `code`, `code2`, function, argument. The source copies `code` into `code2`. The pairs below are the ones `KevKeyService` actually produces. Replace only `code2`.

Rows marked recovered are strings found by search that hash to the retail pair. The game never stores the spelling, so they activate the cheat. They are not confirmed as the original words.

| code | code2 | string | argument / effect | spelling |
| --- | --- | --- | --- | --- |
| a11ee75d | f805eddd | sblqhpsyngswyrzzynbdcpppjnwvzyedtvj | SetFlag 0xa11ee75d, edit mode including net games | recovered |
| 398da28c | 44339dd4 | lapmylovepump | SetFlag 0x564e78b9, single-player edit mode | original |
| 7dc510f3 | 65c61537 | iwishicouldflyrightuptothesky | SetFlag2, flight | original |
| 309e4f55 | ecc7daaf | smartbastard | FinishRace | original |
| 1bcbe148 | 040161b1 | wetwet | GetPowerup 0x00 credit bonus | original |
| 1d5e7725 | 0ed62a70 | gluglug | GetPowerup 0x01 mega bonus | original |
| 22c65063 | e4331bc8 | stickits | GetPowerup 0x02 pedestrians stuck | original |
| 1a37d28a | 139787e4 | megabum | GetPowerup 0x03 giant pedestrians | original |
| 1dcba360 | 1e38bfa1 | twatoff | GetPowerup 0x04 explosive pedestrians | original |
| 24c99afb | d908f952 | clintonco | GetPowerup 0x05 hot rod | original |
| 200c1bd4 | 663de391 | fastbast | GetPowerup 0x06 fast pedestrians | original |
| 252a2e6b | 3304d647 | supacocks | GetPowerup 0x07 invincibility | original |
| 218f555c | e2d3ac58 | tingting | GetPowerup 0x08 free repairs | original |
| 1fc7655b | a12f9258 | mingming | GetPowerup 0x09 instant repairs | original |
| 2b2e6891 | 4bd611c2 | stopsnatch | GetPowerup 0x0a toggle timer | original |
| 2db8b34a | 4418ac58 | watersport | GetPowerup 0x0b underwater | original |
| 3001467e | b323f944 | timmytitty | GetPowerup 0x0c time bonus | original |
| 23968eda | 9259246e | clangclang | GetPowerup 0x0d trashed bodywork | original |
| 1f3baa55 | 56c505a9 | bluebalz | GetPowerup 0x0f frozen opponents | original |
| 214a2558 | 56cbf421 | bluepigz | GetPowerup 0x10 frozen police | original |
| 373ae69a | ef8c998f | swiftyshifty | GetPowerup 0x11 turbo opponents | original |
| 327ebd75 | 605a9e3e | pigsmightfly | GetPowerup 0x12 turbo police | original |
| 350c0384 | 73e576d2 | mooningminnie | GetPowerup 0x13 lunar gravity | original |
| 17f03c24 | 0071650c | tilty | GetPowerup 0x14 pinball | original |
| 32aeca21 | 689d3168 | stickytyres | GetPowerup 0x15 wall climbing | original |
| 191841aa | 10fbd770 | jigajig | GetPowerup 0x16 bouncy | original |
| 26026896 | 630e5fa9 | mrwobbley | GetPowerup 0x17 jelly suspension | original |
| 2440ca1b | 2e68304c | dotaction | GetPowerup 0x18 pedestrians on map | original |
| 37a11b1b | 6820b87d | fryingtonight | GetPowerup 0x19 pedestrian electric ray | original |
| 2f2ea509 | 6bb804b7 | wotatwatami | GetPowerup 0x1a slippery tires | original |
| 28f522f1 | 2f52f8c0 | stuffitup | GetPowerup 0x1b damage magnifier | original |
| 26c15553 | ba19a354 | eyepopper | GetPowerup 0x20 instant handbrake | original |
| 3964b52b | 40c94648 | angelmolesters | GetPowerup 0x21 immortal pedestrians | original |
| 18bf123a | 0080c0a9 | whizz | GetPowerup 0x22 turbo | original |
| 2a439e13 | 3356c0b0 | supawhizz | GetPowerup 0x23 mega turbo | original |
| 28769902 | 50a5d8d1 | lemmingize | GetPowerup 0x24 disable pedestrian AI | original |
| 2d5aa4e5 | 427f9d82 | takemetakeme | GetPowerup 0x25 suicidal pedestrians | original |
| 1e73b354 | 17741619 | pillpop | GetPowerup 0x26 five recovery vouchers | original |
| 1cac0a7c | 0a461bb1 | bigtwat | GetPowerup 0x27 solid granite car | original |
| 1e3c613a | 6b56e92c | duffride | GetPowerup 0x28 rock springs | original |
| 2f4c3519 | 082321f8 | bloodyhippy | GetPowerup 0x29 drug mode | original |
| 21f0d261 | dae090b9 | rubberup | GetPowerup 0x2a grip tyres | original |
| 1c727344 | 78f65c91 | goodhead | GetPowerup 0x2b stupid heads | original |
| 2f574845 | 75ff1428 | stiffspasms | GetPowerup 0x2c mutant corpses | original |
| 1f0601e3 | 9455c4c8 | ledsleds | GetPowerup 0x2d jupiter gravity | original |
| 26219ff3 | fdfd8b46 | easypeasy | GetPowerup 0x2f slow pedestrians | original |
| 26afbb31 | e3275e40 | tinytoss | GetPowerup 0x30 mini pedestrians | original |
| 25205546 | cf86a14c | furkinell | GetPowerup 0x31 turbo bastard nitros | original |
| 1a0a8e5b | 02035340 | hotass | GetPowerup 0x33 afterburner | original |
| 1bdea925 | 5d98fd0c | didedodi | GetPowerup 0x34 mines | original |
| 2d4dd2a9 | f01ba696 | liquidlunge | GetPowerup 0x35 oil slicks | original |
| 2e7a7505 | 8920e4f6 | skippypoos | GetPowerup 0x36 kangaroo | original |
| 17290940 | 00901801 | zazaz | GetPowerup 0x37 pedestrian annihilator | original |
| 1d4e7a9c | 030e2650 | powpow | GetPowerup 0x38 repulse opponents | original |
| 3579d64a | 3d2e34c3 | oohmessymess | GetPowerup 0x39 dismemberfest | original |
| 28f4d49c | b3418148 | xrayspeks | GetPowerup 0x3a ethereal pedestrians | original |
| 1d6ba9c3 | 0e017749 | getdown | GetPowerup 0x3b grooving pedestrians | original |
| 310971ab | cb973702 | mrmainwaring | GetPowerup 0x3c panicked pedestrians | original |
| 28451eeb | 30ff63cb | fartsuits | GetPowerup 0x3d helium pedestrians | original |
| 1ebfa5ba | 92e034ec | largeone | GetPowerup 0x3e angry pedestrians | original |
| 27079773 | d1ef511c | hippotart | GetPowerup 0x3f fat pedestrians | original |
| 388de72c | 047a8dca | bloodyartists | GetPowerup 0x40 stick insects | original |
| 1a0da9fc | 0180e010 | cowcow | GetPowerup 0x41 pedestrian repulsor | original |
| 2975a10c | efd65f5d | osostrong | GetPowerup 0x42 extra armour | original |
| 1e5cc6ca | 17b76391 | osofast | GetPowerup 0x43 extra power | original |
| 250c6f99 | bdda24cc | osonasty | GetPowerup 0x44 extra offense | original |
| 33950e49 | 2890738c | osoversatile | GetPowerup 0x45 extra everything | original |
| 4e5f487a | 3dc635b8 | osostrongsostrong | GetPowerup 0x46 double extra armour | original |
| 3815584c | 91bbc26e | osofastsofast | GetPowerup 0x47 double extra power | original |
| 459732b2 | b571e010 | osonastysonasty | GetPowerup 0x48 double extra offense | original |
| 62871003 | 79b15084 | osoversatilesoversatile | GetPowerup 0x49 double extra everything | original |
| 2d72ebb4 | 5fd4d3ca | stringvest | GetPowerup 0x4a maximum armour | original |
| 2c3be2aa | 90e0eb9c | vastnesses | GetPowerup 0x4b maximum power | original |
| 2b2be28b | 30e0eb7b | fistnesses | GetPowerup 0x4c maximum offense | original |
| 29be089d | 635ceb96 | skegnesses | GetPowerup 0x4d maximum everything | original |
| 4897982d | 06c4fa99 | thatsalotofarmour | GetPowerup 0x4e extra armour slot | original |
| 44d50f49 | 010edb42 | thatsalotofpower | GetPowerup 0x4f extra power slot | original |
| 403afae5 | 0104a7d2 | thatsalotofoffal | GetPowerup 0x50 extra offense slot | original |
| 45c19e5e | 011b2cf9 | thatsalotofslots | GetPowerup 0x51 extra slots | original |
| 2f790ebd | 2fd87f6b | strongbones | GetPowerup 0x52 bonus armour slots | original |
| 244f60c9 | 31f4fda3 | fastbones | GetPowerup 0x53 bonus power slots | original |
| 2b0794d3 | 12927dc9 | nastybones | GetPowerup 0x54 bonus offense slots | original |
| 2a44b628 | 0c3e7edb | loadsabones | GetPowerup 0x55 bonus slots | original |
| 2998e46d | 1360a63e | randypandy | GetPowerup 0x56 random APO | original |
| 23248728 | c84d9d51 | randypot | GetPowerup 0x57 random APO potential | original |
| 289c1822 | 136e9fc3 | randyquaid | GetPowerup 0x58 random good APO | original |
| 35abb7d0 | a08da57c | eveningoccifer | GetPowerup 0x5a drunk driving | original |
| 1c1fdd92 | 01dd060c | fryfry | GetPowerup 0x5b pedestrian flamethrower | original |
| 253069c1 | 4972796a | ineedapill | GetPowerup 0x5c pedestrian valium | original |
| 33ca4873 | 3b005b24 | oypowerupno | GetPowerup 0x5d no powerups | original |
| 1f56cde5 | 8f213aae | bigdangle | GetPowerup 0x5e mutant tail | original |
| 1784995b | 0163c389 | bonbon | GetPowerup 0x60 slaughter mortar | original |
| 3003eccb | 1d74f36f | gotoinfrared | GetPowerup 0x61 cloaking device | original |
| 4b054b60 | 6b6736cb | ezpzkballxxewazon | RichardsSphere, steel ball | recovered |

Menu-only, already correct in `CheckForCheatingGits`, not a `gKev_keys` row: `mwucuzysfuyhtqwxepvu` is `616fb8e4:7c6100a8` (recovered) and marks the game completed.
