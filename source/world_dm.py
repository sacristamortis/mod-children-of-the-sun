"""People, places and changed stock rows of Dire Maul. Numbers as in module/.../cots_dire_maul.cpp, places: the author's GPS table (26 December 2026)."""
from world_two import CAELYNN
BASE=(20406,17094,11441)
CYSSA,NEMETH,OGRE=19596,16847,12473
def people(stock):
    calm=dict(unit_flags=0x300,faction=1604,lootid='0',pickpocketloot='0',skinloot='0',mingold='0',maxgold='0',VerifiedBuild=None,flags_extra='0',rank='0',gossip_menu_id='0',AIName='',subname=None,ScriptName='cots_person',minlevel=60,maxlevel=60)
    def one(base,name,flag=2,**k):return {a:None if b is None else str(b) for a,b in {**stock[base],**calm,'name':name,'npcflag':flag,**k}.items()}
    C=lambda f=2,**k:one(20406,'Champion Cyssa Dawnrose',f,**k);A=lambda f=2:one(15402,'Magistrix Caelynn',f);N=lambda f=2:one(17094,'Nemeth Hawkeye',f)
    return {9700201:A(),9700202:C(),9700203:N(),      # in the hut at Camp Mojache
     9700204:C(0),9700205:C(0),9700206:one(11441,'Gordok Brute',0),9700207:C(0),       # before the eastern gate; on the king's platform, with those who kneel; before Onyxia's lair
     9700208:C(),9700209:A(0),9700210:N(0),            # at dawn, each with one of the three weapons
     **{n:one(18799,name,0,ScriptName='',minlevel=1,maxlevel=1) for n,name in ((9700240,"The steel heated in Onyxia's fire"),(9700241,'Onyxia slain'),(9700242,'The dawn at the Lariss Pavilion'))}}
LOOKS={9700201:[CAELYNN],9700209:[CAELYNN],9700203:[NEMETH],9700210:[NEMETH],9700206:[OGRE],**{n:[CYSSA] for n in (9700202,9700204,9700205,9700207,9700208)},**{n:[11686] for n in (9700240,9700241,9700242)}}
EQUIP={**{n:(27405,27406,0) for n in (9700202,9700204,9700205,9700207)},9700208:(18348,0,0),9700209:(18122,0,0),9700210:(0,0,20488),9700203:(0,0,21550),9700206:(3361,0,0)}
SPAWNS={9700018:(9700201,1,-4351.2734,264.06744,26.317514,5.109626,120,None),9700019:(9700202,1,-4353.697,263.0836,26.317514,5.64762,120,None),9700020:(9700203,1,-4347.195,257.95953,26.317514,2.423557,120,None)}
# objects: the book in the library; the steel in the ground, cold and glowing; its glow; the light over the pavilion
BOOK=dict(entry=9700151,name="Foror's Compendium",display=4431,place=(429,122.04681,480.4358,-46.811783,4.378592),guid=9700110)
STEEL=[(9700152,5,4175,'Unfired Steel',1,{}),(9700153,10,4175,'Glowing Steel',1,dict(Data1=121103,ScriptName='cots_steel')),(9700154,5,1268,'Glow',1,{}),(9700155,5,3271,'Light',1,{})]
CHANGES=[{'table':'item_template','key':{'entry':'18348'},'expect':{'name':"Quel'Serrar",'AllowableClass':'3','class':'2','displayid':'52784'},'set':{'AllowableClass':'-1'}}]
MUST={248076:11501,247567:14368}
HOSTS=[11501,11492,11490,11487,11488,11489]
