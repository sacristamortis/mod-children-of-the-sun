"""Blackrock, Scholomance and Stratholme: everything about these 19 quests that is not in the texts. Same form as quests.py. Levels: with Individual Progression."""
Q0=121000
ITEM={'Living Cinder':(23186,'NPC Equip 23186'),'Binding Rune':(20433,'Signet of Beckoning: Thunder'),'First Chapter':(6770,'NPC Equip 6770'),'Little Effigy':(5389,'Corrupted Furbolg Totem'),'Second Chapter':(6768,'NPC Equip 6768'),
 "Drakkisath's Blood":(5400,'Blood of Cobrahn'),'Primal Core':(19860,'NPC Equip 19860'),'Empty Sheet':(23990,'NPC Equip 23990'),'Family Ring':(18158,"Gold Moro'gai Gem")}
FOR_ALL=set(ITEM)-{'Living Cinder','Empty Sheet'}          # in a group everybody can take his own
SEA,BUR,TIR,WPL,EPL,UND=28,29,20,22,23,382
MA,LO,CY,SU=9836,14387,20406,16287                          # all four are Blizzard's: Mathredis, Lothos, Cyssa, Sunsorrow
fc,bm,uc='at Flame Crest in the Burning Steppes','in Blackrock Mountain','in the Undercity'
ma,lo=f'Mathredis Firestar {fc}',f'Lothos Riftwaker {bm}'
STEPPES,DEPTHS,SPIRE,CORE,LAIR,SCHOLO,STRAT=46,1584,1583,2717,2677,2057,2017
def q(s,lv,mn,after,log,back,area,sort,e=None,**k):return dict(s=s,e=e or s,lv=lv,mn=mn,after=[Q0+a for a in after],area=area,sort=sort,rep=911,log=log,back=back,em=(0,0,1),**k)
def m(lv,mn,after,task,sort=STEPPES,area=BUR,**k):return q(MA,lv,mn,after,f'{task}, then return to {ma}.',f'Return to {ma}.',area,sort,**k,**({'handarea':BUR} if area!=BUR else {}))
def l(lv,mn,after,task,sort,**k):return q(LO,lv,mn,after,f'{task}, then return to {lo}.',f'Return to {lo}.',SEA,sort,**k)
five=dict(dungeon=1,group=5);ten=dict(raid=1,group=5)       # the upper spire may be entered as a raid: such a quest counts there too
QUESTS={
105:m(55,51,[],'Collect 12 Living Cinders from the Flamekin Ragers and Flamekin Torchers around Flame Crest',item=[('Living Cinder',12,[9779,9778],50)]),
106:m(54,51,[],'Kill 6 Black Dragonspawn and 4 Black Wyrmkin in the Burning Steppes',group=3,kill=[(7040,6,''),(7041,4,'')]),
107:m(57,52,[105],'Kill 10 Blackrock Slayers and 8 Blackrock Warlocks in the Burning Steppes',kill=[(7027,10,''),(7028,8,'')]),
108:m(56,52,[107],"Kill 6 Thaurissan Spies and 5 Thaurissan Firewalkers in the Ruins of Thaurissan, find Kariel's last camp",kill=[(7036,6,''),(7037,5,''),(9700285,1,"Kariel's last camp")]),
109:l(55,48,[],'Collect 10 Binding Runes from the Doomforge Arcanasmiths in Blackrock Depths',DEPTHS,item=[('Binding Rune',10,[8900],75)],**five),
110:l(57,50,[],'Slay Ambassador Flamelash in Blackrock Depths',DEPTHS,kill=[(9156,1,'')],**five),
111:l(59,52,[],'Slay Emperor Dagran Thaurissan in Blackrock Depths and recover the First Chapter',DEPTHS,kill=[(9019,1,'')],item=[('First Chapter',1,[9019],100)],hard=1,**five),
112:l(57,53,[109,110,111],"Slay Shadow Hunter Vosh'gajin in Lower Blackrock Spire and take her 2 Little Effigies",SPIRE,kill=[(9236,1,'')],item=[('Little Effigy',2,[9236],100)],**five),
113:m(60,55,[106,108],'Slay Overlord Wyrmthalak in Lower Blackrock Spire and recover the Second Chapter',SPIRE,SEA,kill=[(9568,1,'')],item=[('Second Chapter',1,[9568],100)],hard=1,**five),
114:l(60,55,[109,110,111],'Slay Pyroguard Emberseer in Upper Blackrock Spire',SPIRE,kill=[(9816,1,'')],**ten),
115:l(60,55,[109,110,111],'Touch the Father Flame in the rookery of Upper Blackrock Spire, slay Solakar Flamewreath and 12 Rage Talon Dragonspawn',SPIRE,kill=[(10264,1,''),(9096,12,'')],**ten),
116:m(60,56,[106,108],"Slay General Drakkisath in Upper Blackrock Spire and collect his blood",SPIRE,SEA,kill=[(10363,1,'')],item=[("Drakkisath's Blood",1,[10363],100)],hard=1,**ten),
117:l(60,60,[112,114,115],'Collect 10 Primal Cores from the Firelords and Lava Elementals in the Molten Core',CORE,item=[('Primal Core',10,[11668,12076],65)],raid=1),
118:l(60,60,[112,114,115],'Carry the Empty Sheet into the Molten Core and slay Ragnaros',CORE,kill=[(11502,1,'')],start='Empty Sheet',item=[('Empty Sheet',1,[],0)],raid=1,hard=1),
119:m(60,60,[113,116,156],'Kill 20 Blackwing Technicians in Blackwing Lair',LAIR,SEA,kill=[(13996,20,'')],raid=1),
120:m(60,60,[113,116,156],'Slay Nefarian in Blackwing Lair',LAIR,SEA,kill=[(11583,1,'')],raid=1,hard=1),
121:q(MA,60,60,[118,119,120],f'Tell {ma} that you are ready, and stay with him while he opens the libram.',f'Speak with {ma}.',BUR,STEPPES,kill=[(9700286,1,'The unfinished libram')],choice=['FIRST','EMPTY','LAST'],hard=1),
122:q(CY,60,55,[],f'Kill 10 Scholomance Necromancers, find the Family Ring among them, slay Darkmaster Gandling, and return to Champion Cyssa Dawnrose {uc}.',f'Return to Champion Cyssa Dawnrose {uc}.',WPL,SCHOLO,handarea=UND,kill=[(10477,10,''),(1853,1,'')],item=[('Family Ring',1,[10477],40)],hard=1,**five),
123:q(SU,60,55,[],f'Kill 6 Shrieking Banshees and Baroness Anastari in Stratholme, then return to Ambassador Sunsorrow {uc}.',f'Return to Ambassador Sunsorrow {uc}.',EPL,STRAT,handarea=UND,kill=[(10463,6,''),(10436,1,'')],hard=1,**five),
}
XP={54:5400,55:5600,56:5800,57:6000,59:6400,60:6600}
MONEY={54:10500,55:11000,56:11500,57:12000,59:15500,60:17000}
MANY={'Little Effigy':2}                                    # both at once
UNPLACED={10264,11502,11583}                                # they come when they are called: Solakar, Ragnaros, Nefarian
DEEP,TOP,RIFT=(0,-7179,-921,SEA),(0,-7524,-1227,SEA),(0,-7508.6,-1039.8,SEA)
DOOR={**{e:DEEP for e in (8900,9156,9019)},**{e:TOP for e in (9236,9568,9816,10264,9096,10363,13996,11583)},**{e:RIFT for e in (11668,12076,11502)},**{e:(0,1275,-2552,WPL) for e in (10477,1853)},**{e:(0,3235,-4051,EPL) for e in (10463,10436)}}
SPOT={9700285:(0,-7805.8,-2237.2),9700286:(0,-7491.6,-2170.4)}
GIVERS={LO:(0,-7508.6,-1039.8),SU:(0,1298.3,319)}
# what is left of the hide: a cloak, one of three. Blizzard made these cloaks and never gave them to anybody; the game knows how they look
_c=dict(description='Cut by Lothos. Corrected by Mathredis.',Quality=4,ItemLevel=76,RequiredLevel=60,bonding=1,maxcount=1,stackable=1,delay=0,armor=52,fire_res=10,SellPrice=42000,BuyPrice=210000,MaxDurability=0)
CLOAKS={'FIRST':(18439,'NPC Equip 18439',dict(_c,name='Cloak of the First Line',stat_type1=4,stat_value1=20,stat_type2=7,stat_value2=16)),
 'EMPTY':(16116,'Test Nature Res Cloak Cloth',dict(_c,name='Cloak of the Empty Page',stat_type1=5,stat_value1=12,stat_type2=7,stat_value2=12,stat_type3=45,stat_value3=23)),
 'LAST':(20782,'NPC Equip 20782',dict(_c,name='Cloak of the Last Word',stat_type1=3,stat_value1=21,stat_type2=7,stat_value2=15))}
