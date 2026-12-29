"""The Scythe of Elune: everything about these 8 quests that is not in the texts. Same form as quests.py. Levels: with Individual Progression."""
Q0=121000
ITEM={'Torn Journal Page':(4620,'Deprecated Scribbled Note')}
ASH,BAR,STV,DEAD,DUSK,SWA=43,11,37,32,34,38
VA,DI,RU,OS,OB,OE=9700103,3453,3945,9700290,9700291,9700292     # Vaelorin, Wharfmaster Dizzywig, Caravaneer Ruzzgot; Orindal in Stonard, at Beggar's Haunt, and beside the player
sp='at Splintertree Post in Ashenvale';st='in Stonard'
def q(s,lv,mn,after,area,sort,log,back,e=None,**k):return dict(s=s,e=e or s,lv=lv,mn=mn,after=[Q0+a for a in after],area=area,sort=sort,rep=911,log=log,back=back,em=(0,0,1),**k)
QUESTS={
173:q(VA,30,25,[149],ASH,331,f"View the Tome of Mel'Thandris and collect 8 Torn Journal Pages from the Terrowulf worgen in the Howling Vale, then return to Magister Vaelorin {sp}.",f'Return to Magister Vaelorin {sp}.',kill=[(-19027,1,"View the Tome of Mel'Thandris")],item=[('Torn Journal Page',8,[3789,3791,3792],70)]),
174:q(VA,30,25,[173],BAR,17,'Speak with Wharfmaster Dizzywig in Ratchet.','Speak with Wharfmaster Dizzywig in Ratchet.',e=DI),
175:q(DI,30,25,[174],STV,33,'Take the boat to Booty Bay and speak with Caravaneer Ruzzgot.','Speak with Caravaneer Ruzzgot in Booty Bay.',e=RU),
176:q(OS,57,55,[175],DEAD,41,"Examine 4 Riders' Tracks in Deadwind Pass, then meet Magister Orindal at Beggar's Haunt, where the pass meets Duskwood.","Speak with Magister Orindal at Beggar's Haunt.",e=OB,handarea=DUSK,kill=[(9700301,4,"Riders' Tracks examined")]),
177:q(OB,58,55,[176],DUSK,10,'Follow the Dark Rider with Magister Orindal, witness what happens at the farm, and catch the man from the barn.','Speak with Magister Orindal beside the man from the barn.',e=OE,handarea=DUSK,kill=[(9700302,1,'The Yorgen farm'),(9700303,1,'The man from the barn caught')]),
178:q(OE,58,55,[177],DUSK,10,'Question Jitters.','Speak with Magister Orindal.',kill=[(9700304,1,'Jitters questioned')]),
179:q(OE,58,55,[178],DUSK,10,"Go to Roland's Doom with Magister Orindal and search the mound of dirt.",f'Speak with Magister Orindal {st}.',e=OS,handarea=SWA,kill=[(9700305,1,"The mound in Roland's Doom")],hard=1),
180:q(OS,60,57,[179],DEAD,41,'Tell Magister Orindal that you are ready, and ambush the Dark Rider before the gates of Karazhan.','Speak with Magister Orindal in Deadwind Pass.',e=OE,kill=[(9700306,1,'The ambush in Deadwind Pass')],choice=['SNARE','STARS','PALE'],hard=1),
}
XP={30:2450,57:6000,58:6200,60:6600}
MONEY={30:2500,57:12000,58:13500,60:17000}
SPOT={-19027:(1,3168.9,-1211.6),DI:(1,-951.5,-3829),RU:(0,-14456.7,494.3),OS:(0,-10475.1,-3190.8),OB:(0,-10372.3,-1517.4),OE:(0,-11052,-430.5),9700302:(0,-11081.1,-528.8),9700303:(0,-11054,-432.1),9700304:(0,-11054,-432.1),9700305:(0,-11141.2,-1151.9),9700306:(0,-10768.3,-1945.7)}
SPOTS={9700301:[(0,-11155.9,-2158.4),(0,-10845.8,-2089.6),(0,-10591.3,-2123.8),(0,-10465.4,-1630.5)]}
GIVERS={}
MARK={180:(0,-10784.6,-1952.8)}                             # where the last one is handed in: not where Orindal stood before
# three rings made from stock-keeping items that nobody ever gets and no other mod changes (Individual Progression changes the "Test" rings); the game knows how they look
_r=dict(description='',Quality=3,ItemLevel=65,RequiredLevel=57,bonding=1,maxcount=1,stackable=1,delay=0,SellPrice=14200,BuyPrice=56800,MaxDurability=0)
RINGS={'SNARE':(21053,'NPC Equip 21053',dict(_r,name='Loop of the Broken Snare',stat_type1=4,stat_value1=16,stat_type2=7,stat_value2=11)),
 'STARS':(20783,'NPC Equip 20783',dict(_r,name='Band of Strange Stars',stat_type1=5,stat_value1=10,stat_type2=7,stat_value2=9,stat_type3=45,stat_value3=18)),
 'PALE':(24535,'NPC Equip 24535',dict(_r,name='Ring of the Pale Hand',stat_type1=3,stat_value1=17,stat_type2=7,stat_value2=10))}
