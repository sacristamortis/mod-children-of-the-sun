"""People and places of Azshara, the memory of Eldarath, the council, Jaedenar and Winterspring. Numbers as in module/.../cots_azshara.h, places and looks: the author's (GPS table, Noggit, chat, 26 and 27 December 2026)."""
from world_two import CAELYNN,VAELORIN,VAL,MIR,SAR
from world_dm import CYSSA,NEMETH
BASE=(4198,17095,17252,22203,11859,18733,17162,8716,11486,6200)
YSENDRA,SAELHAI,BETHAMARA,JINYAEL,MARKRI,PRINCE=9938,2202,6348,11048,30120,11256
SOLDIERS=[14613,14614,14615];MEN,WOMEN=[9549,4405,4414],[9294,4399,9551]
UNSEEN=11686;RIDERS=[15427,15428]
def people(stock):
    base=dict(gossip_menu_id='0',AIName='',lootid='0',pickpocketloot='0',skinloot='0',mingold='0',maxgold='0',VerifiedBuild=None,flags_extra='0',rank='0',subname=None,HoverHeight='1',MovementType='0',RegenHealth='1',type_flags='0')
    calm=dict(unit_flags=0x300,faction=1604,minlevel=60,maxlevel=60);walks=dict(unit_flags=0x100,faction=1604,RangeAttackTime=2000)
    def one(b,name,flag=0,script='cots_person',**k):
        r={**stock[b],**base,'name':name,'npcflag':flag,'ScriptName':script,**k};r={a:None if v is None else str(v) for a,v in r.items() if a in stock[b]};return r
    P=lambda b,name,flag=0,**k:one(b,name,flag,**{**calm,**k})
    V,M,N,S,BA,C=16219,15402,17094,17097,17095,20406
    # the memory. An ordinary creature of level 54 has about 2500 health; the soldiers have half of that and hit more weakly
    D=dict(script='cots_dream',unit_flags=0,mechanic_immune_mask='0')
    elf=lambda name,flag=0,hp=.5,dmg=.45,**k:one(V,name,flag,**{**D,'faction':1604,'unit_flags':0x100,'minlevel':53,'maxlevel':54,'HealthModifier':hp,'DamageModifier':dmg,'BaseAttackTime':2000,**k})
    mage=lambda name:one(M,name,1,**{**D,'faction':1604,'unit_flags':0x100,'minlevel':55,'maxlevel':55,'HealthModifier':.8,'DamageModifier':.5})
    foe=lambda b,name,hp,dmg,lo=53,hi=55,**k:one(b,name,0,**{**D,'faction':14,'minlevel':lo,'maxlevel':hi,'exp':'0','HealthModifier':hp,'DamageModifier':dmg,'ArmorModifier':1,'BaseAttackTime':2000,'flags_extra':64,**k})      # 64: no experience, because they never end
    out={
    9700211:P(V,'Ranger Valanna',2),9700212:P(M,'Apprentice Mirveda',2),9700213:P(N,'Nemeth Hawkeye',2),       # at Valormok
    9700214:one(V,'Ranger Valanna',0,'cots_companion',**{**walks,'minlevel':55,'maxlevel':55,'HealthModifier':4,'DamageModifier':1.6}),
    9700215:one(M,'Apprentice Mirveda',0,'cots_companion',**{**walks,'minlevel':54,'maxlevel':54,'HealthModifier':4,'ManaModifier':6,'DamageModifier':1}),
    9700216:P(M,'Apprentice Mirveda',3),9700217:P(V,'Ranger Valanna'),9700218:P(N,'Nemeth Hawkeye'),             # in the ruins
    9700219:one(M,'Braelyn Firehand',0,'cots_stray',unit_flags=0,faction=1434,minlevel=55,maxlevel=55,HealthModifier=1.3,ManaModifier=2,DamageModifier=1,mingold=300,maxgold=700),     # an ordinary enemy in Jaedenar
    # the council
    9700220:P(17098,'Ambassador Dawnsinger'),9700221:P(V,'Champion Pyreanor'),9700222:P(M,'Apprentice Mirveda'),9700223:P(V,'Ranger Valanna'),9700224:P(N,'Nemeth Hawkeye'),9700225:P(S,'Advisor Sarophas'),9700226:P(M,'Magistrix Caelynn'),
    9700227:P(BA,'Balandar Brightstar'),9700228:P(C,'Champion Cyssa Dawnrose'),9700229:P(4198,'Braelyn Firehand'),9700230:P(M,'Magister Vaelorin'),9700231:P(18799,'The Voice'),
    9700233:one(17162,'Magistrix Elosai',0,'cots_stray',faction=7,unit_flags=0,minlevel=55,maxlevel=55,exp='0'),          # one of the Wretched, in Winterspring
    9700282:P(M,'Apprentice Mirveda',2),9700283:P(V,'Ranger Valanna'),       # beside the Dead Scar, at the very end
    # Eldarath
    9700250:elf('Captain Ysendra',hp=3.5,dmg=1,minlevel=57,maxlevel=57),9700251:mage("Sael'hai"),9700252:mage("Beth'Amara"),9700253:mage("Jin'yael"),9700254:mage('Markri'),
    9700255:elf('Soldier of Eldarath'),9700256:elf('Archer of Eldarath',dmg=.4),9700257:elf('Citizen of Eldarath',hp=.25,dmg=.1,minlevel=50,maxlevel=52),9700258:elf('Citizen of Eldarath',hp=.25,dmg=.1,minlevel=50,maxlevel=52),
    9700260:foe(17252,'Felguard Invader',1,1,53,54),9700261:foe(22203,'Infernal Invader',1.1,1,53,54),9700262:foe(11859,'Doomguard Invader',1.2,1.05,54,55),
    9700263:foe(18733,'Fel Reaver',12,1.6,55,55,BaseAttackTime=2500,rank=1,unit_class=1),9700264:foe(8716,'Herald of the Queen',1.8,1.15,55,55),
    9700265:P(11486,'Stranger',unit_class=1),9700266:P(18799,"Beth'Amara"),9700267:P(18799,"Jin'yael"),9700268:P(18799,'Markri'),9700269:P(18799,"Sael'hai"),
    9700234:elf('Ilyssa'),9700235:elf('Veredra'),9700236:elf('Guardian of Eldarath'),9700237:mage("Markri's Apprentice"),9700280:foe(17252,"Queen's Rider",1.2,1,54,54),
    9700276:P(V,'Soldier of Eldarath',script=''),9700277:P(V,'Citizen of Eldarath',script=''),9700278:P(V,'Captain Ysendra',script=''),9700279:P(18799,'Pillar',script='')}
    for n,name in ((9700270,'The four who hold the barrier'),(9700271,'The streets of Eldarath'),(9700272,'People saved from Eldarath'),(9700273,'The voice in the deep'),(9700274,'The ridge above Eldarath'),(9700275,"The council of the sin'dorei"),(9700281,'The second council')):out[n]=P(18799,name,script='',minlevel=1,maxlevel=1)
    return out
LOOKS={**{n:[VAL] for n in (9700211,9700214,9700217,9700223,9700283)},**{n:[MIR] for n in (9700212,9700215,9700216,9700222,9700282)},**{n:[NEMETH] for n in (9700213,9700218,9700224)},9700219:[19846],9700220:[16850],9700221:[21264],9700225:[SAR],9700226:[CAELYNN],
 9700227:[16848],9700228:[CYSSA],9700229:[19846],9700230:[VAELORIN],9700231:[UNSEEN],9700233:[16869],9700250:[YSENDRA],9700251:[SAELHAI],9700252:[BETHAMARA],9700253:[JINYAEL],9700254:[MARKRI],9700255:SOLDIERS,9700256:SOLDIERS,
 9700257:MEN,9700258:WOMEN,9700260:[14255],9700261:[169],9700262:[1912],9700263:[18671],9700264:[11207],9700265:[PRINCE],**{n:[UNSEEN] for n in (9700266,9700267,9700268,9700269,9700279,*range(9700270,9700276),9700281)},9700276:SOLDIERS,9700277:[MEN[0],MEN[1],WOMEN[0],WOMEN[1]],9700278:[YSENDRA],
 9700234:[14613],9700235:[14614],9700236:SOLDIERS,9700237:[WOMEN[1]],9700280:RIDERS}
SIZE={9700263:.5}         # the game draws this one at twice the size of the model in Noggit
BOW,STAFF=(12890,0,5262),(12328,0,0)
EQUIP={**{n:BOW for n in (9700211,9700214,9700217,9700223,9700283)},**{n:STAFF for n in (9700212,9700215,9700216,9700222)},**{n:(0,0,21550) for n in (9700213,9700218,9700224)},9700228:(27405,27406,0),9700225:(24320,0,0),9700221:(29403,27406,0),9700229:(11343,0,0),9700219:(11343,0,0),9700227:(3364,0,0),
 9700250:(17382,0,5258),9700255:(5598,0,0),9700256:(5598,0,5258),9700253:STAFF,9700254:STAFF,9700260:(2809,0,0),9700276:(5598,0,0),9700234:(5598,0,0),9700235:(5598,0,0),9700236:(5598,0,0),9700280:(5598,0,0)}
SPAWNS={9700021:(9700211,1,3605.1626,-4399.734,116.277596,3.3296902,120,None),9700022:(9700212,1,3603.7021,-4397.9585,116.302635,4.099381,120,(1,0)),9700023:(9700213,1,3599.2234,-4398.967,115.70394,5.9882646,120,None),
 9700024:(9700219,1,5060.0,-524.0,313.3,3.93,300,None),9700025:(9700233,1,6461.7925,-4247.566,665.67285,.36247277,300,None)}
# objects: the dome, the rocks at the temple door, the portal (Darnassus), the four tablets, the light in the council, the runes of the wizards
OBJECTS=[(9700156,5,7203,'The Barrier of Eldarath',1,{}),(9700157,0,2230,'Fallen Rocks',1,{}),(9700158,5,4393,'Portal',1,{}),(9700159,5,2651,"Tablet of Beth'Amara",1,{}),(9700160,5,2652,"Tablet of Jin'yael",1,{}),(9700161,5,2653,'Tablet of Markri',1,{}),(9700162,5,2654,"Tablet of Sael'hai",1,{}),(9700163,5,343,'Rune of the Barrier',2.5,{}),(9700164,5,342,'Rune of the Barrier',1.5,{}),(9700165,5,7284,'One Blade of Grass',.18,{})]
READY="They're waiting, $c. Tell me when you're ready."
READY2="They're coming, $c! Tell me when you're ready."
WORDS="We're ready when you are, $n. Speak the words."
SPARE_GUIDS={6506:17098,29251:4198,35886:8379}
