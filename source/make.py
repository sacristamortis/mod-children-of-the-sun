"""Builds data/rows.json, data/schema.json and data/checks.json.
python3 make.py            from source/stock.json (what was read out of the stock world at core 5b770cc)
python3 make.py --stock <mysql command...>  reads it again first; needs source/schema-server.json (table layouts of the server)"""
import json,sys,os,re,math,subprocess
H=os.path.dirname(os.path.abspath(__file__));sys.path.insert(0,H);sys.dont_write_bytecode=True
import gestures as G,quests as one,quests_two as two,quests_dm as dm,quests_az as az,quests_br as br,quests_sc as sc,world as W,world_two as W2,world_dm as W3,world_az as W4,world_br as W5,world_sc as W6
Q0=121000;QUESTS={};ACT={}
for act in (one,two,az,dm,br,sc):
    for n,q in act.QUESTS.items():assert n not in QUESTS;QUESTS[n]=q;ACT[n]=act
ITEM={**one.ITEM,**two.ITEM,**dm.ITEM,**az.ITEM,**br.ITEM,**sc.ITEM};assert len({v[0] for v in ITEM.values()})==len(ITEM)==sum(len(a.ITEM) for a in (one,two,dm,az,br,sc));SPOT={**one.SPOT,**two.SPOT,**dm.SPOT,**az.SPOT,**br.SPOT,**sc.SPOT};SPOTS={**one.SPOTS,**two.SPOTS,**az.SPOTS,**sc.SPOTS};DOOR={**two.DOOR,**dm.DOOR,**br.DOOR}
GIVERS={15402:(530,8711.2,-7160.9),16219:(530,7932.6,-7573.5),17098:(1,1914.8,-4124),16288:(0,525.7,1627.3),**two.GIVERS,**dm.GIVERS,**az.GIVERS,**br.GIVERS}
WEAPONS={**dm.WEAPONS,**br.CLOAKS,**sc.RINGS};SPARE=sorted([v[0] for v in ITEM.values()]+[v[0] for v in WEAPONS.values()]+[dm.OLD_STAFF[0]])
S=json.load(open(H+'/schema-server.json'));I=lambda s:','.join(map(str,s))
enemies=sorted({k[0] for q in QUESTS.values() for k in q.get('kill',()) if 0<k[0]<9700000}|{e for q in QUESTS.values() for it in q.get('item',()) for e in it[2]})
if sys.argv[1:2]==['--stock']:
    cmd=sys.argv[2:]
    def q(s):
        r=subprocess.run(cmd+['-N','-B','-e',s],capture_output=True,text=True);assert not r.returncode,r.stderr;return [l.split('\t') for l in r.stdout.splitlines()]
    def rows_(t,w):
        cs=[c[0] for c in S[t]['columns']];d=q('SELECT '+','.join(f"IF(`{c}` IS NULL,'N',CONCAT('V',HEX(CAST(`{c}` AS BINARY))))" for c in cs)+f' FROM `{t}` WHERE {w}')
        return [{c:None if x=='N' else bytes.fromhex(x[1:]).decode() for c,x in zip(cs,l)} for l in d]
    st={'people':{r['entry']:r for r in rows_('creature_template','entry IN ('+I(tuple(dict.fromkeys(W2.BASE+W3.BASE+W4.BASE+W5.BASE+W6.BASE)))+')')},
        'spots':{str(e):[[int(m),round(float(x),1),round(float(y),1)] for m,x,y in q(f'SELECT map,position_x,position_y FROM creature WHERE id={e} UNION ALL SELECT c.map,c.position_x,c.position_y FROM creature_multispawn s JOIN creature c ON c.guid=s.spawnId WHERE s.entry={e}')] for e in enemies},
        'items':{n:dict(zip(('name','class','subclass','displayid','InventoryType'),q(f'SELECT name,class,subclass,displayid,InventoryType FROM item_template WHERE entry={n}')[0])) for n in map(str,SPARE)}}
    json.dump(st,open(H+'/stock.json','w'),indent=0,ensure_ascii=False)
D=json.load(open(H+'/stock.json'));stock={int(k):v for k,v in D['people'].items()};people={**W.people(stock),**W2.people(stock),**W3.people(stock),**W4.people(stock),**W5.people(stock),**W6.people(stock)};LOOKS={**{k:[v] for k,v in W.LOOKS.items()},**W2.LOOKS,**W3.LOOKS,**W4.LOOKS,**W5.LOOKS,**W6.LOOKS};EQUIP={**W.EQUIP,**W2.EQUIP,**W3.EQUIP,**W4.EQUIP,**W6.EQUIP};assert set(people)==set(LOOKS)
T=('quest_template','quest_template_addon','quest_details','quest_request_items','quest_offer_reward','creature_queststarter','creature_questender','quest_poi','quest_poi_points','custom_quest_xp','creature_loot_template','conditions','item_template',
   'creature_template','creature_template_model','creature_equip_template','gameobject_template','gameobject','npc_text','gossip_menu','creature','creature_addon','gameobject_loot_template','gameobjectdisplayinfo_dbc','smart_scripts','waypoint_data','creature_text','gameobject_template_addon')
S={t:S[t] for t in T};rows=[]
def new(t,**f):
    r={}
    for c in S[t]['columns']:
        text=c[1].startswith(('varchar','char','text','longtext','mediumtext'));r[c[0]]=(None if c[2]=='YES' else '') if text else None if c[2]=='YES' and c[0]=='VerifiedBuild' else '0'
    for k,v in f.items():
        assert k in r,(t,k);r[k]=None if v is None else str(v)
    assert all(len(r[c[0]] or '')<=int(m[1]) for c in S[t]['columns'] if (m:=re.match(r'(?:var)?char\((\d+)\)',c[1]))),(t,f)
    rows.append({'table':t,'key':{k:r[k] for k in S[t]['primary_key']},'before':None,'after':r})
# ---- texts
TEXT={}
for b in [b for f in ('act-one','act-two','azshara','dire-maul','ending','blackrock','scythe') for b in re.split(r'^## (?=\d+\. )',open(f'{H}/texts/{f}.md').read(),flags=re.M)[1:]]:
    n=int(b.split('.')[0]);title=b.split('\n')[0].split('. ',1)[1].strip();b=re.split(r'^(?:---|## )',b,flags=re.M)[0]
    m=re.search(r'\*\*O\*\*\n(.*?)\*\*P\*\* (.*?)\n',b,re.S);w=re.search(r'\*\*R\*\*\n(.*?)(?=^\*\*S\*\*|\Z)',b,re.S|re.M);assert m and w,n
    TEXT[n]=dict(title=title,offer=re.sub(r'^\*\*S\*\*.*$','',m[1],flags=re.M).strip(),progress=m[2].strip(),reward=w[1].strip())
assert set(TEXT)==set(QUESTS)
def em_(text,order):
    g=G.choose(text,orders=order);return {**{f'Emote{k}':e for k,e in enumerate(g,1)},**{f'EmoteDelay{k}':d for k,(d,e) in enumerate(zip(G.PAUSES,g),1) if d}}
def tx(s):
    s=re.sub(r'\n{2,}','$B$B',s.strip());assert '\n' not in s and '**' not in s and '[' not in s,s
    return s.replace('$n','$N')          # $c stays small: $C would write 'up here, Paladin'
# ---- map markers
def hull(p):
    p=sorted(set(map(tuple,p)))
    if len(p)<3:return p
    def half(q):
        h=[]
        for a in q:
            while len(h)>1 and (h[-1][0]-h[-2][0])*(a[1]-h[-2][1])-(h[-1][1]-h[-2][1])*(a[0]-h[-2][0])<=0:h.pop()
            h.append(a)
        return h[:-1]
    h=half(p)+half(p[::-1])
    while len(h)>10:
        area=[abs((h[i][0]-h[i-1][0])*(h[(i+1)%len(h)][1]-h[i-1][1])-(h[(i+1)%len(h)][0]-h[i-1][0])*(h[i][1]-h[i-1][1])) for i in range(len(h))];h.pop(area.index(min(area)))
    return h
def groups(p,link=110):
    left=list(p);out=[]
    while left:
        g=[left.pop()]
        for a in g:
            near=[b for b in left if math.hypot(a[0]-b[0],a[1]-b[1])<link];g+=near;left=[b for b in left if b not in near]
        out.append(g)
    out.sort(key=len,reverse=True);return [g for g in out[:4] if len(g)>=max(1,len(p)*.12)]
def blobs(e):
    if e in DOOR:m,x,y,_=DOOR[e];return [(m,[(x,y)])]
    if e in SPOTS:return [(m,[(x,y)]) for m,x,y in SPOTS[e]]
    if e in SPOT:m,x,y=SPOT[e];return [(m,[(x,y)])]
    m=max({s[0] for s in D['spots'][str(e)]},key=lambda m:sum(s[0]==m for s in D['spots'][str(e)]))
    return [(m,hull(g)) for g in groups([(x,y) for mm,x,y in D['spots'][str(e)] if mm==m])]
need={};drops=[]
for n,q in QUESTS.items():
    i=Q0+n;t=TEXT[n];L=q['lv'];em=q['em'];marks=[];XP,MONEY=ACT[n].XP,ACT[n].MONEY;area=q.get('area') or one.MAPAREA[n]
    f=dict(ID=i,QuestType=2,QuestLevel=L,MinLevel=q['mn'],QuestSortID=q['sort'],RewardXPDifficulty=6 if q.get('hard') else 5,RewardMoney=MONEY[L],Flags=8,RewardFactionID1=q['rep'],RewardFactionValue1=6 if q.get('hard') else 5,AllowableRaces=690,QuestInfoID=81 if q.get('dungeon') else 62 if q.get('raid') else 1 if q.get('group') else 0,SuggestedGroupNum=q.get('group',0),
        LogTitle=t['title'],LogDescription=q['log'],QuestDescription=tx(t['offer']),QuestCompletionLog=q['back'])
    for k,(e,c,line) in enumerate(q.get('kill',()),1):
        f[f'RequiredNpcOrGo{k}']=e;f[f'RequiredNpcOrGoCount{k}']=c
        if line and (e>=9700000 or e<0):f[f'ObjectiveText{k}']=line
        if 0<e<9700000 and e not in br.UNPLACED:need[str(e)]=max(c,need.get(str(e),0));assert len(D['spots'][str(e)])>=c,e
        marks+=[(k-1,m,p) for m,p in blobs(e)]
    for k,(name,c,es,ch) in enumerate(q.get('item',()),1):
        it=ITEM[name][0];f[f'RequiredItemId{k}']=it;f[f'RequiredItemCount{k}']=c;drops.append((n,name,c,sum(len(D['spots'][str(e)]) for e in es),ch))
        for e in es:
            new('creature_loot_template',Entry=e,Item=it,Chance=ch,QuestRequired=1,LootMode=1,MinCount=br.MANY.get(name,1),MaxCount=br.MANY.get(name,1),Comment=f'Children of the Sun: {i}');need.setdefault(str(e),1);marks+=[(3+k,m,p) for m,p in blobs(e)]
        if not es:
            at=SPOT.get(name) or dm.MARK.get((n,name))
            if at:marks.append((3+k,at[0],[at[1:]]))
            else:assert q.get('start')==name,(n,name)        # he has it from the start
    if 'start' in q:f['StartItem']=ITEM[q['start']][0]
    for k,w in enumerate(q.get('choice',()),1):f[f'RewardChoiceItemID{k}']=dm.SWORD if w=='SWORD' else WEAPONS[w][0];f[f'RewardChoiceItemQuantity{k}']=1
    new('quest_template',**f)
    after=q['after'];new('quest_template_addon',ID=i,PrevQuestID=after[0] if len(after)==1 else 0,ProvidedItemCount=1 if 'start' in q else 0)
    if len(after)>1:
        for p in after:new('conditions',SourceTypeOrReferenceId=19,SourceEntry=i,ConditionTypeOrReference=8,ConditionValue1=p,Comment=f'Children of the Sun: {i} after {p}')
    if 'needs' in q:        # one of Blizzard's has to be under way or done
        for g,how in enumerate((9,28,8)):new('conditions',SourceTypeOrReferenceId=19,SourceEntry=i,ElseGroup=g,ConditionTypeOrReference=how,ConditionValue1=q['needs'],Comment=f"Children of the Sun: {i} with {q['needs']}")
    new('quest_details',ID=i,**em_(t['offer'],True))
    new('quest_request_items',ID=i,EmoteOnComplete=em[2],EmoteOnIncomplete=G.waiting(t['progress']),CompletionText=tx(t['progress']))
    new('quest_offer_reward',ID=i,RewardText=tx(t['reward']),**em_(t['reward'],False))
    new('creature_queststarter',id=q['s'],quest=i);new('creature_questender',id=q['e'],quest=i)
    new('custom_quest_xp',entry=i,xpValue=int(round(XP[L]*1.25/50)*50) if q.get('hard') else XP[L])
    m,x,y=sc.MARK.get(n) or GIVERS.get(q['e']) or SPOT[q['e']];marks.append((-1,m,[(x,y)]))
    for k,(o,m,p) in enumerate(marks):
        new('quest_poi',QuestID=i,id=k,ObjectiveIndex=o,MapID=m,WorldMapAreaId=q.get('handarea',area) if o==-1 else area,Flags=1)
        for j,(x,y) in enumerate(p):new('quest_poi_points',QuestID=i,Idx1=k,Idx2=j,X=round(x),Y=round(y))
# Blizzard's The Madness Within waits for Enough for Everyone. The Alliance can't take ours, so nothing changes for them
new('conditions',SourceTypeOrReferenceId=19,SourceEntry=7461,ElseGroup=0,ConditionTypeOrReference=8,ConditionValue1=121181,Comment='Children of the Sun: 7461 after 121181')
new('conditions',SourceTypeOrReferenceId=19,SourceEntry=7461,ElseGroup=1,ConditionTypeOrReference=6,ConditionValue1=469,Comment='Children of the Sun: 7461 for the Alliance as before')
# ---- people
for e,r in people.items():
    new('creature_template',**{**r,'entry':e});
    for k,d in enumerate(LOOKS[e]):new('creature_template_model',CreatureID=e,Idx=k,CreatureDisplayID=d,DisplayScale={**W2.SIZE,**W3.SIZE,**W4.SIZE}.get(e,1),Probability=1)
    if e in EQUIP:a,b,c=EQUIP[e];new('creature_equip_template',CreatureID=e,ID=1,ItemID1=a,ItemID2=b,ItemID3=c)
for g,(e,m,x,y,z,o,again,pose) in {**W2.SPAWNS,**W3.SPAWNS,**W4.SPAWNS,**W6.SPAWNS}.items():
    new('creature',guid=g,id=e,map=m,spawnMask=1,phaseMask=1,equipment_id=1 if e in EQUIP else 0,position_x=x,position_y=y,position_z=z,orientation=o,spawntimesecs=again,curhealth=1,MovementType=2 if g in W6.RIDES else 0,Comment='Children of the Sun')
    if g in W6.RIDES:new('creature_addon',guid=g,path_id=W6.RIDES[g],bytes1=0,bytes2=1,emote=0)
    if pose:new('creature_addon',guid=g,bytes1=pose[0],emote=pose[1])
# ---- objects
objs=json.load(open(H+'/act-one-places.json'))['objects'];kinds={};guid=9700000;subst=[]
def kind(display,name,size,typ=5,**d):
    k=(display,name,size,typ)
    if k not in kinds:kinds[k]=9700100+len(kinds)+1;new('gameobject_template',entry=kinds[k],type=typ,displayId=display,name=name,size=size,**d)
    return kinds[k]
def put(entry,m,x,y,z,o,rot,phase,what):
    global guid;guid+=1
    new('gameobject',guid=guid,id=entry,map=m,spawnMask=1,phaseMask=phase,position_x=x,position_y=y,position_z=z,orientation=o,**{f'rotation{k}':v for k,v in enumerate(rot)},spawntimesecs=120,animprogress=255,state=1,Comment='Children of the Sun: '+what)
yaw=lambda o:(0,0,round(math.sin(o/2),6),round(math.cos(o/2),6))
for o in objs:
    model=o['model'].split('\\')[-1].rsplit('.',1)[0].upper();d,name,note=W.MODEL[model];x,y,z,q=o['x'],o['y'],o['z'],o['q']
    if note:subst.append((o['set'],model,d,note))
    if o['set']=='B':e=kind(d,name,o['size'],2,Data3=9700001)       # a quest giver without quests: a click opens its line
    else:e=kind(d,name,o['size'])
    if o['set'] in 'IJ':x,y,z=W.MOVED[model]
    put(e,o['map'],x,y,z,o['o'],q,W.phase(o),'set '+o['set']+(' '+o['name'] if 'name' in o else ''))
c=W.CANDLE;put(kind(c['display'],c['name'],1.0),c['map'],c['x'],c['y'],c['z'],c['o'],yaw(c['o']),1,'set H')
for d,model in sorted({W.MODEL[m][0]:o['model'] for o in objs if W.MODEL[m:=o['model'].split('\\')[-1].rsplit('.',1)[0].upper()][0] in range(9660,9667)}.items()):new('gameobjectdisplayinfo_dbc',ID=d,ModelName=model.rsplit('.',1)[0]+'.mdx')
L=W2.LETTERS;new('gameobject_template',entry=L['entry'],type=3,displayId=L['display'],name=L['name'],size=1,Data0=57,Data1=L['entry'],Data3=1,ScriptName='cots_letter')
new('gameobject_loot_template',Entry=L['entry'],Item=ITEM['Draenei Letter'][0],Chance=100,QuestRequired=1,LootMode=1,MinCount=1,MaxCount=1,Comment='Children of the Sun: 121149')
for k,(m,x,y,z,o) in enumerate(L['places']):
    q=yaw(o);new('gameobject',guid=9700101+k,id=L['entry'],map=m,spawnMask=1,phaseMask=1,position_x=x,position_y=y,position_z=z,orientation=o,**{f'rotation{k}':v for k,v in enumerate(q)},spawntimesecs=60,animprogress=100,state=1,Comment='Children of the Sun: a letter')
B=W3.BOOK;new('gameobject_template',entry=B['entry'],type=3,displayId=B['display'],name=B['name'],size=1,Data0=57,Data1=B['entry'],Data3=1,ScriptName='cots_letter')
new('gameobject_loot_template',Entry=B['entry'],Item=ITEM["Foror's Compendium"][0],Chance=100,QuestRequired=1,LootMode=1,MinCount=1,MaxCount=1,Comment='Children of the Sun: 121101')
m,x,y,z,o=B['place'];new('gameobject',guid=B['guid'],id=B['entry'],map=m,spawnMask=1,phaseMask=1,position_x=x,position_y=y,position_z=z,orientation=o,**{f'rotation{k}':v for k,v in enumerate(yaw(o))},spawntimesecs=60,animprogress=100,state=1,Comment='Children of the Sun: the book in the library')
for g,e,x,y,z,o in W5.CAMP:new('gameobject',guid=g,id=e,map=0,spawnMask=1,phaseMask=1,position_x=x,position_y=y,position_z=z,orientation=o,**{f'rotation{k}':v for k,v in enumerate(yaw(o))},spawntimesecs=60,animprogress=100,state=1,Comment="Children of the Sun: Kariel's camp")
for k,(e,x,y,z,o) in enumerate([(9700196,*t,o) for t,o in zip(W6.TRACKS,W6.HEADINGS)]+[(9700203,*t) for t in W6.TRAIL]):new('gameobject',guid=9700130+k,id=e,map=0,spawnMask=1,phaseMask=1,position_x=x,position_y=y,position_z=z,orientation=o,**{f'rotation{k}':v for k,v in enumerate(yaw(o))},spawntimesecs=60,animprogress=100,state=1,Comment="Children of the Sun: the riders' tracks")
for w,ps in W6.WAYS.items():
    for k,(x,y,z,wait) in enumerate(ps,1):new('waypoint_data',id=w,point=k,position_x=x,position_y=y,position_z=z,delay=wait,smoothTransition=1,move_type=1,action_chance=100)
# the author's own objects: those of the memory are put up by the server while it lasts, those at Camp Mojache stand there for everybody
OB=json.load(open(H+'/objects.json'))
for k in OB['kinds']:new('gameobject_template',entry=k['entry'],type=5,displayId=k['display'],name=k['name'],size=k['size'])
for k in OB['looks']:new('gameobjectdisplayinfo_dbc',ID=k['id'],ModelName=k['model'],**dict(zip(('GeoBoxMinX','GeoBoxMinY','GeoBoxMinZ','GeoBoxMaxX','GeoBoxMaxY','GeoBoxMaxZ'),k['box'])))
for k,t in enumerate(t for t in OB['things'] if t['where']=='mojache'):new('gameobject',guid=9700120+k,id=t['entry'],map=1,spawnMask=1,phaseMask=1,position_x=t['x'],position_y=t['y'],position_z=t['z'],orientation=t['o'],**{f'rotation{i}':v for i,v in enumerate(t['q'])},spawntimesecs=120,animprogress=255,state=1,Comment='Children of the Sun: the hut at Camp Mojache')
for e,typ,d,name,size,more in W3.STEEL+W4.OBJECTS+W5.OBJECTS+W6.OBJECTS:new('gameobject_template',entry=e,type=typ,displayId=d,name=name,size=size,**more)
new('npc_text',ID=9700001,text0_0='The seat has never been used.',text0_1='The seat has never been used.',Probability0=1);new('gossip_menu',MenuID=9700001,TextID=9700001)
for n,t in ((9700002,W4.READY),(9700003,W4.WORDS),(9700004,W4.READY2),(9700005,W5.READY),(9700006,W6.READY),(9700007,W6.READY2),(9700008,W6.JITTERS_SAYS),*W3.TALK.items()):new('npc_text',ID=n,text0_0=t.replace('$n','$N'),text0_1=t.replace('$n','$N'),Probability0=1)
# ---- borrowed items
clean={k:'0' for k in 'Flags FlagsExtra BuyPrice SellPrice RequiredLevel RequiredSkill RequiredSkillRank requiredspell requiredhonorrank RequiredCityRank RequiredReputationFaction RequiredReputationRank maxcount ContainerSlots PageText LanguageID PageMaterial startquest lockid RandomProperty RandomSuffix block itemset area Map duration HolidayId DisenchantID minMoneyLoot maxMoneyLoot flagsCustom ScalingStatDistribution ScalingStatValue holy_res fire_res nature_res frost_res shadow_res arcane_res armor'.split()}
clean.update({k:'0' for n in range(1,6) for k in (f'spellid_{n}',f'spelltrigger_{n}',f'spellcharges_{n}')});clean.update({k:'0' for n in range(1,11) for k in (f'stat_type{n}',f'stat_value{n}')})
clean.update({'AllowableClass':'-1','AllowableRace':'-1','description':'','ScriptName':'','BuyCount':'1'})
cols={c[0] for c in S['item_template']['columns']};clean={k:v for k,v in clean.items() if k in cols};items=[]
for name,(it,was) in ITEM.items():
    x=D['items'][str(it)];assert x['name']==was,x
    items.append({'entry':str(it),'expect':x,'after':{**clean,'name':name,'Quality':'1','ItemLevel':'1','bonding':'4','stackable':'20'}})
for name in ('Bundle of Unfired Steel',):       # used in the lair: the spell is Blizzard's own, 'Place under the flaming breath of Onyxia'; our script answers instead of it
    next(x for x in items if x['after']['name']==name)['after'].update(spellid_1='22905',spelltrigger_1='0',Flags='64',stackable='1',maxcount='1',ScriptName='cots_unfired_steel')
for name in br.FOR_ALL:next(x for x in items if x['after']['name']==name)['after']['Flags']='2048'
for w,(it,was,f) in WEAPONS.items():
    x=D['items'][str(it)];assert x['name']==was,x;items.append({'entry':str(it),'expect':x,'after':{**clean,**{k:str(v) for k,v in {**dm.WEAPON,**f}.items()}}});assert set(items[-1]['after'])<=cols
spawns={**W2.SPARE_GUIDS,**W3.MUST,**W5.MUST,**W5.MAYBE,**W4.SPARE_GUIDS,**W2.MUST,**W2.MAYBE,55358:15402,81887:16219,84102:16329,55353:15397,57027:16397,81999:16202,82007:16274,82000:16463,81911:16603,81735:16252,81736:16289,81734:16231,81716:16199,3371:14304,6555:14304,11793:3296,6566:3296,17646:3555,17622:3556,17625:3557,17623:3553,17868:7489,17869:7489}
# before the release this was the staff; it stays, so that nobody's staff turns into something else
o,was=dm.OLD_STAFF;x=D['items'][str(o)];assert x['name']==was;items.append({'entry':str(o),'expect':x,'after':{**clean,**{k:str(v) for k,v in {**dm.WEAPON,**WEAPONS['STAFF'][2],'sheath':0}.items()}}})
# ---- Blizzard's own quests: gestures for his blood elves, and new words for the three that send the other races to the leaders
GEST=json.load(open(H+'/gestures.json'));SOFT=[]
full=lambda t,**f:(new(t,**f),rows.pop()['after'])[1]
def gest(g):return {**{f'Emote{k}':str(e) for k,e in enumerate(g,1)},**{f'EmoteDelay{k}':str(d) for k,(d,e) in enumerate(zip(G.PAUSES,g),1) if d}}
bare={**{f'Emote{k}':'0' for k in range(1,5)},**{f'EmoteDelay{k}':'0' for k in range(1,5)}}
for q,g in GEST['offer'].items():SOFT.append({'table':'quest_details','key':{'ID':q},'expect':None,'row':full('quest_details',ID=q,**gest(g)),'soft':1})
for q,g in GEST['reward'].items():SOFT.append({'table':'quest_offer_reward','key':{'ID':q},'expect':bare,'set':gest(g),'soft':1})
for q,g in GEST['wait'].items():SOFT.append({'table':'quest_request_items','key':{'ID':q},'expect':{'EmoteOnComplete':'0','EmoteOnIncomplete':'0'},'set':{'EmoteOnComplete':str(g[0]),'EmoteOnIncomplete':str(g[1])},'soft':1})
LEAD=[]
OTHER={'9437':dict(races='690',title='Twilight of the Dawn Runner',gave={'Emote1':'1'},gives=('1','0'),waits=('1','1'))}          # not a leader: Balandar's own quest
for b in re.split(r'^## (?=\d+\. )',open(f'{H}/texts/leaders.md').read(),flags=re.M)[1:]:
    if (O_:=OTHER.get(b.split('.')[0])):
        q=b.split('.')[0];o,pr,w=re.search(r'\*\*O\*\*\n(.*?)\*\*P\*\* (.*?)\n+\*\*R\*\*\n(.*)',b,re.S).groups()
        LEAD+=[{'table':'quest_template','key':{'ID':q},'expect':{'AllowableRaces':O_['races'],'LogTitle':O_['title']},'set':{'QuestDescription':tx(o)}},
         {'table':'quest_request_items','key':{'ID':q},'expect':dict(zip(('EmoteOnComplete','EmoteOnIncomplete'),O_['waits'])),'set':{'CompletionText':tx(pr)}},
         {'table':'quest_offer_reward','key':{'ID':q},'expect':dict(zip(('Emote1','Emote2'),O_['gives'])),'set':{'RewardText':tx(w),**gest(G.choose(w))}},
         {'table':'quest_details','key':{'ID':q},'expect':O_['gave'],'set':gest(G.choose(o,orders=True))}];continue
    q=b.split('.')[0];title=b.split('\n')[0].split('. ',1)[1].strip();o,w=re.search(r'\*\*O\*\*\n(.*?)\*\*R\*\*\n(.*)',b,re.S).groups()
    LEAD+=[{'table':'quest_template','key':{'ID':q},'expect':{'AllowableRaces':'178','LogTitle':{'9811':"Friend of the Sin'dorei",'9812':'Envoy to the Horde','9813':'Meeting the Warchief'}[q]},'set':{'LogTitle':title,'QuestDescription':tx(o)}},
     {'table':'quest_offer_reward','key':{'ID':q},'expect':bare,'set':{'RewardText':tx(w),**gest(G.choose(w))}},
     {'table':'quest_details','key':{'ID':q},'expect':None,'row':full('quest_details',ID=q,**gest(G.choose(o,orders=True)))}]
ELVEN="Several years ago, a lone elven master named Kariel Winthalus fled the devastation of his homeland with several ancient elven artifacts in tow.$B$BOur search for this lost master lead us from the ruins of Quel'Thalas, through the Burning Steppes, across the great expanses of the sea, to Feralas.$B$BWe suspect that %s$B$BYou must find him, adventurer. Whether alive or dead, the knowledge he carried must be recovered!"
# one sentence only: it said that Dire Maul is Eldre'Thalas, and nobody outside knows that here. 7481 is the Horde's; the Alliance's own (7482) stays
LEAD.append({'table':'quest_template','key':{'ID':'7481'},'expect':{'QuestDescription':ELVEN%"the elf sought sanctuary in the halls of Eldre'Thalas (what is now known as Dire Maul)."},'set':{'QuestDescription':ELVEN%'he sought sanctuary in the old ruins known as Dire Maul.'}})
assert len(LEAD)==14
checks={'items':items,'quests':[Q0+n for n in QUESTS],'must':[55358,81887,84102,*W2.MUST,*W3.MUST,*W5.MUST],'changes':W2.CHANGES+W3.CHANGES+W6.CHANGES+LEAD+SOFT,'stock_quests':[9164,9167,9220,9434,8488,9255,9143,9146,9328,9811,9621,9812,9626,9813,9437,9439,7481,*sorted({a for q in dm.QUESTS.values() for a in q['after'] if a<100000}),7492],'people':sorted(people),'givers':sorted(GIVERS),'enemies':need,'droppers':sorted({e for q in QUESTS.values() for it in q.get('item',()) for e in it[2]}),
 'spawns':{str(k):v for k,v in spawns.items()},'hosts':[16802,10181,4949,*W3.HOSTS],'displays':sorted({int(k[0]) for k in kinds}|{L['display'],B['display']}|{x[2] for x in W3.STEEL+W4.OBJECTS+W5.OBJECTS+W6.OBJECTS}),'own_displays':list(range(9660,9667)),'phases':[{'map':530,'bits':4|8|16|32|64,'zone':[7100,8950,-7950,-6450]},{'map':1,'bits':32,'zone':[3200,4050,-6450,-4700]},{'map':1,'bits':32,'zone':[-3260,-2950,-3050,-2700]}]}
keys=[(r['table'],tuple(r['key'].values())) for r in rows];assert len(keys)==len(set(keys)),'double row'
os.makedirs(H+'/out',exist_ok=True)
for n,d in(('rows',rows),('schema',S),('checks',checks)):json.dump(d,open(f'{H}/out/{n}.json','w'),indent=1 if n!='schema' else 0,ensure_ascii=False)
if __name__=='__main__':
    for d in drops:print(*d)
    for s in subst:print('substitute',*s)
    print(len(QUESTS),'quests,',len(people),'people,',guid-9700000,'objects of',len(kinds),'kinds,',len(rows),'new rows,',len(items),'borrowed items')
