// Act One: what is said, and by whom.
#pragma once
namespace
{
using namespace Cots;
enum Who : uint32 { Mir, Val, Lor, Syl, Thr };
// wait: before the line, in milliseconds. emote: a gesture with it. action: told as something he does, not as something he says.
struct Line { Who who; uint32 wait, emote; bool action; char const* text; };
constexpr bool Does = true, Says = false;

constexpr Line OnTheRoad[] = { { Mir, 0, 0, Says, "The grass is two shades greener on this side! I ought to take a sample. No, keep walking!" } };
constexpr Line InAFight[] = { { Mir, 0, EMOTE_ONESHOT_EXCLAMATION, Says, "The satchel! Mind the satchel!" } };
constexpr Line OnTheBridge[] = { { Mir, 1500, 0, Says, "How narrow it seems from here." } };
constexpr Line AfterSoil[] = {
    { Val, 2000, EMOTE_ONESHOT_QUESTION, Says, "You crossed half the Ghostlands for a jar of dirt?" },
    { Mir, 4000, EMOTE_ONESHOT_TALK, Says, "You crossed the other half for vengeance. We'll see which of the two keeps better." },
    { Val, 5500, 0, Does, "Valanna looks at her for a moment. Then she moves her cloak aside, to make room by the fire." },
    { Val, 4000, EMOTE_ONESHOT_TALK, Says, "There is stew. It's terrible." },
    { Mir, 3500, EMOTE_ONESHOT_TALK, Says, "So are your manners. Pass me a bowl." } };
constexpr Line CountingSentries[] = {
    { Mir, 500, EMOTE_ONESHOT_POINT, Says, "Eleven on the left terrace." },
    { Val, 3500, 0, Says, "Twelve. One of them is standing behind the brazier." } };
constexpr Line FirstNecromancer[] = {
    { Mir, 1000, 0, Says, "That one was alive. I hadn't... I'd prepared myself for the other kind." },
    { Val, 5000, 0, Says, "Good. Nobody ought to be prepared for it." } };
constexpr Line OnTheStairs[] = { { Mir, 500, 0, Says, "The wards on these stairs are exquisite. How I hate that he's good at it!" } };
constexpr Line BeforeLorthemar[] = {
    { Lor, 1500, EMOTE_ONESHOT_QUESTION, Says, "Which of you held command?" },
    { Val, 3500, EMOTE_ONESHOT_TALK, Says, "Nobody, my lord. I think that's why it worked." },
    { Lor, 3500, 0, Does, "The guards stare straight ahead." },
    { Lor, 3500, EMOTE_ONESHOT_TALK, Says, "I'll remember that the next time I appoint someone." } };
constexpr Line BeforeSylvanas[] = {
    { Syl, 1500, EMOTE_ONESHOT_QUESTION, Says, "That grip on the bow. Who taught you?" },
    { Val, 3500, EMOTE_ONESHOT_TALK, Says, "Captain Helios, my lady. He had it from you." },
    { Syl, 3500, 0, Does, "Sylvanas is the first to look away." } };
constexpr Line BeforeThrall[] = {
    { Thr, 1500, EMOTE_ONESHOT_QUESTION, Says, "And your companions? Are they soldiers as well?" },
    { Val, 4000, EMOTE_ONESHOT_TALK, Says, "A ranger, Warchief." },
    { Mir, 3000, EMOTE_ONESHOT_TALK, Says, "A scholar. My subject is... soil." },
    { Thr, 4000, EMOTE_ONESHOT_TALK, Says, "Then Durotar should interest you. Hardly anything grows here. My people call it home regardless." },
    { Mir, 6000, 0, Does, "Mirveda opens her mouth to reply, and finds that she has nothing prepared." } };

constexpr char const* Names[] = { "Elithas.", "Morwenna.", "Jastor.", "Jastor's brother, Belorin.", "Sariel." };
constexpr char const* TravelerLines[] = {
    "Savages? My dear $c, that was an observation!",
    "Do you know who my uncle is? No? Then you're the first person tonight who hasn't asked me to stop talking about him.",
    "The ale is an outrage! I've had nine of them, just to be certain." };

// Overheard. Everyone here is Blizzard's and stands where he always stands; the number is his spawn.
struct Heard { uint32 spawn, wait, emote; bool action; char const* text; };
// need: only after this quest. until: only before that one. range: how near the first speaker has to be.
struct Talk { uint32 map, need, until; std::vector<Heard> lines; float range = 16.0f; };
inline std::vector<Talk> const Talks = {
    { 530, 0, 0, { { 55353, 0, EMOTE_ONESHOT_TALK, Says, "Every evening little Aelia sets a candle on the steps of the inn, so that the prince can find his way home." },
                   { 57027, 6000, EMOTE_ONESHOT_TALK, Says, "She asked me whether there are stars in Outland." },
                   { 55353, 4500, EMOTE_ONESHOT_QUESTION, Says, "And what did you tell her?" },
                   { 57027, 3500, EMOTE_ONESHOT_TALK, Says, "That His Highness would never stay in a place without them." } } },
    { 530, 0, LeavingTheSanctum, { { MirvedaSpawn, 0, 0, Says, "Twenty-eight. Twenty-nine. Thirty." },
                   { MirvedaSpawn, 3500, 0, Does, "The root in her hand crumbles." },
                   { MirvedaSpawn, 3000, 0, Says, "Thirty." } } },
    { 530, 0, 0, { { 81999, 0, EMOTE_ONESHOT_TALK, Says, "Thirty paces! And not one arrow in the center." },
                   { 82007, 4000, EMOTE_ONESHOT_QUESTION, Says, "The target was standing still, wasn't it?" },
                   { 81999, 4000, EMOTE_ONESHOT_TALK, Says, "Your bow pulls to the left." },
                   { 82007, 3500, EMOTE_ONESHOT_TALK, Says, "All of them do, in your hands." } } },
    { 530, NamesOfTheDead, TraitorsTower, { { 82000, 0, EMOTE_ONESHOT_QUESTION, Says, "Valanna buried all five by name?" },
                   { 81911, 4000, EMOTE_ONESHOT_TALK, Says, "All five. The lieutenant has asked twice whether his own name was among them." },
                   { 82000, 5000, EMOTE_ONESHOT_LAUGH, Does, "Solanna laughs, and then stops." } } },
    { 530, TraitorsTower, 0, { { 82000, 0, EMOTE_ONESHOT_TALK, Says, "Dar'Khan is dead." },
                   { 81911, 3000, 0, Says, "I know." },
                   { 82000, 4000, 0, Says, "I thought I'd sleep better." },
                   { 81911, 4000, 0, Says, "Give it a night." } } },
    { 530, 0, 0, { { 81735, 0, EMOTE_ONESHOT_QUESTION, Says, "Why do you people plant flowers in front of a barracks?" },
                   { 81736, 4500, EMOTE_ONESHOT_QUESTION, Says, "Why don't you?" },
                   { 81735, 3500, 0, Does, "High Executor Mavren considers it." } } },
    { 530, 0, 0, { { 81736, 0, EMOTE_ONESHOT_TALK, Says, "You haven't blinked since noon." },
                   { 81734, 3500, EMOTE_ONESHOT_QUESTION, Says, "Should I?" },
                   { 81736, 3000, EMOTE_ONESHOT_TALK, Says, "It would be a courtesy." },
                   { 81734, 3500, 0, Does, "Dame Auriferous blinks, one eye after the other." } } },
    { 530, 0, TraitorsTower, { { 81716, 0, 0, Does, "Magister Darenis looks at his hands, and folds them behind his back." },
                   { 81716, 3000, 0, Says, "It's only the cold." } } },
    { 1, 0, 0, {   { 3371, 0, EMOTE_ONESHOT_TALK, Says, "Another new robe! That elf wears a different one every day." },
                   { 6555, 4500, EMOTE_ONESHOT_QUESTION, Says, "How many has she got?" },
                   { 3371, 3000, EMOTE_ONESHOT_TALK, Says, "The others say thirty. I've got ten silver on forty." },
                   { 6555, 3500, EMOTE_ONESHOT_EXCLAMATION, Says, "Bah! Put me down for fifty." } } },
    { 1, HighestEsteem, 0, { { 11793, 0, EMOTE_ONESHOT_EXCLAMATION, Says, "That elf called our ale an outrage!" },
                   { 6566, 3500, EMOTE_ONESHOT_TALK, Says, "He drank nine of them." },
                   { 11793, 3000, EMOTE_ONESHOT_TALK, Says, "Ten. And he paid for mine!" },
                   { 6566, 3000, EMOTE_ONESHOT_LAUGH, Says, "Hah! Good elf." } } },
    { 0, 0, 0, {   { 17646, 0, EMOTE_ONESHOT_TALK, Says, "The advisor asked me how I was." },
                   { 17622, 3500, EMOTE_ONESHOT_QUESTION, Says, "What did you say?" },
                   { 17646, 3000, EMOTE_ONESHOT_TALK, Says, "Dead. He apologized." } } },
    { 0, ServiceRepaid, 0, { { 17625, 0, EMOTE_ONESHOT_TALK, Says, "The advisor's friend fought well at the lake." },
                   { 17623, 4000, EMOTE_ONESHOT_TALK, Says, "Better than Harlan." },
                   { 17625, 3500, EMOTE_ONESHOT_TALK, Says, "Harlan is dead." },
                   { 17623, 3500, EMOTE_ONESHOT_TALK, Says, "So am I. It's no excuse." } } },
    // Act Two; 9700001 and up are our own givers
    { 1, 0, 121148, { { 32624, 0, EMOTE_ONESHOT_EXCLAMATION, Says, "That elf ranger moved my post. She put me in a bush!" },
                   { 32621, 4500, EMOTE_ONESHOT_EXCLAMATION, Says, "A bush? An orc doesn't hide from night elves!" },
                   { 32624, 4500, EMOTE_ONESHOT_TALK, Says, "That's what I told her. Next morning there were three arrows in the log I used to sit on." },
                   { 32621, 6000, EMOTE_ONESHOT_QUESTION, Says, "Hrm. Is there room in that bush?" } } },
    { 1, 121148, 0, { { 32624, 0, EMOTE_ONESHOT_TALK, Says, "The magister asked about my boy today. Knew his name and everything!" },
                   { 32621, 4500, EMOTE_ONESHOT_QUESTION, Says, "Bah! What does an elf care about your whelp?" },
                   { 32624, 4500, EMOTE_ONESHOT_TALK, Says, "He sent him a knife. Good steel, too." },
                   { 32621, 4000, EMOTE_ONESHOT_TALK, Says, "Strange elf. I like him." } } },
    { 1, 121146, 0, { { 9700002, 0, 0, Says, "He asked about my jars. For an entire hour!" },
                   { 9700001, 4000, EMOTE_ONESHOT_TALK, Says, "He asked about my bow." },
                   { 9700002, 3000, 0, Says, "Did he listen?" },
                   { 9700001, 3000, EMOTE_ONESHOT_TALK, Says, "To every word." },
                   { 9700001, 3500, 0, Does, "They look across at Vaelorin, who is bending over one of the beds." },
                   { 9700001, 4500, EMOTE_ONESHOT_TALK, Says, "Silvermoon ought to send us more like him." } } },
    { 1, 0, 0, { { 29223, 0, EMOTE_ONESHOT_TALK, Says, "The fire elf was talking in her sleep again." },
                   { 29224, 4000, EMOTE_ONESHOT_QUESTION, Says, "So? My brother talks in his sleep." },
                   { 29223, 4000, EMOTE_ONESHOT_QUESTION, Says, "Does anyone answer him?" },
                   { 29224, 4000, EMOTE_ONESHOT_EXCLAMATION, Says, "Spirits! You take the watch by her tent. I'm not going near it." } } },
    { 1, 9434, 0, { { 21477, 0, EMOTE_ONESHOT_TALK, Says, "She left all her glass behind." },
                   { 21467, 4500, EMOTE_ONESHOT_TALK, Says, "She always told me good morning. In our language. She was the only one who bothered to get it right." } } },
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
                   { 6866, 4500, EMOTE_ONESHOT_TALK, Says, "He had oil and blood on him up to the elbows. Complained the whole way." },
                   { 6864, 5000, EMOTE_ONESHOT_LAUGH, Says, "Hah! Somebody get that elf a drink!" } } },
    { 0, 0, 121044, { { 33814, 0, EMOTE_ONESHOT_TALK, Says, "That elf woman was humming all night again." },
                   { 33815, 4000, EMOTE_ONESHOT_QUESTION, Says, "So what? My mate hums." },
                   { 33814, 3500, EMOTE_ONESHOT_QUESTION, Says, "To a jar of eyes?" },
                   { 33815, 4500, 0, Says, "...No." } } },
    { 0, 121044, 0, { { 33814, 0, EMOTE_ONESHOT_TALK, Says, "The elf gave me a biscuit." },
                   { 33815, 3000, EMOTE_ONESHOT_EXCLAMATION, Says, "Don't eat that!" },
                   { 33814, 3000, EMOTE_ONESHOT_QUESTION, Says, "Do I look like a fool? I threw it to a crocolisk." },
                   { 33815, 4000, EMOTE_ONESHOT_QUESTION, Says, "And?" },
                   { 33814, 3500, EMOTE_ONESHOT_TALK, Says, "It's still floating." } } },
    // Blackrock
    { 0, 121113, 0, { { 4569, 0, EMOTE_ONESHOT_TALK, Says, "The old elf gave me a book. For free!" },
                   { 4594, 4000, EMOTE_ONESHOT_QUESTION, Says, "What's in it?" },
                   { 4569, 3000, EMOTE_ONESHOT_TALK, Says, "No idea. He's been explaining the first page to me for three hours." },
                   { 4594, 5000, EMOTE_ONESHOT_QUESTION, Says, "Why didn't you leave?" },
                   { 4569, 3500, EMOTE_ONESHOT_TALK, Says, "He looked so happy." } } },
    { 530, 121121, 0, { { 55353, 0, EMOTE_ONESHOT_EXCLAMATION, Says, "Little Aelia slept until noon today!" },
                   { 57027, 4000, EMOTE_ONESHOT_QUESTION, Says, "Aelia? She's never slept through a night in her life." },
                   { 55353, 5000, EMOTE_ONESHOT_TALK, Says, "A healer gave her a book to read. Nobody knows where it came from." },
                   { 57027, 5500, EMOTE_ONESHOT_QUESTION, Says, "And how is she?" },
                   { 55353, 3500, EMOTE_ONESHOT_LAUGH, Says, "Hungry! She's eaten a whole loaf of bread!" } } } };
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
