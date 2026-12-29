"""Dire Maul: everything about its 20 quests, and the three of the ending, that is not in the texts. Same form as quests.py. Levels: with Individual Progression."""
Q0=121000
ITEM={"Lethtendris's Web":(14362,'NPC Equip 14362'),'Stolen Instrument':(17224,'Scrying Scope'),'Highborne Heirloom':(22474,'NPC Equip 22474'),"Foror's Compendium":(2793,'Deprecated Book: The History of Stormwind'),'Bundle of Unfired Steel':(22933,'[UNUSED] Abom Stoone')}
FER,BUR,DUS,DM,FE,OL=121,29,141,2557,357,2159
DA,MS=17098,9700282                                 # Blizzard's ambassador; Mirveda beside the Dead Scar
TA,AZ,KO,AN,MA=7776,14355,14373,14358,9836           # Blizzard's: Talo, Azj'Tordin, Korolusk, the Ancient, Mathredis
CA,CY,NE,CD,CG=9700201,9700202,9700203,9700208,9700204         # ours in the hut, Cyssa at dawn, and at the garden gate
cm='at Camp Mojache in Feralas'
def q(s,lv,mn,after,log,back,em,e=None,area=FER,sort=DM,rep=911,**k):return dict(s=s,e=e or s,lv=lv,mn=mn,after=[a if a>1000 else Q0+a for a in after],area=area,sort=sort,rep=rep,log=log,back=back,em=em,**k)
def run(s,lv,mn,after,log,back,em,**k):return q(s,lv,mn,after,log,back,em,dungeon=1,group=5,**k)
ca,cy,ne=(f'{n} {cm}' for n in ('Magistrix Caelynn','Champion Cyssa Dawnrose','Nemeth Hawkeye'))
WEST=[91,99,157,158,159]
QUESTS={
152:q(TA,57,54,[7489,163],f"Bring Lethtendris's Web to {ca}.",f'Speak with {ca}.',((1,274,1,25),1,1,(1,6,1,1)),e=CA,sort=FE,rep=81,start="Lethtendris's Web",item=[("Lethtendris's Web",1,[],0)]),
153:q(CA,57,54,[152],"Speak with Azj'Tordin at the Lariss Pavilion, northeast of Camp Mojache.","Speak with Azj'Tordin at the Lariss Pavilion in Feralas.",((1,1,274,25),1,1,(1,1,274,1)),e=AZ,sort=FE),
93:run(CY,58,54,[152],f"Kill 8 Wildspawn Satyrs and Zevrim Thornhoof in the eastern wing of Dire Maul, then return to {cy}.",f'Return to {cy}.',((1,1,274,25),6,1,(1,1,274,1)),kill=[(11451,8,''),(11490,1,'')]),
94:run(CY,58,55,[152],'Slay Alzzin the Wildshaper in the eastern wing of Dire Maul, then hold the garden gate with Champion Cyssa Dawnrose.','Speak with Champion Cyssa Dawnrose at the garden gate of Dire Maul.',((1,274,1,1),1,1,(1,1,274,6)),kill=[(11492,1,''),(9700340,1,'The garden gate held')],e=CG,hard=1),
154:q(AZ,58,54,[153,7441],f"Bring Azj'Tordin's answer to {ca}.",f'Speak with {ca}.',((1,1,274,1),1,6,(1,1,274,1)),e=CA,sort=FE),
95:run(CY,59,55,[93,94,154],f'Collect 10 Stolen Instruments from the Gordok ogres in the northern wing of Dire Maul, then return to {cy}.',f'Return to {cy}.',((1,1,274,25),6,1,(1,2,1,25)),item=[('Stolen Instrument',10,[11441,11444,11445,11448,11450],30)]),
96:run(CY,60,56,[93,94,154],f'Slay King Gordok in the northern wing of Dire Maul, then return to {cy}.',f'Return to {cy}.',((1,274,1,25),1,1,(1,274,1,1)),kill=[(11501,1,'')],hard=1),
155:q(CY,60,56,[95,96],f'Speak with Sage Korolusk {cm}.',f'Speak with Sage Korolusk {cm}.',((1,1,274,25),1,6,(1,274,1,1)),e=KO,sort=FE),
91:run(CA,60,56,[95,96],f"Collect 12 Highborne Heirlooms from the Eldreth spirits in the western wing of Dire Maul, then return to {ca}.",f'Return to {ca}.',((1,1,274,1),1,1,(16,1,274,1)),item=[('Highborne Heirloom',12,[11469,11470,11471,11472,11473,11475],35)]),
157:run(CA,60,56,[95,96],f'Meet Magistrix Caelynn at the stairs of the Athenaeum in the western wing of Dire Maul, slay Magister Kalendris, and return to {ca}.',f'Return to {ca}.',((1,1,274,1),6,1,(1,1,274,1)),kill=[(11487,1,''),(9700341,1,'Magistrix Caelynn freed')]),
158:run(NE,60,56,[95,96],f'Slay Illyanna Ravenoak in the western wing of Dire Maul, then return to {ne}.',f'Return to {ne}.',((1,1,274,25),1,1,(1,274,1,2)),kill=[(11488,1,'')]),
159:run(NE,60,56,[95,96],f'Kill 10 Petrified Treants and Tendris Warpwood in the western wing of Dire Maul, then return to {ne}.',f'Return to {ne}.',((1,1,274,1),1,1,(16,1,274,1)),kill=[(11458,10,''),(11489,1,'')]),
160:run(CA,60,56,[95,96],"Speak with the Shen'dralar Ancient in the courtyard of the western wing of Dire Maul.","Speak with the Shen'dralar Ancient in the western wing of Dire Maul.",((1,1,274,25),1,1,(1,1,274,1)),e=AN),
181:run(AN,60,56,[160],"Tell the Shen'dralar Ancient that you are ready, and witness the last evening of her life.","Speak with the Shen'dralar Ancient in the western wing of Dire Maul.",((1,1,274,1),1,1,(1,274,1,1)),kill=[(9700342,1,"The last evening of Eldre'Thalas")]),
99:run(AN,60,56,[181,7461],f"Tell {ca} how Eldre'Thalas lived.",f'Speak with {ca}.',((1,274,1,1),1,6,(1,1,274,1)),e=CA,hard=1),
156:q(KO,60,56,[155,7481],'Speak with Mathredis Firestar at Flame Crest in the Burning Steppes.','Speak with Mathredis Firestar at Flame Crest in the Burning Steppes.',((1,274,1,1),1,1,(1,1,274,1)),e=MA,sort=FE,handarea=BUR),
101:run(CY,60,56,WEST,f"Find Foror's Compendium in the library of the western wing of Dire Maul, then return to {cy}.",f'Return to {cy}.',((1,1,274,25),1,1,(1,1,274,1)),item=[("Foror's Compendium",1,[],0)]),
102:run(CY,60,56,[101],f"Bring Foror's Compendium to Lorekeeper Lydros in the library of Dire Maul, receive the unfired steel, and return to {cy}.",f'Return to {cy}.',((1,1,274,1),6,1,(1,1,274,25)),start="Foror's Compendium",item=[('Bundle of Unfired Steel',1,[],0)]),
103:q(CY,60,60,[102],f"Plant the unfired steel near Onyxia while she fights, let her fire strike it, draw it out, and slay her. Then return to {cy}.",f'Return to {cy}.',((1,274,25,1),6,1,(1,2,1,1)),area=DUS,sort=OL,handarea=FER,start='Bundle of Unfired Steel',item=[('Bundle of Unfired Steel',1,[],0)],
 kill=[(9700240,1,"The steel heated in Onyxia's fire"),(9700241,1,'Onyxia slain')],raid=1,hard=1),
104:q(CY,60,60,[103],'Meet Cyssa, Caelynn and Nemeth at the Lariss Pavilion, northeast of Camp Mojache, at dawn.','Speak with Champion Cyssa Dawnrose at the Lariss Pavilion in Feralas.',((1,274,1,1),1,1,(1,1,2,1)),e=CD,sort=FE,kill=[(9700242,1,'The dawn at the Lariss Pavilion')],choice=['SWORD','STAFF','BOW'],hard=1),
# the ending
170:q(CA,60,56,[99],'Speak with Ambassador Dawnsinger in Grommash Hold in Orgrimmar.','Speak with Ambassador Dawnsinger in Grommash Hold in Orgrimmar.',((1,1,274,25),1,1,(5,274,1,1)),e=DA,sort=FE,handarea=321),
171:q(DA,60,56,[170],'Tell Ambassador Dawnsinger that you are ready, and attend the second council of the blood elves.','Speak with Ambassador Dawnsinger in Grommash Hold in Orgrimmar.',((1,274,1,1),1,1,(1,1,274,1)),area=321,sort=1637,kill=[(9700281,1,'The second council')],hard=1),
172:q(DA,60,56,[171],'Find Mirveda and Valanna beside the Dead Scar at the East Sanctum in Eversong Woods.','Speak with Apprentice Mirveda beside the Dead Scar at the East Sanctum in Eversong Woods.',((1,274,1,1),1,1,(1,274,1,6)),e=MS,area=462,sort=3430,hard=1),
}
XP={57:6000,58:6200,59:6400,60:6600}
MONEY={57:12000,58:14500,59:15500,60:17000}
EAST,NORTH,WESTDOOR,LAIR=(1,-3737.5,935,FER),(1,-3520.7,1077.7,FER),(1,-3831.8,1250.2,FER),(1,-4708,-3727.6,DUS)
DOOR={11451:EAST,11490:EAST,11492:EAST,**{e:NORTH for e in (11441,11444,11445,11448,11450,11501)},**{e:WESTDOOR for e in (11469,11470,11471,11472,11473,11475,11487,11488,11458,11489)}}
# where the credits are earned
SPOT={MS:(530,8720.1,-7148.4),9700281:(1,1914.8,-4124),DA:(1,1914.8,-4124),CA:(1,-4351.3,264.1),CY:(1,-4353.7,263.1),NE:(1,-4347.2,258),CD:(1,-4123.8,111.2),9700242:(1,-4123.8,111.2),9700240:LAIR[:3],9700241:LAIR[:3],9700340:(1,-3649.4,967.2),CG:(1,-3787,934.8),9700341:WESTDOOR[:3],9700342:WESTDOOR[:3]}
SPOTS={}
MARK={(101,"Foror's Compendium"):WESTDOOR[:3],(102,'Bundle of Unfired Steel'):WESTDOOR[:3]}       # items that aren't dropped: where to go for them. None: he has it already
GIVERS={TA:(1,-4397.7,146.9),AZ:(1,-4097.3,96.5),KO:(1,-4394.2,212.5),AN:WESTDOOR[:3],MA:(0,-7491.6,-2170.4)}
# the three weapons. Two of them take the place of weapons that Blizzard made and never gave to anybody: the game knows how those look
SWORD=18348
WEAPONS={'STAFF':(18122,"Monster - Staff, Ornate Jeweled Staff - Blue High Blue Glow",dict(name="Quel'Belore",description='The High Sun',dmg_min1=132,dmg_max1=199,delay=2900,stat_type1=5,stat_value1=28,stat_type2=7,stat_value2=24,stat_type3=6,stat_value3=14,
   spellid_1=18056,spelltrigger_1=1,spellid_2=18384,spelltrigger_2=1,sheath=2,MaxDurability=120)),
 'BOW':(20488,"Rhok'delar, Longbow of the Ancient Keepers DEP",dict(name="Quel'Thalar",description='The High Star',dmg_min1=98,dmg_max1=182,delay=2800,stat_type1=7,stat_value1=7,spellid_1=9332,spelltrigger_1=1,spellid_2=7597,spelltrigger_2=1,MaxDurability=90))}
# before the release the staff was this one, which the game knows no place on the back for. It keeps its new name, and the server gives whoever owns it the other
OLD_STAFF=(21276,'Blessed Qiraji Naturalist Staff UNUSED')
WEAPON=dict(Quality=4,ItemLevel=71,RequiredLevel=60,bonding=1,maxcount=1,stackable=1,SellPrice=112651,BuyPrice=563257)
