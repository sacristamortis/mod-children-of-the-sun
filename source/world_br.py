"""People, objects and texts of Blackrock. Numbers as in module/.../cots_blackrock.cpp, places: the author's GPS table (26 December 2026), rows 11 to 16."""
import math
BASE=(9836,14387)
def people(stock):
    calm=dict(unit_flags=0x300,faction=1604,lootid='0',pickpocketloot='0',skinloot='0',mingold='0',maxgold='0',VerifiedBuild=None,flags_extra='0',rank='0',gossip_menu_id='0',AIName='',subname=None,ScriptName='cots_person',minlevel=60,maxlevel=60,npcflag=0)
    def one(base,name,**k):return {a:None if b is None else str(b) for a,b in {**stock[base],**calm,'name':name,**k}.items()}
    return {9700249:one(14387,'Lothos Riftwaker'),9700284:one(9836,'Mathredis Firestar'),         # Lothos at Flame Crest, Mathredis on the ledge
     **{n:one(18799,name,ScriptName='',minlevel=1,maxlevel=1) for n,name in ((9700285,"Kariel's last camp"),(9700286,'The unfinished libram'))}}
LOOKS={9700249:[21009],9700284:[21011],9700285:[11686],9700286:[11686]}
EQUIP={};SPAWNS={}
# Kariel's camp: the dead fire on the author's point, the bedrolls on the side away from the mountain, so that whoever lies there looks at it
OBJECTS=[(9700166,5,8464,'Cold Ashes',1,{}),(9700167,5,7665,'Bedroll',1.5,{}),(9700168,10,7496,'Bedroll, Never Untied',.7,dict(Data1=121108,ScriptName='cots_bedroll')),(9700169,5,3271,'Light',.12,{})]
X,Y,Z,_mt=-7807.1245,-2234.891,133.4394,1.31
_at=lambda a,r:(round(X+r*math.cos(_mt+math.pi+a),3),round(Y+r*math.sin(_mt+math.pi+a),3))
CAMP=[(9700111,9700166,X,Y,Z,3.8338215),(9700112,9700167,*_at(-.75,2.4),Z,_mt),(9700113,9700168,*_at(.75,2.4),Z,_mt)]
READY="Say nothing for the moment. Tell me when you are ready."
MUST={4597:9836,3328:14387,32039:10181,32054:16287}
MAYBE={4569:10267,4594:9536}
HOSTS=[]
