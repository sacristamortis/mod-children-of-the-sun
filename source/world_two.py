"""People, places and changed stock rows of Act Two. Numbers as in module/.../cots_act_two.h, places: the author's GPS table."""
BASE=(15402,16219,17098,18799,17092,17097,588,5057,5843,5846,5853,5854,6073,6115,17531,16242,10036,17095,4329,4331,4328,4324,4334)     # stock rows ours are made from
def people(stock):
    def of(base,script='cots_person',**k):return {**stock[base],'gossip_menu_id':'0','AIName':'','ScriptName':script,'lootid':'0','pickpocketloot':'0','skinloot':'0','mingold':'0','maxgold':'0','VerifiedBuild':None,'flags_extra':'0','rank':'0',**{a:None if b is None else str(b) for a,b in k.items()}}
    def lv(a,b=None):return dict(minlevel=a,maxlevel=b or a)
    calm=dict(unit_flags=0x300,faction=1604)                      # nobody attacks them, and they attack nobody
    walks=dict(unit_flags=0x100,faction=1604,RangeAttackTime=2000)      # goes along with a player: safe from other players
    M,V,S=15402,16219,17097;foe=dict(faction=14,npcflag=0,unit_flags=0);nothing=dict(name='',subname=None)
    def one(base,name,**k):return of(base,name=name,subname=k.pop('subname',None),**k)
    out={
    9700101:one(V,'Ranger Valanna',npcflag=2,**lv(28),**calm),9700102:one(M,'Apprentice Mirveda',npcflag=2,**lv(27),**calm),
    9700103:of(M,'cots_healer',name='Magister Vaelorin',subname=None,npcflag=2,**lv(60),**calm),
    9700104:one(V,'Sick Grunt',npcflag=0,**lv(22),**{**calm,'faction':29}),
    9700105:of(V,'cots_companion',name='Ranger Valanna',subname=None,npcflag=0,HealthModifier=4,DamageModifier=1.6,**lv(30),**walks),
    9700106:of(M,'cots_companion',name='Apprentice Mirveda',subname=None,npcflag=2,HealthModifier=4,ManaModifier=6,DamageModifier=1,**lv(29),**walks),
    9700107:one(V,'Old Grunt',npcflag=0,**lv(58),**{**calm,'faction':29}),
    9700108:one(6073,'Searing Infernal',npcflag=0,**lv(29),**calm),9700109:one(6115,'Roaming Felguard',npcflag=0,**lv(29),**calm),
    9700110:of(6115,'cots_foe',name='Lurking Felguard',subname=None,**lv(28),**foe),9700111:of(6073,'cots_foe',name='Lurking Infernal',subname=None,**lv(28),**foe),
    9700112:of(V,'cots_foe',name='Watchful Sentinel',subname=None,HealthModifier=1.3,DamageModifier=1,**lv(25),**foe),
    9700113:one(V,'Ranger Valanna',npcflag=2,**lv(36),**calm),9700114:one(588,"Zen'tari",subname='Darkspear Scout',npcflag=0,**lv(36),**{**calm,'faction':1604}),
    9700115:of(588,'cots_companion',name="Zen'tari",subname='Darkspear Scout',npcflag=0,HealthModifier=4,DamageModifier=1.4,**lv(36),**walks),
    **{n:one(588,'Darkspear Captive',npcflag=1,**lv(33),**calm) for n in (9700116,9700117,9700118)},
    9700119:of(V,'cots_companion',name='Ranger Valanna',subname=None,npcflag=2,HealthModifier=4,DamageModifier=1.6,**lv(36),**walks),
    9700120:of(588,'cots_foe',name='Bloodscalp Ambusher',subname=None,HealthModifier=1.3,DamageModifier=1,**lv(35),**foe),
    9700121:one(5057,'Brackenwall Scout',npcflag=1,**lv(38),**calm),
    9700122:of(5057,'cots_foe',name='Deserter Captain',subname=None,HealthModifier=1.7,DamageModifier=1.2,**lv(39),**foe),
    9700123:one(M,'Magistrix Caelynn',npcflag=2,**lv(60),**calm),9700124:one(M,'Magistrix Caelynn',npcflag=2,**lv(60),**calm),
    9700125:of(S,name='Advisor Sarophas',npcflag=2,**lv(48),**calm),9700126:one(M,'Apprentice Mirveda',npcflag=2,**lv(47),**calm),
    9700127:of(5843,gossip_menu_id=stock[5843]['gossip_menu_id'],npcflag=1,unit_flags=0x300),
    9700128:of(5846,'cots_foe',name='Dark Iron Overseer',subname=None,HealthModifier=1.7,DamageModifier=1.2,**lv(47),**foe),
    9700129:of(5853,'cots_foe',name="Overseer's Golem",subname=None,HealthModifier=0.8,DamageModifier=0.6,**lv(45),**foe),
    9700130:of(S,'cots_companion',name='Advisor Sarophas',npcflag=2,HealthModifier=5,DamageModifier=1.6,**lv(48),**walks),
    9700131:of(17531,'cots_pathfinder',name='Draenei Pathfinder',subname=None,npcflag=0,unit_flags=0,faction=7,HealthModifier=1.15,DamageModifier=1,HoverHeight=stock[17531].get('HoverHeight','1'),**lv(42,43)),
    9700132:one(5057,'Wounded Peon',npcflag=0,**lv(45),**{**calm,'faction':29}),
    9700133:of(5854,'cots_foe',name='Heavy War Golem',subname=None,**lv(47),**foe),
    9700134:of(16242,'cots_soldier',name='Tranquillien Guardian',subname=None,npcflag=0,unit_flags=0x100,faction=1604,HealthModifier=2,DamageModifier=0.8,**lv(18,19)),
    9700135:of(16242,'cots_soldier',name='Tranquillien Deathguard',subname=None,npcflag=0,unit_flags=0x100,faction=1604,HealthModifier=2,DamageModifier=0.8,**lv(18,19))}
    # Brackenwall. An ordinary creature of level 42 has about 1700 health; one player has to be enough, so his side is strong and theirs falls quickly
    out.update({9700238:of(10036,'cots_brackenwall',name='Brackenwall Defender',subname=None,npcflag=0,unit_flags=0x100,faction=1604,HealthModifier=2.8,DamageModifier=1.9,**lv(41,43)),
     9700239:of(17095,'cots_brackenwall',name='Balandar Brightstar',npcflag=0,unit_flags=0x100,faction=1604,HealthModifier=4,DamageModifier=2,unit_class=1,**lv(42)),
     **{n:of(b,'cots_brackenwall',name=name,subname=None,npcflag=0,unit_flags=0,faction=14,flags_extra=64,exp='0',HealthModifier=h,DamageModifier=d,**lv(*l)) for n,b,name,h,d,l in ((9700243,4329,'Firemane Scout',.55,.8,(41,41)),(9700244,4331,'Firemane Ash Tail',.65,.8,(41,42)),(9700245,4328,'Firemane Scalebane',.8,.9,(42,42)),(9700246,4324,'Searing Whelp',.35,.7,(41,41)),(9700247,4334,'Captain Vorthraz',4.2,1.3,(43,43)))}})
    for n,name in ((9700248,'The defense of Brackenwall'),(9700140,'The stone in Demon Fall Canyon'),(9700141,'Lookout above Forest Song'),(9700142,'Darkspear Captive freed'),(9700143,'Captives brought to Valanna'),(9700144,'Brackenwall Scout freed'),
        (9700145,'Lookout on the edge of the marsh'),(9700146,'Slave freed'),(9700147,'Advisor Sarophas found'),(9700148,'The talk in the Harborage'),(9700149,'The cup for Anchorite Avuun')):out[n]=of(18799,'',name=name,subname=None,npcflag=0,**lv(1),**calm)
    return out
VAL,MIR,SAR=16069,15930,16849
# the author's choice, 26 December 2026
VAELORIN,CAELYNN,ZENTARI,OLDGRUNT=17278,16781,15502,10697
LOOKS={9700101:[VAL],9700102:[MIR],9700103:[VAELORIN],9700104:[4261,4264],9700105:[VAL],9700106:[MIR],9700107:[OLDGRUNT],9700108:[10905],9700109:[5048],9700110:[5048],9700111:[10905],9700112:[4841],9700113:[VAL],9700114:[ZENTARI],9700115:[ZENTARI],
 9700116:[4083],9700117:[4083],9700118:[4084],9700119:[VAL],9700120:[4575],9700121:[10704],9700122:[21639],9700123:[CAELYNN],9700124:[CAELYNN],9700125:[SAR],9700126:[MIR],9700127:[487,7816,7817,7818],9700128:[7798],9700129:[5747],9700130:[SAR],
 9700131:[17064,17066],9700132:[10038],9700133:[10801],9700238:[10704],9700239:[16848],9700243:[143],9700244:[8249],9700245:[8310],9700246:[397],9700247:[8309],9700248:[11686],9700134:[16088,16090,15511],9700135:[16091,16092],**{n:[11686] for n in range(9700140,9700150)}}
BOW=(12890,0,5262);STAFF=(12328,0,0)
EQUIP={**{n:BOW for n in (9700101,9700105,9700113,9700119)},**{n:STAFF for n in (9700102,9700106,9700126)},9700107:(3362,0,0),9700110:(2809,0,0),9700112:(3432,0,14105),9700115:(1904,0,0),9700114:(1904,0,0),9700120:(1904,0,5856),9700122:(2182,0,0),
 9700127:(1910,0,0),9700128:(5278,5278,0),9700130:(24320,0,0),9700131:(2557,0,0),9700134:(1896,1961,0),9700135:(1896,1961,0),9700238:(3326,0,0),9700239:(3364,0,0),9700243:(1905,1905,0),9700244:(1899,0,0),9700245:(3361,2051,0),9700247:(3361,2051,0)}
SIZE={9700247:1.35}
WAY=[(-10113.285,-2824.5864,22.002707),(-10123.744,-2838.2754,22.239456),(-10141.322,-2840.0552,22.131334)]
# guid: entry, map, x, y, z, o, respawn, (bytes1, emote) of its creature_addon row
SPAWNS={9700001:(9700101,1,2303.4001,-2556.495,102.1724,1.2228115,120,None),9700002:(9700102,1,2305.4883,-2556.4429,103.240974,1.7215395,120,(1,0)),9700003:(9700103,1,2340.1038,-2579.8599,102.77398,4.5097046,120,None),
 9700004:(9700104,1,2339.6104,-2583.0925,103.84948,3.2137983,120,(3,0)),9700005:(9700104,1,2332.428,-2579.61,103.85,5.0084257,120,(3,0)),9700006:(9700113,0,-12354.497,220.9341,4.524488,3.7373004,120,None),
 9700007:(9700114,0,-12356.587,215.03766,4.266924,1.8601983,120,None),9700008:(9700123,0,-6663.7793,-2174.0222,245.37135,2.1475801,120,None),9700009:(9700124,0,-6563.0747,-1107.0278,311.14163,3.4168105,120,None),
 9700010:(9700125,0,-6557.074,-1107.6995,310.23843,1.6025406,120,(1,0)),9700011:(9700126,0,-6554.768,-1105.8617,309.3399,3.7074108,120,(0,378)),
 **{9700012+i:(9700131,0,round(-10113.285-3.2*(5-i)*.607,3),round(-2824.5864-3.2*(5-i)*.795,3),22.05,4.06,180,None) for i in range(6)}}
SLAVES=[5775,6224,5662,5774,5744,6225,5673,6088,5835,5832,5745,5690,5692,5670]
# the three letters: gameobject, display of a letter
LETTERS=dict(entry=9700150,name='Draenei Letter',display=210,places=[(1,2948.7195,-3300.1624,155.66536,2.889282),(1,3004.2148,-3286.5222,159.43076,6.046582),(1,2979.164,-3233.5637,166.63605,5.4143343)])
HINT={9164:"$B$BOne more thing.  A ranger named Valanna and a scholar named Mirveda keep a camp northeast of Deatholme, and have been counting the sentries for days.  Speak with them before you walk in there.",
 9167:"$B$BRanger Valanna and Apprentice Mirveda are camped northeast of Deatholme, and nobody knows its defenses better.  Seek them out before you enter.  They have a score of their own to settle with the traitor."}
ELOSAI=lambda i:{'entryorguid':'1709300','source_type':'9','id':str(i),'link':'0'}
# rows of the game that change. expect: what has to be there now; then set, append or delete
CHANGES=[*({'table':'quest_template','key':{'ID':str(q)},'expect':{},'append':{'QuestDescription':t}} for q,t in HINT.items()),
 *({'table':'creature','key':{'guid':str(g)},'expect':{'id':'5843','MovementType':'0'},'set':{'id':'9700127'}} for g in SLAVES),
 {'table':'creature','key':{'guid':'6867'},'expect':{'id':'17097','map':'0','position_x':'-6686.65','position_y':'-2228.43'},'set':{'position_x':'-6662.096','position_y':'-2171.32','position_z':'245.37135','orientation':'2.9015627'}},
 *({'table':'creature','key':{'guid':str(g)},'expect':{'id':'16313','map':'530'},'delete':True} for g in (81818,81828)),
 # at the end of Blizzard's own quest Elosai runs from the post
 {'table':'smart_scripts','key':ELOSAI(9),'expect':{'event_param1':'20000','action_type':'3','action_param1':'17093'},'set':{'event_param1':'3000','event_param2':'3000','action_type':'17','action_param1':'0','comment':'Magistrix Elosai - On Script - Stop emote (Children of the Sun)'}},
 {'table':'smart_scripts','key':ELOSAI(10),'expect':{'action_type':'17','action_param1':'30'},'set':{'action_type':'69','action_param1':'1','target_type':'8','target_x':'-5417','target_y':'-2450','target_z':'89.2','comment':'Magistrix Elosai - On Script - Run (Children of the Sun)'}},
 {'table':'smart_scripts','key':ELOSAI(12),'expect':None,'like':ELOSAI(11),'set':{'event_param1':'4000','event_param2':'4000','action_type':'41','action_param1':'0','comment':'Magistrix Elosai - On Script - Despawn (Children of the Sun)'}}]
SPARE_GUIDS={32624:12903,32621:12903,29223:7730,29224:7730,21477:9525,21467:9525,15526:2419,15525:2401,607:1382,8472:4884,8490:4926,6866:8155,6864:8155,33814:5546,33815:5547}
MUST={21699:17093,720:17094,32101:17127,34160:1776,32102:17531,6867:17097}
MAYBE={35095:17406,32809:17287,32789:17541,33198:6073,33199:6073,108884:6115}
