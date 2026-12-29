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

**World of Warcraft: Children of the Sun** is a story-driven Classic+ expansion for the Blood Elves. A series of quest expansions that slowly build towards the discovery of Dire Maul, and the secret that doomed its people. The campaign adds quests to the various Blood Elf NPC's in the vanilla world, and introduces new phased content in Azshara. Of around 117 quests, ranging from level 1 to 60, it adds to the lore of Dire Maul, and the uncanny similarities of their own plight, and that of the old city.

## Features

<img src="assets/dire-maul-campaign.png">

The Blood Elves story abruptly ended after Ghostlands, which continued only after the Dark Portal at level 60; though many Blood Elven advisors have been placed throughout Azeroth. As such, their presence now builds towards the great mystery of Eldre'Thalas; Dire Maul. Each advisor throughout the world finds glimpses of this ancient city, and the promise it holds for their own plight. **The Children of the Sun** creates a long build up for the end-game content, with a few alterations at the end; such as the introduction of alternative versions of Quel'Serrar for spellcasters and hunters; reworked original quests, and a connected narrative from level 1 to 60.

<img src="assets/phased-events.png">

As with **Ashes of Lordaeron**, phased events are present here as well; from small narrative moments between two characters, the battle for Deatholme, to reliving the memory of the fall of Eldarath in Azshara, 10,000 years ago. Overworld content has also received small consequences that remain throughout your character's playthrough: certain NPC's will disappear depending on their quest resolution, previously dangerous areas will become friendly.

<img src="assets/scripted-battles.png">

To compliment the phased events, and give solo play a viable approach, followers accompany you into dangerous areas and fight by your side. During the fall of Eldarath, you stand against the Burning Legion with its Night Elven defenders, fighting to the last. A new mechanic has been added to these events, where if you die, another friendly NPC will haul you back up on spot so you can fight again (no resurrection or corpse running required). To make the player feel as if he's part of the struggle, NPC kills count towards your own, so there is no rush for who will give the killing blow.

## Update v1.1.0

<img src="assets/update-110.png">

A **new update is out**, bringing a lot of bug fixes, some polished events, and the Horde version of the Scythe of Elune quest line: where you experience the events leading up to the Dark Rider questline in Duskwood, and face the mysterious riders in black. To make their presence a real threat, two riders constantly patrol through Duskwood and Deadwind Pass, searching for the elusive Scythe of Elune (the roads are no longer safe, so be careful when exploring those two zones).

The quest line also builds towards the Karazhan content in The Burning Crusade, promising things yet to come.

Besides the new quest line, Dire Maul content has received considerable event implementation, with more interactivity as you progress through its quests.


## Requirements
- AzerothCore WotLK, master branch. Developed and tested at commit `5b770ccdfaca790c0037c6ca0a753a39e0202c91` (28 Nov 2026).
- A WoW 3.3.5a (12340) client.
- [**mod-cornerstone**](https://github.com/sacristamortis/mod-cornerstone) 1.1.0 or newer, the shared base of these campaigns. It brings the client patch `patch-X.MPQ`.
- [mod-individual-progression](https://github.com/ZhengPeiRu21/mod-individual-progression).
- In `worldserver.conf`: `EnablePlayerSettings = 1` and `DBC.EnforceItemAttributes = 0`, as Individual Progression asks for too. Without the first one the scenes forget what a character has already done.

It works with [**The Ashes of Lordaeron**](https://github.com/sacristamortis/mod-ashes-of-lordaeron) on the same server or without it. Neither needs the other.

## Installation
1. Back up your world and character databases.
2. Put `mod-cornerstone` and this module into the `modules` folder of your AzerothCore source. The folders must be called exactly `mod-cornerstone` and `mod-children-of-the-sun`: a ZIP from GitHub's green button unpacks as `...-main`, so rename it, or take the ZIP of the release. Run CMake and build the server again.
3. Follow the README of mod-cornerstone for the client patch and the server maps. Delete the client's `Cache` folder.
4. Start the worldserver. The SQL applies by itself, also over an older version. Coming from 1.0.0, update mod-cornerstone to 1.1.0 at the same time: every player needs its new `patch-X.MPQ`, and the server needs new maps.

**After an update of mod-individual-progression** run `tools/reapply.sql` on the world database and restart the server.

**To remove the module** take it out, build again and run `tools/uninstall-world.sql` with the server stopped. mod-cornerstone and other mods stay as they are. Finished quests stay with the characters.

## License and Disclaimer
See `LICENSE`.

Children of the Sun is an independent, unofficial, non-commercial fan project. It is not affiliated with, endorsed by, sponsored by, or associated with Blizzard Entertainment or Microsoft. World of Warcraft, Warcraft III, Warcraft, and their associated characters, locations, trademarks, artwork, and intellectual property belong to their respective rights holders.
