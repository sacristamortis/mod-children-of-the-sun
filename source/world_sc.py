"""People, objects and ways of the Scythe of Elune. Numbers as in src/cots_scythe.cpp, places and looks: the author's GPS table (29 December 2026)."""
import math
BASE=(16219,15402,18799)
ORINDAL,RIDER,MOUNTED,WIFE,BOY,GIRL,JITTERS,VELINDE,UNSEEN=16809,25684,15649,8632,251,257,4325,2034,11686
def people(stock):
    base=dict(gossip_menu_id='0',AIName='',lootid='0',pickpocketloot='0',skinloot='0',mingold='0',maxgold='0',VerifiedBuild=None,flags_extra='0',rank='0',subname=None,HoverHeight='1',MovementType='0',RegenHealth='1',type_flags='0',exp='0',npcflag=0,ScriptName='cots_person')
    calm=dict(unit_flags=0x300,faction=1604,minlevel=60,maxlevel=60)
    def one(b,name,**k):return {a:None if v is None else str(v) for a,v in {**stock[b],**base,**calm,'name':name,**k}.items() if a in stock[b]}
    M,V,X=15402,16219,18799;dead=dict(type=6,unit_class=1,speed_walk=2,speed_run=1.7143,BaseAttackTime=2000)
    out={
    9700290:one(M,'Magister Orindal Ashmere',npcflag=3),9700291:one(M,'Magister Orindal Ashmere',npcflag=3),
    9700292:one(M,'Magister Orindal Ashmere',npcflag=3,ScriptName='cots_companion',unit_flags=0x100,RangeAttackTime=2000,HealthModifier=5,ManaModifier=8,DamageModifier=1),
    # on the roads for everybody: far too strong for one. He fights players and pays no heed to anybody else
    9700293:one(V,'Dark Rider',ScriptName='cots_dark_rider',faction=14,unit_flags=0x200,minlevel=63,maxlevel=63,rank=1,HealthModifier=16,DamageModifier=7,ArmorModifier=1,mechanic_immune_mask=0x1|0x2|0x10|0x40|0x200|0x400|0x10000,**{**dead,'speed_walk':1.8,'speed_run':1.6}),
    9700294:one(V,'Dark Rider',ScriptName='cots_person',minlevel=63,maxlevel=63,rank=1,faction=35,**dead),
    9700295:one(V,'Dark Rider',ScriptName='cots_snared',unit_flags=0x200,faction=14,minlevel=60,maxlevel=60,HealthModifier=2.7,DamageModifier=1.2,RegenHealth='0',ArmorModifier=1,flags_extra=64,mechanic_immune_mask=0x1|0x2|0x10|0x200|0x400|0x10000,**dead),
    9700296:one(V,"Farmer's Wife",minlevel=20,maxlevel=20,faction=35),9700297:one(V,"Farmer's Son",minlevel=5,maxlevel=5,faction=35),9700298:one(V,"Farmer's Daughter",minlevel=5,maxlevel=5,faction=35),
    9700299:one(V,'Jitters',minlevel=25,maxlevel=25,faction=35,npcflag=1),9700300:one(X,'The Lord',faction=35),9700307:one(V,'Velinde Starsong',faction=35)}
    for n,name in ((9700301,"Riders' Tracks"),(9700302,'The Yorgen farm'),(9700303,'The man from the barn'),(9700304,'Jitters questioned'),(9700305,"The mound in Roland's Doom"),(9700306,'The ambush in Deadwind Pass')):out[n]=one(X,name,ScriptName='',minlevel=1,maxlevel=1)
    return out
LOOKS={**{n:[ORINDAL] for n in (9700290,9700291,9700292)},9700293:[MOUNTED],9700294:[MOUNTED],9700295:[MOUNTED],9700296:[WIFE],9700297:[BOY],9700298:[GIRL],9700299:[JITTERS],9700300:[UNSEEN],9700307:[VELINDE],**{n:[UNSEEN] for n in range(9700301,9700307)}}
SWORD=(38632,0,0)
EQUIP={**{n:(12328,0,0) for n in (9700290,9700291,9700292)},9700293:SWORD,9700294:SWORD,9700295:(20536,0,0)}
# ---- the two patrols, there and back
PASS=[(-10918.154,-1972.5117,114.777),(-10861.756,-1916.9664,114.596),(-10847.696,-1881.2637,114.546),(-10814.494,-1855.1554,114.546),(-10729.421,-1836.6351,114.535),(-10696.73,-1846.8773,114.547),'way',(-10662.129,-1913.9847,115.775),(-10627.185,-1913.8907,117.696),(-10570.391,-1880.9963,115.58),(-10566.413,-1828.6613,106.157),
 (-10554.403,-1769.8715,91.899),(-10529.729,-1746.7576,88.105),(-10485.485,-1745.248,89.079),(-10461.921,-1739.1301,87.394),(-10462.504,-1683.8052,80.248),(-10465.369,-1630.5421,74.154),(-10459.731,-1602.7031,73.339),(-10455.235,-1575.2286,73.487),(-10451.857,-1544.9626,74.308),(-10451.609,-1536.8168,75.163),(-10450.951,-1527.157,74.696),(-10449.537,-1492.4835,74.493),(-10453.724,-1460.0486,70.515),(-10472.143,-1434.8405,66.508)]
WEST=[(-10828.596,263.21558,33.78),(-10804.342,268.70538,30.501),(-10784.64,195.02992,30.383),(-10753.458,135.39432,28.78),(-10751.054,102.69454,28.297),(-10755.832,70.324524,29.156),(-10783.073,-3.235,30.068),(-10804.055,-76.18569,29.026),(-10824.469,-132.66983,31.745),(-10834.759,-163.12967,33.732),(-10838.798,-179.52354,33.957),(-10846.384,-207.31975,36.949),
 (-10851.646,-234.72127,38.697),(-10865.771,-290.78204,38.021),(-10878.491,-322.4286,37.838),(-10890.815,-345.85803,39.505),(-10901.249,-359.06052,39.363),(-10944.246,-361.20422,39.828),(-10995.32,-360.74826,42.335),(-11022.806,-357.78864,43.876),(-11054.703,-370.6628,45.447),(-11089.427,-373.9019,44.543),(-11141.615,-376.09314,46.878)]
# the bend between points 6 and 9
BETWEEN=[(-10690.238,-1859.3285,114.54682),(-10687.945,-1888.917,114.19531),(-10673.223,-1908.8995,114.60738)]
PASS=[p for p in PASS if p!='way'] if not BETWEEN else PASS[:6]+BETWEEN+PASS[7:]
def there_and_back(w):return [(*p,4000 if i in (0,len(w)-1) else 0) for i,p in enumerate(w)]+[(*p,0) for p in w[-2:0:-1]]
# the same way there and back: the author's points, and between them, every eight yards, the way that the server itself finds on the way there (worked out from PASS and WEST)
import json;from pathlib import Path
ROADS=json.loads((Path(__file__).parent/'ways.json').read_text())
WAYS={97000300:there_and_back(ROADS['deadwind']),97000310:there_and_back(ROADS['duskwood'])}
_o=lambda w:round(math.atan2(w[1][1]-w[0][1],w[1][0]-w[0][0])%(2*math.pi),4)
SPAWNS={9700030:(9700293,0,*PASS[0],_o(PASS),600,None),9700031:(9700293,0,*WEST[0],_o(WEST),600,None),9700032:(9700290,0,-10475.128,-3190.7512,24.271883,.76455855,120,None),9700033:(9700291,0,-10372.338,-1517.384,87.238884,3.2079313,120,None)}
RIDES={9700030:97000300,9700031:97000310}
# ---- the tracks: his four places (the fourth on the road before Duskwood, where his patrol passes), and a few more prints in the direction in which they lead
TRACKS=[(-11155.874,-2158.4314,67.70888),(-10845.809,-2089.617,122.19625),(-10591.306,-2123.7976,90.90143),(-10465.369,-1630.5421,74.15364)]
HEADINGS=[1.1791, 6.1662, 0.3916, 1.4124]
TRAIL=[(-11157.19, -2160.701, 68.838, 1.1791), (-11156.047, -2159.767, 68.252, 1.1791), (-11155.1, -2157.344, 67.132, 1.1791), (-11155.205, -2155.895, 66.583, 1.1791), (-11154.062, -2154.96, 65.909, 1.1791), (-10848.35, -2088.966, 122.177, 6.1662), (-10847.141, -2089.813, 122.241, 6.1662), (-10844.553, -2090.067, 122.263, 6.1662), (-10843.186, -2089.573, 122.244, 6.1662), (-10841.976, -2090.42, 122.273, 6.1662), (-10593.843, -2124.466, 90.918, 0.3916), (-10592.374, -2124.617, 90.922, 0.3916), (-10589.99, -2123.579, 90.911, 0.3916), (-10589.036, -2122.482, 90.913, 0.3916), (-10587.568, -2122.633, 90.935, 0.3916), (-10466.125, -1633.054, 74.493, 1.4124), (-10465.228, -1631.881, 74.275, 1.4124), (-10464.868, -1629.306, 74.188, 1.4124), (-10465.304, -1627.919, 73.954, 1.4124), (-10464.408, -1626.746, 73.798, 1.4124)]
OBJECTS=[(9700196,10,520,"Riders' Tracks",.75,dict(Data0=43,Data1=121176,Data3=3000,ScriptName='cots_tracks')),(9700203,5,520,'Hoofprint',.5,{}),
 (9700197,5,7278,'Tree',.95,{}),(9700198,5,301,'Bush',1.6,{}),(9700199,5,8102,'The Scythe of Elune',1.3,{}),(9700200,5,7963,'Ring of Runes',.55,{}),(9700201,5,8639,'A Wound in the Air',1,{}),(9700202,5,20,'Mound of Loose Dirt',1,{})]
READY="He cannot be far ahead, $c. Tell me when you are ready."
JITTERS_SAYS="I don't know anything! I swear it! I don't know anything!"
READY2="He is on his way, $c, and he is in no hurry. Tell me when you are ready."
# Blizzard's vision of Velinde: she speaks Darnassian, and nobody of the Horde would understand a word of it
CHANGES=[{'table':'creature_text','key':{'CreatureID':'3946','GroupID':str(g),'ID':'0'},'expect':{'Language':'7','BroadcastTextId':str(1356+g)},'set':{'Language':'0'}} for g in range(5)]
# the tome in the Howling Vale belongs to the Alliance in the original game: the Horde sees it sparkle and can't open it
CHANGES.append({'table':'gameobject_template_addon','key':{'entry':'19027'},'expect':{'faction':'84','flags':'32'},'set':{'faction':'0'}})
