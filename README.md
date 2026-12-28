<h1 align="center">World of Warcraft: Children of the Sun</h1>
<div align="center">

![Status](https://img.shields.io/badge/Status-Complete-green)
![Platform](https://img.shields.io/badge/Platform-AzerothCore-blue)
![Client](https://img.shields.io/badge/Client-3.3.5a-red)
![Campaign](https://img.shields.io/badge/Campaign-Level_1--60-gold)
![Experience](https://img.shields.io/badge/Experience-Classic+-darkgreen)

</div>

<p align="center">
  <img src="assets/children-of-the-sun-logo.png" width="400">
</p>

**World of Warcraft: Children of the Sun** is a story-driven Classic+ expansion for the Blood Elves. A series of quest expansions that slowly build towards the discovery of Dire Maul, and the secret that doomed its people. The campaign adds quests to the various Blood Elf NPC's in the vanilla world, and introduces new phased content in Azshara. Of around 108 quests, ranging from level 1 to 60, it adds to the lore of Dire Maul, and the uncanny similarities of their own plight, and that of the old city.

## Requirements
- AzerothCore WotLK, master branch. Developed and tested at commit `5b770ccdfaca790c0037c6ca0a753a39e0202c91` (28 Nov 2026).
- A WoW 3.3.5a (12340) client.
- [**mod-cornerstone**](https://github.com/sacristamortis/mod-cornerstone) 1.0.0 or newer, the shared base of these campaigns. It brings the client patch `patch-X.MPQ`.
- [mod-individual-progression](https://github.com/ZhengPeiRu21/mod-individual-progression).
- In `worldserver.conf`: `EnablePlayerSettings = 1` and `DBC.EnforceItemAttributes = 0`, as Individual Progression asks for too. Without the first one the scenes forget what a character has already done.

It works with [**The Ashes of Lordaeron**](https://github.com/sacristamortis/mod-ashes-of-lordaeron) on the same server or without it. Neither needs the other.

## Installation
1. Back up your world and character databases.
2. Put `mod-cornerstone` and this module into the `modules` folder of your AzerothCore source. The folders must be called exactly `mod-cornerstone` and `mod-children-of-the-sun`: a ZIP from GitHub's green button unpacks as `...-main`, so rename it, or take the ZIP of the release. Run CMake and build the server again.
3. Follow the README of mod-cornerstone for the client patch and the server maps. Delete the client's `Cache` folder.
4. Start the worldserver. The SQL applies by itself, also over an older version.

**After an update of mod-individual-progression** run `tools/reapply.sql` on the world database and restart the server.

**To remove the module** take it out, build again and run `tools/uninstall-world.sql` with the server stopped. mod-cornerstone and other mods stay as they are. Finished quests stay with the characters.

## License and Disclaimer
See `LICENSE`.

Children of the Sun is an independent, unofficial, non-commercial fan project. It is not affiliated with, endorsed by, sponsored by, or associated with Blizzard Entertainment or Microsoft. World of Warcraft, Warcraft III, Warcraft, and their associated characters, locations, trademarks, artwork, and intellectual property belong to their respective rights holders.
