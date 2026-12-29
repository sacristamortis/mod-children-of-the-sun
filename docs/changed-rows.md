# Rows of the original game that this module changes

Everything else it writes lies inside its own numbers (`docs/numbers.md`). `tools/uninstall-world.sql` puts all of this back.

| Table | Row | What |
|---|---|---|
| `quest_template` | 9164 | QuestDescription |
| `quest_template` | 9167 | QuestDescription |
| `creature` | 5775 | id |
| `creature` | 6224 | id |
| `creature` | 5662 | id |
| `creature` | 5774 | id |
| `creature` | 5744 | id |
| `creature` | 6225 | id |
| `creature` | 5673 | id |
| `creature` | 6088 | id |
| `creature` | 5835 | id |
| `creature` | 5832 | id |
| `creature` | 5745 | id |
| `creature` | 5690 | id |
| `creature` | 5692 | id |
| `creature` | 5670 | id |
| `creature` | 6867 | position_x, position_y, position_z, orientation |
| `creature` | 81818 | removed |
| `creature` | 81828 | removed |
| `smart_scripts` | 1709300 9 9 0 | event_param1, event_param2, action_type, action_param1, comment |
| `smart_scripts` | 1709300 9 10 0 | action_type, action_param1, target_type, target_x, target_y, target_z, comment |
| `smart_scripts` | 1709300 9 12 0 | new row |
| `item_template` | 18348 | AllowableClass |
| `creature_text` | 3946 0 0 | Language |
| `creature_text` | 3946 1 0 | Language |
| `creature_text` | 3946 2 0 | Language |
| `creature_text` | 3946 3 0 | Language |
| `creature_text` | 3946 4 0 | Language |
| `gameobject_template_addon` | 19027 | faction |
| `quest_template` | 9811 | LogTitle, QuestDescription |
| `quest_offer_reward` | 9811 | RewardText, Emote1, Emote2, Emote3, EmoteDelay2, EmoteDelay3 |
| `quest_details` | 9811 | new row |
| `quest_template` | 9812 | LogTitle, QuestDescription |
| `quest_offer_reward` | 9812 | RewardText, Emote1, Emote2, Emote3, EmoteDelay2, EmoteDelay3 |
| `quest_details` | 9812 | new row |
| `quest_template` | 9813 | LogTitle, QuestDescription |
| `quest_offer_reward` | 9813 | RewardText, Emote1, Emote2, EmoteDelay2 |
| `quest_details` | 9813 | new row |
| `quest_template` | 9437 | QuestDescription |
| `quest_request_items` | 9437 | CompletionText |
| `quest_offer_reward` | 9437 | RewardText, Emote1, Emote2, Emote3, EmoteDelay2, EmoteDelay3 |
| `quest_details` | 9437 | Emote1, Emote2, Emote3, Emote4, EmoteDelay2, EmoteDelay3, EmoteDelay4 |
| `quest_template` | 7481 | QuestDescription |
| `conditions` | 7461 (two new rows) | The Madness Within opens for the Horde after Enough for Everyone (121181), for the Alliance as before |
| `item_template` | 1699, 5438, 22899, 5401, 7680, 9443, 4431, 10650, 11024, 4839, 9549, 11198, 11171, 13159, 20024, 11609, 2891, 20432, 20739, 6498, 14362, 17224, 22474, 2793, 22933, 23026, 22896, 20416, 20418, 20419, 20420, 23443, 23186, 20433, 6770, 5389, 6768, 5400, 19860, 23990, 18158, 4620, 18122, 20488, 18439, 16116, 20782, 21053, 20783, 24535, 21276 | unused items, borrowed: name, use and values |
| `quest_details`, `quest_offer_reward`, `quest_request_items` | 363 rows of blood elf quest givers | gestures only, and only where nobody else has changed the row |
