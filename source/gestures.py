"""Which gestures go with a quest text: one per thought, at most four, in the order of the text.
1 talk, 2 bow, 5 exclaim, 6 question, 11 laugh, 25 point, 66 salute, 273 yes, 274 no"""
import re
PAUSES=(0,600,600,600)
CUES=((6,r'\?["”]?$'),(2,r'^(well met|welcome|greetings|hail|bal\'a dash|anu belore)|\b(thank you|you have my thanks|my thanks|grateful|in your debt|honou?r to)\b'),
 (11,r'\b(ha ha|hah|haha)\b'),(25,r'\b(to the|in the|just) (far )?(north|south|east|west)(east|west)?\b|\b(north|south|east|west)(east|west)? of (here|the)|\b(over|down|up) there\b|\bdown the road\b|\byou\'ll find (them|him|her|it)\b'),
 (5,r'!["”]?$'),(274,r'^(no|never|nobody|nothing|none|don\'t|i can\'t|i cannot|we can\'t|we cannot)\b|\b(i won\'t|will not|must not|cannot|can\'t|impossible|refuse)\b'),(273,r'^(yes|good|excellent|very good|well done|splendid|perfect|indeed|clean work|very well)\b|\b(well done|good work|excellent work|splendid)\b'))
ONCE={6:2,2:1,11:1,25:1,5:2,274:1,273:1}
ORDER=r'(Go|Take|Bring|Find|Kill|Slay|Destroy|Hunt|Head|Travel|Speak|Break|Drive|Clear|Seek|Return|Collect|Gather|Get|Silence|Search|Venture|Make your way|Report|Please go|Defeat|Free|Follow|Deliver)\b'
def choose(text,most=4,orders=False):
    text=re.sub(r'\$[gG][^;]*;','',re.sub(r'<[^>]*>','\n',re.sub(r'\$[bB]','\n',text or '')))
    paras=[p.strip() for p in text.split('\n') if re.search('[A-Za-z]',p)]
    if not paras:return []
    if len(paras)<3 and sum(len(p) for p in paras)>160:        # few paragraphs: halve the long ones
        out=[]
        for p in paras:
            s=re.split(r'(?<=[.!?])["”]?\s+',p);h=(len(s)+1)//2
            out+=[' '.join(s[:h]),' '.join(s[h:])] if len(s)>2 else [p]
        paras=out
    if len(paras)>most:
        k=len(paras)/most;paras=[' '.join(paras[int(i*k):int((i+1)*k)]) for i in range(most)]
    left=dict(ONCE);got=[]
    for p in paras:
        s=[x.strip() for x in re.split(r'(?<=[.!?])\s+',p) if x.strip()];pick=1
        for e,cue in CUES:
            if left[e] and e!=(got[-1] if got else 0) and any(re.search(cue,x,re.I) for x in s):pick=e;left[e]-=1;break
        if pick==1 and orders and left[25] and p is paras[-1] and any(re.match(ORDER,x) for x in s):pick=25;left[25]-=1        # the order comes last
        got.append(pick)
    return got
def waiting(text):return 6 if re.search(r'\?',text or '') else 5 if '!' in (text or '') else 1
if __name__=='__main__':
    # reads the texts of Blizzard's blood elf quests out of a stock world and writes gestures.json (numbers only)
    import sys,json
    sys.path.insert(0,'/tmp');from elfq import q,S,E,names,have
    OUT={'Haleh','Itharius','Soridormi','Dying Blood Elf','Slain Outrunner','Cheerful Blood Elf Spirit'};ASHES={9189,9425,10374};ALLIANCE=1101
    hexed=lambda t,c:{int(a):bytes.fromhex(b).decode() for a,b in q(f'select ID,HEX(COALESCE({c},"")) from {t}')}
    races={int(a):int(b) for a,b in q('select ID,AllowableRaces from quest_template')}
    gone=lambda ks,g:print('left out',sorted(ks-set(g)));ok=lambda e,k:names[e] not in OUT and k not in ASHES and k not in(9811,9812,9813) and not(races[k] and not races[k]&~ALLIANCE)
    offer,reward,wait=hexed('quest_template','QuestDescription'),hexed('quest_offer_reward','RewardText'),hexed('quest_request_items','CompletionText')
    bare=lambda t,k:not any(map(int,have[t].get(k,['0'])))
    o={'offer':{k:choose(offer[k],orders=True) for k in sorted({k for e,k in S if ok(e,k)}) if k not in have['quest_details'] and choose(offer[k])},
       'reward':{k:choose(reward[k]) for k in sorted({k for e,k in E if ok(e,k)}) if k in reward and bare('quest_offer_reward',k) and choose(reward[k])},
       'wait':{k:[1,waiting(wait[k])] for k in sorted({k for e,k in E if ok(e,k)}) if wait.get(k) and bare('quest_request_items',k)}}
    gone({k for e,k in S if names[e] not in OUT and k not in have['quest_details']},o['offer'])
    print({k:len(v) for k,v in o.items()});json.dump(o,open('gestures.json','w'))
