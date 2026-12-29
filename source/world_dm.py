"""People, places and changed stock rows of Dire Maul. Numbers as in module/.../cots_dire_maul.cpp, places: the author's GPS table (26 December 2026)."""
from world_two import CAELYNN
BASE=(20406,17094,11441)
CYSSA,NEMETH,OGRE=19596,16847,12473
SATYR=dict(ScriptName='cots_foe',unit_flags=0,faction=90,type=3,unit_class=1,minlevel=55,maxlevel=56,HealthModifier=.7,DamageModifier=.55,ArmorModifier=.8)
SIZE={9700334:1.5}
def people(stock):
    calm=dict(unit_flags=0x300,faction=1604,lootid='0',pickpocketloot='0',skinloot='0',mingold='0',maxgold='0',VerifiedBuild=None,flags_extra='0',rank='0',gossip_menu_id='0',AIName='',subname=None,ScriptName='cots_person',minlevel=60,maxlevel=60)
    def one(base,name,flag=2,**k):return {a:None if b is None else str(b) for a,b in {**stock[base],**calm,'name':name,'npcflag':flag,**k}.items()}
    C=lambda f=2,**k:one(20406,'Champion Cyssa Dawnrose',f,**k);A=lambda f=2:one(15402,'Magistrix Caelynn',f);N=lambda f=2:one(17094,'Nemeth Hawkeye',f)
    return {9700201:A(),9700202:C(),9700203:N(),      # in the hut at Camp Mojache
     9700204:C(2,ScriptName='cots_companion',unit_flags=0x100,HealthModifier=3,DamageModifier=1.6),9700205:C(0),9700206:one(11441,'Gordok Brute',0),9700207:C(0),       # before the eastern gate; on the king's platform, with those who kneel; before Onyxia's lair
     9700208:C(),9700209:A(0),9700210:N(0),            # at dawn, each with one of the three weapons
     # the last evening of Eldre'Thalas
     **{n:one(17094,name,1 if n in (9700315,9700318,9700320) else 0,faction=35,unit_class=1) for n,name in ((9700310,'Prince Tortheldrin'),(9700311,'Magister Kalendris'),(9700312,'Illyanna Ravenoak'),(9700314,"Azj'Tordin"),(9700315,"Arcanist Vael'anore"),(9700316,"Lord Vael'anore"),(9700317,"Young Vael'anore"),
        (9700318,'Lord Merithal'),(9700319,'Lady Merithal'),(9700320,'Magister Sorendil'),(9700321,'Mistress Sorendil'),(9700322,'Mistress Sorendil'),(9700323,'Highborne Guest'),(9700325,'Highborne Guest'),(9700324,'Court Musician'))},
     9700313:one(11441,'Ferra',0,faction=35,type=1),
     # at the stairs of the Athenaeum: on her own side, and for a while on his
     9700330:one(15402,'Magistrix Caelynn',0,ScriptName='cots_scholar',unit_flags=0,HealthModifier=4.5,DamageModifier=1,ManaModifier=6),
     # at the garden gate
     9700332:one(11441,'Wildspawn Satyr',0,**SATYR),9700333:one(11441,'Wildspawn Felsworn',0,**{**SATYR,'ScriptName':'cots_felsworn','HealthModifier':.6}),
     9700334:one(11441,'Satyr Warleader',0,**{**SATYR,'minlevel':58,'maxlevel':58,'HealthModifier':2.2,'DamageModifier':1.1}),9700335:one(11441,'Ironbark Protector',0,type=4,faction=35),
     **{n:one(18799,name,0,ScriptName='',minlevel=1,maxlevel=1) for n,name in ((9700340,'The garden gate held'),(9700341,'Magistrix Caelynn freed'),(9700342,"The last evening of Eldre'Thalas"),(9700240,"The steel heated in Onyxia's fire"),(9700241,'Onyxia slain'),(9700242,'The dawn at the Lariss Pavilion'))}}
LOOKS={9700201:[CAELYNN],9700209:[CAELYNN],9700203:[NEMETH],9700210:[NEMETH],9700206:[OGRE],**{n:[CYSSA] for n in (9700202,9700204,9700205,9700207,9700208)},**{n:[11686] for n in (9700240,9700241,9700242,9700340,9700341,9700342)},9700330:[CAELYNN],
 9700310:[11256],9700311:[14384],9700312:[11270],9700313:[1083],9700314:[14386],9700315:[14393],9700316:[11209],9700317:[11207],9700318:[14412],9700319:[14421],9700320:[14420],9700321:[14411],9700322:[11210],9700323:[11207,11208,11209,11210],9700325:[14408,14409,14410,14411],9700324:[14409,14411],
 9700332:[11345],9700333:[7649],9700334:[11340],9700335:[13489]}
EQUIP={**{n:(27405,27406,0) for n in (9700202,9700204,9700205,9700207)},9700208:(18348,0,0),9700209:(18122,0,0),9700210:(0,0,20488),9700203:(0,0,21550),9700206:(3361,0,0),9700312:(0,0,14118),9700332:(2179,0,0)}
SPAWNS={9700018:(9700201,1,-4351.2734,264.06744,26.317514,5.109626,120,None),9700019:(9700202,1,-4353.697,263.0836,26.317514,5.64762,120,None),9700020:(9700203,1,-4347.195,257.95953,26.317514,2.423557,120,None)}
# objects: the book in the library; the steel in the ground, cold and glowing; its glow; the light over the pavilion
BOOK=dict(entry=9700151,name="Foror's Compendium",display=4431,place=(429,122.04681,480.4358,-46.811783,4.378592),guid=9700110)
STEEL=[(9700152,5,4175,'Unfired Steel',1,{}),(9700153,10,4175,'Glowing Steel',1,dict(Data1=121103,ScriptName='cots_steel')),(9700154,5,1268,'Glow',1,{}),(9700155,5,3271,'Light',1,{}),(9700204,5,3271,'Light',.35,{})]
TALK={9700009:'The guests have arrived. Are you ready, mortal?',9700010:'House Merithal went in before us. Are we to join them?',9700011:'Three houses in one evening. I helped to build those pylons, guard, and I know what they consume.'}
CHANGES=[{'table':'item_template','key':{'entry':'18348'},'expect':{'name':"Quel'Serrar",'AllowableClass':'3','class':'2','displayid':'52784'},'set':{'AllowableClass':'-1'}}]
MUST={248076:11501,247567:14368}
HOSTS=[11501,11492,11490,11487,11488,11489]
