// Act One: what is said, and by whom.
#pragma once
namespace
{
using namespace Cots;
enum Who : uint32 { Mir, Val, Lor, Syl, Thr };
// wait: before the line, in milliseconds. emote: a gesture with it. action: told as something he does, not as something he says.
struct Line { Who who; uint32 wait, emote; bool action; char const* text; };
constexpr bool Does = true, Says = false;

constexpr Line OnTheRoad[] = { { Mir, 0, 0, Says, "The grass is two shades greener on this side. Remarkable! Keep walking, I shall remember it." } };
constexpr Line InAFight[] = { { Mir, 0, EMOTE_ONESHOT_EXCLAMATION, Says, "The satchel! Guard the satchel!" } };
constexpr Line OnTheBridge[] = { { Mir, 1500, 0, Says, "So this is the border between the living and the dead. I had expected something more impressive." } };
constexpr Line AfterSoil[] = {
    { Val, 2000, EMOTE_ONESHOT_QUESTION, Says, "A scholar, alone, in the middle of a war. What could be worth that risk?" },
    { Mir, 4500, EMOTE_ONESHOT_TALK, Says, "The land itself, ranger. You defend it. I intend to restore it." },
    { Val, 5500, 0, Does, "Valanna studies the jars for a moment. Then she moves her cloak aside and makes room by the fire." },
    { Val, 5500, EMOTE_ONESHOT_TALK, Says, "The academy has greater names than yours. Where are they?" },
    { Mir, 3750, EMOTE_ONESHOT_TALK, Says, "In Silvermoon, debating whether it can be done." } };
constexpr Line CountingSentries[] = {
    { Mir, 500, EMOTE_ONESHOT_POINT, Says, "Eleven sentries on the left terrace." },
    { Val, 3500, 0, Says, "Twelve. One is standing behind the brazier. Look again, scholar." } };
constexpr Line FirstNecromancer[] = {
    { Mir, 1000, 0, Says, "That one was alive. A living man, and he served them by choice." },
    { Val, 5000, 0, Says, "He made his choice, and we have answered it. Keep moving." } };
constexpr Line OnTheStairs[] = { { Mir, 500, 0, Says, "The wards on these stairs are exquisite. What a waste of a brilliant mind!" } };
constexpr Line BeforeLorthemar[] = {
    { Lor, 1500, EMOTE_ONESHOT_QUESTION, Says, "Which of you held the command?" },
    { Val, 3500, EMOTE_ONESHOT_TALK, Says, "Nobody, my lord. We required no officer." },
    { Lor, 3500, 0, Does, "The guards stare straight ahead." },
    { Lor, 3500, EMOTE_ONESHOT_TALK, Says, "I shall remember that when I next appoint one." } };
constexpr Line BeforeSylvanas[] = {
    { Syl, 1500, EMOTE_ONESHOT_QUESTION, Says, "That grip on the bow. Who taught you?" },
    { Val, 3500, EMOTE_ONESHOT_TALK, Says, "Captain Helios, my lady. He learned it from you." },
    { Syl, 3500, 0, Does, "Sylvanas is the first to look away." } };
constexpr Line BeforeThrall[] = {
    { Thr, 1500, EMOTE_ONESHOT_QUESTION, Says, "And your companions? Are they soldiers as well?" },
    { Val, 4000, EMOTE_ONESHOT_TALK, Says, "A ranger of the Farstriders, Warchief." },
    { Mir, 3000, EMOTE_ONESHOT_TALK, Says, "A scholar. I study dead soil, and how it may be restored." },
    { Thr, 4000, EMOTE_ONESHOT_TALK, Says, "Then Durotar should interest you. Hardly anything grows here, and my people call it home." },
    { Mir, 6000, 0, Does, "Mirveda bows. For once, she has no correction to offer." } };

constexpr char const* Names[] = { "Elithas.", "Morwenna.", "Jastor.", "Jastor's brother, Belorin.", "Sariel." };
constexpr char const* TravelerLines[] = {
    "Savages? My dear $c, that was an observation!",
    "Do you know who my uncle is? Very well, I am leaving. He shall hear of this!",
    "The ale is an outrage! I have had nine of them, and not one was fit to drink." };

// Overheard. Everyone here is Blizzard's and stands where he always stands; the number is his spawn.
struct Heard { uint32 spawn, wait, emote; bool action; char const* text; };
// need: only after this quest. until: only before that one. range: how near the first speaker has to be.
struct Talk { uint32 map, need, until; std::vector<Heard> lines; float range = 16.0f; };
inline std::vector<Talk> const Talks = {
    { 530, 0, 0, { { 55353, 0, EMOTE_ONESHOT_TALK, Says, "The hunger wakes little Aelia every night. The healers have nothing left to try." },
                   { 57027, 5000, EMOTE_ONESHOT_TALK, Says, "Our prince will return from Outland with a cure. He has given his word." },
                   { 55353, 4500, EMOTE_ONESHOT_TALK, Says, "She sets a candle on the steps of the inn for him each evening." },
                   { 57027, 4000, EMOTE_ONESHOT_YES, Says, "Then he will have no trouble finding the way." } } },
    { 530, 0, LeavingTheSanctum, { { MirvedaSpawn, 0, 0, Says, "Twenty-eight. Twenty-nine. Thirty." },
                   { MirvedaSpawn, 3000, 0, Does, "The seedling in her hand crumbles." },
                   { MirvedaSpawn, 3000, EMOTE_ONESHOT_NO, Says, "Thirty heartbeats. Always thirty." } } },
    { 530, 0, 0, { { 81999, 0, EMOTE_ONESHOT_EXCLAMATION, Says, "Thirty paces, and not a single arrow in the center. Disgraceful!" },
                   { 82007, 4000, EMOTE_ONESHOT_NO, Says, "This bow pulls to the left." },
                   { 81999, 3000, EMOTE_ONESHOT_TALK, Says, "Every bow pulls to the left in the hands of an amateur. Again!" },
                   { 82007, 4000, EMOTE_ONESHOT_SALUTE, Says, "Ten more arrows, then." } } },
    { 530, NamesOfTheDead, TraitorsTower, { { 82000, 0, EMOTE_ONESHOT_QUESTION, Says, "Valanna buried all five of them by name?" },
                   { 81911, 3000, EMOTE_ONESHOT_YES, Says, "All five, within sight of the trolls. The lieutenant could not name a single one of them." },
                   { 82000, 5500, EMOTE_ONESHOT_TALK, Says, "Then we know which of the two deserves the command." } } },
    { 530, TraitorsTower, 0, { { 82000, 0, EMOTE_ONESHOT_TALK, Says, "Dar'Khan is dead. Three people did what our entire army could not." },
                   { 81911, 4500, EMOTE_ONESHOT_TALK, Says, "Three capable people. The army had a hundred officers." },
                   { 82000, 4000, EMOTE_ONESHOT_LAUGH, Says, "Silvermoon will call it a miracle." },
                   { 81911, 3000, EMOTE_ONESHOT_TALK, Says, "Silvermoon always does when somebody competent is put in charge." } } },
    { 530, 0, 0, { { 81735, 0, EMOTE_ONESHOT_QUESTION, Says, "Why do your people plant flowers in front of a barracks?" },
                   { 81736, 4000, EMOTE_ONESHOT_QUESTION, Says, "To remind the soldiers what they defend. What do yours plant?" },
                   { 81735, 4000, EMOTE_ONESHOT_TALK, Says, "Our enemies." } } },
    { 530, 0, 0, { { 81736, 0, EMOTE_ONESHOT_TALK, Says, "You have not blinked since noon. It unsettles my visitors." },
                   { 81734, 4000, EMOTE_ONESHOT_QUESTION, Says, "Should I?" },
                   { 81736, 3000, EMOTE_ONESHOT_TALK, Says, "It would be a courtesy." },
                   { 81734, 3000, 0, Does, "Dame Auriferous blinks, one eye after the other." } } },
    { 530, 0, TraitorsTower, { { 81716, 0, 0, Does, "Magister Darenis looks at his trembling hands, and folds them behind his back." },
                   { 81716, 5000, EMOTE_ONESHOT_TALK, Says, "A draft. Nothing more." } } },
    { 1, 0, 0, { { 3371, 0, EMOTE_ONESHOT_TALK, Says, "That elf ambassador's been in with the Warchief since sunup." },
                   { 6555, 4000, EMOTE_ONESHOT_QUESTION, Says, "What does she want?" },
                   { 3371, 3000, EMOTE_ONESHOT_NO, Says, "Don't know. She smiled at me when she came out. I checked my purse." },
                   { 6555, 4500, EMOTE_ONESHOT_LAUGH, Says, "Hah! Smart." } } },
    { 1, HighestEsteem, 0, { { 11793, 0, EMOTE_ONESHOT_EXCLAMATION, Says, "That elf called our ale an outrage!" },
                   { 6566, 3000, EMOTE_ONESHOT_TALK, Says, "He drank nine of them." },
                   { 11793, 3000, EMOTE_ONESHOT_TALK, Says, "Ten. Then he paid for the whole table!" },
                   { 6566, 3000, EMOTE_ONESHOT_LAUGH, Says, "Hah! He can insult it again tomorrow." } } },
    { 0, 0, 0, { { 17646, 0, EMOTE_ONESHOT_TALK, Says, "The advisor inquired after my health." },
                   { 17622, 3000, EMOTE_ONESHOT_QUESTION, Says, "What did you say?" },
                   { 17646, 3000, EMOTE_ONESHOT_TALK, Says, "Dead." },
                   { 17622, 3000, EMOTE_ONESHOT_YES, Says, "An accurate report." } } },
    { 0, ServiceRepaid, 0, { { 17625, 0, EMOTE_ONESHOT_TALK, Says, "The advisor's friend fought well at the lake." },
                   { 17623, 4000, EMOTE_ONESHOT_TALK, Says, "Better than Harlan." },
                   { 17625, 3500, EMOTE_ONESHOT_TALK, Says, "Harlan is dead." },
                   { 17623, 3500, EMOTE_ONESHOT_TALK, Says, "So am I. It's no excuse." } } },
    // Act Two; 9700001 and up are our own givers
    { 1, 0, 121148, { { 32624, 0, EMOTE_ONESHOT_EXCLAMATION, Says, "That elf ranger moved my post. She put me in a bush!" },
                   { 32621, 4500, EMOTE_ONESHOT_EXCLAMATION, Says, "A bush? An orc doesn't hide from night elves!" },
                   { 32624, 4500, EMOTE_ONESHOT_TALK, Says, "That's what I told her. Next morning there were three arrows in the log I used to sit on." },
                   { 32621, 6000, EMOTE_ONESHOT_QUESTION, Says, "Hrm. Is there room in that bush?" } } },
    { 1, 121148, 0, { { 32624, 0, EMOTE_ONESHOT_TALK, Says, "That magister knows the name of every grunt in this post." },
                   { 32621, 4000, EMOTE_ONESHOT_QUESTION, Says, "Hrm. Why would an elf want to know that?" },
                   { 32624, 3000, EMOTE_ONESHOT_TALK, Says, "Says he likes to know who he's fighting beside." },
                   { 32621, 3500, EMOTE_ONESHOT_LAUGH, Says, "Hah! Good answer. I like him." } } },
    { 1, 121146, 0, { { 9700002, 0, EMOTE_ONESHOT_EXCLAMATION, Says, "Magister Vaelorin has examined my work, and he grasped it at once!" },
                   { 9700001, 4500, EMOTE_ONESHOT_TALK, Says, "He asked about my campaign in the Ghostlands. His questions were better than those of any general." },
                   { 9700002, 5500, EMOTE_ONESHOT_YES, Says, "A rare mind." },
                   { 9700001, 3000, 0, Does, "They look across at Vaelorin, who is bending over one of the beds." },
                   { 9700001, 4500, EMOTE_ONESHOT_TALK, Says, "Silvermoon should send us more men of his quality." } } },
    { 1, 0, 0, { { 29223, 0, EMOTE_ONESHOT_TALK, Says, "The fire elf was talking in her sleep again." },
                   { 29224, 4000, EMOTE_ONESHOT_QUESTION, Says, "So? My brother talks in his sleep." },
                   { 29223, 4000, EMOTE_ONESHOT_QUESTION, Says, "Does anyone answer him?" },
                   { 29224, 4000, EMOTE_ONESHOT_EXCLAMATION, Says, "Spirits! You take the watch by her tent. I'm not going near it." } } },
    { 1, 9434, 0, { { 21477, 0, EMOTE_ONESHOT_TALK, Says, "The elf woman left all her glass behind." },
                   { 21467, 3000, EMOTE_ONESHOT_TALK, Says, "She has gone north, into the snow. She said that she was close to proving something." },
                   { 21477, 5000, EMOTE_ONESHOT_QUESTION, Says, "What was it?" },
                   { 21467, 3000, EMOTE_ONESHOT_NO, Says, "How little she needs." } } },
    { 0, 0, 0, { { 15526, 0, EMOTE_ONESHOT_TALK, Says, "The lady advisor laughs at my jokes." },
                   { 15525, 4000, EMOTE_ONESHOT_TALK, Says, "You don't make jokes." },
                   { 15526, 3500, 0, Says, "I know." } }, 30.0f },
    { 0, 0, 121025, { { 607, 0, EMOTE_ONESHOT_QUESTION, Says, "You're taking soup to that elf again? She hates trolls!" },
                   { 9700007, 4500, EMOTE_ONESHOT_TALK, Says, "She not be eatin'. Five nights now." },
                   { 607, 3500, EMOTE_ONESHOT_EXCLAMATION, Says, "Bah! So let her starve!" },
                   { 9700007, 4000, EMOTE_ONESHOT_TALK, Says, "Nah. Nobody be starvin' in dis camp, mon. Not even an elf." } } },
    { 1, 0, 0, { { 8472, 0, EMOTE_ONESHOT_TALK, Says, "Little brother talk much." },
                   { 8490, 3500, EMOTE_ONESHOT_QUESTION, Says, "Good talk?" },
                   { 8472, 3000, EMOTE_ONESHOT_TALK, Says, "Don't know. Long talk." },
                   { 8490, 3500, 0, Does, "Both look very proud." } } },
    { 0, 0, 0, { { 6866, 0, EMOTE_ONESHOT_TALK, Says, "The elf with the ruffles says we've put him in a hallway." },
                   { 6864, 4000, EMOTE_ONESHOT_TALK, Says, "We have." },
                   { 6866, 3000, EMOTE_ONESHOT_EXCLAMATION, Says, "It's a good hallway! I slept in it for a year." },
                   { 6864, 4500, EMOTE_ONESHOT_TALK, Says, "Hrm. Don't tell him that." } } },
    { 0, 121038, 0, { { 6866, 0, EMOTE_ONESHOT_EXCLAMATION, Says, "Did you see it? The ruffled elf came out of the gorge with a peon on his back!" },
                   { 6864, 5000, EMOTE_ONESHOT_EXCLAMATION, Says, "That one? He can't carry his own trunks!" },
                   { 6866, 3000, EMOTE_ONESHOT_TALK, Says, "Blood and oil on him up to the elbows. Cursed the foreman the whole way." },
                   { 6864, 4500, EMOTE_ONESHOT_LAUGH, Says, "Hah! Somebody get that elf a drink!" } } },
    { 0, 0, 121044, { { 33814, 0, EMOTE_ONESHOT_TALK, Says, "That elf woman was humming all night again." },
                   { 33815, 4000, EMOTE_ONESHOT_QUESTION, Says, "So what? My mate hums." },
                   { 33814, 3500, EMOTE_ONESHOT_QUESTION, Says, "To a jar of eyes?" },
                   { 33815, 4500, 0, Says, "...No." } } },
    { 0, 121044, 0, { { 33814, 0, EMOTE_ONESHOT_TALK, Says, "That elf woman offered me a drink. A violet one." },
                   { 33815, 3500, EMOTE_ONESHOT_QUESTION, Says, "Did you take it?" },
                   { 33814, 3000, EMOTE_ONESHOT_NO, Says, "I'm still standing, aren't I?" },
                   { 33815, 3000, EMOTE_ONESHOT_LAUGH, Says, "Hah! Smartest thing you ever did." } } },
    // Blackrock
    { 0, 121113, 0, { { 4569, 0, EMOTE_ONESHOT_TALK, Says, "The elf scholar called me an illiterate brute." },
                   { 4594, 3500, EMOTE_ONESHOT_QUESTION, Says, "What did you say?" },
                   { 4569, 3000, EMOTE_ONESHOT_QUESTION, Says, "Asked him what illiterate means." },
                   { 4594, 3000, EMOTE_ONESHOT_LAUGH, Says, "Hah! And?" },
                   { 4569, 3000, EMOTE_ONESHOT_TALK, Says, "He's been explaining it for three hours." } } },
    { 530, 121121, 0, { { 55353, 0, EMOTE_ONESHOT_EXCLAMATION, Says, "Little Aelia slept through the entire night! The healers are at a loss." },
                   { 57027, 4500, EMOTE_ONESHOT_QUESTION, Says, "Aelia? The hunger has woken her every night since the Sunwell fell." },
                   { 55353, 4500, EMOTE_ONESHOT_TALK, Says, "Somebody sent a libram for her. She read it once, and the script vanished from the page." },
                   { 57027, 5000, EMOTE_ONESHOT_QUESTION, Says, "No magister in this city could make such a thing. Who sent it?" },
                   { 55353, 4000, EMOTE_ONESHOT_NO, Says, "The parcel bore no name." },
                   { 55353, 3000, EMOTE_ONESHOT_LAUGH, Says, "She has asked for breakfast, and for nothing else!" } } } };
constexpr uint32 Deathguards[] = { 17868, 17869 };

// His ways (tab Movement of the table).
inline std::vector<Position> const ToTheScar = { { 8712.835f, -7157.4976f, 40.77108f, 1.15f }, { 8713.657f, -7155.243f, 40.48692f, 1.22f }, { 8716.518f, -7152.1606f, 38.313423f, 0.816f }, { 8720.075f, -7148.375f, 35.288067f, 0.8164586f } };
inline std::vector<Position> const BackFromTheScar = { { 8716.518f, -7152.1606f, 38.313423f, 3.9f }, { 8713.657f, -7155.243f, 40.48692f, 4.3f }, { 8712.835f, -7157.4976f, 40.77108f, 4.3f }, { 8711.23f, -7160.89f, 43.6012f, 1.02974f } };
inline std::vector<Position> const ToTheCamp = { { 7416.6396f, -6734.6353f, 26.390408f, 1.3772945f }, { 7420.356f, -6730.956f, 26.311102f, 0.7803917f }, { 7420.448f, -6731.634f, 26.21915f, 4.79378f } };
constexpr Place RoadIntoCamp{ 530, 7413.328f, -6751.234f, 28.223734f, 1.2437768f };
inline std::vector<Position> const OutOfTheDrag[] = {
    { { 1773.146f, -4494.611f, 45.768353f, 4.35f }, { 1771.8495f, -4498.012f, 44.72896f, 4.35f }, { 1779.4698f, -4502.509f, 45.034832f, 5.75f }, { 1793.3099f, -4500.156f, 45.27741f, 0.189f } },
    { { 1923.4504f, -4509.1504f, 29.445147f, 2.44f }, { 1922.6162f, -4505.8623f, 28.708046f, 1.82f }, { 1921.5787f, -4501.772f, 26.3888f, 1.82f }, { 1928.6113f, -4478.8296f, 23.58817f, 1.273f } },
    { { 1899.4585f, -4454.251f, 53.424606f, 3.1f }, { 1894.1543f, -4447.7373f, 53.128597f, 2.25f }, { 1891.4259f, -4444.3867f, 52.10365f, 2.25f }, { 1900.1403f, -4429.2114f, 49.74176f, 1.0465f } } };
inline std::vector<Position> const FilingPast = { { 1976.6167f, -4262.442f, 32.220356f, 3.76f }, { 1960.5688f, -4267.4126f, 31.731133f, 3.44f }, { 1952.3346f, -4278.07f, 30.326727f, 4.05f } };
}
