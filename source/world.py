"""People and objects of Act One. Places and turns of the objects: the author's Noggit project (act-one-places.json)."""
def people(stock):
    """stock: rows of the stock table creature_template by number"""
    def of(base,**k):return {**stock[base],'gossip_menu_id':'0','AIName':'','ScriptName':'cots_person','lootid':'0','pickpocketloot':'0','skinloot':'0','mingold':'0','maxgold':'0','VerifiedBuild':None,'flags_extra':'0',**{a:str(b) for a,b in k.items()}}
    calm=dict(unit_flags=0x300,faction=1604)          # nobody can attack them, and they attack nobody
    M,V=15402,16219
    out={
    9700001:of(M,minlevel=10,maxlevel=10,npcflag=2,**calm),
    9700002:of(M,minlevel=18,maxlevel=18,npcflag=2,**calm),
    9700003:of(V,minlevel=20,maxlevel=20,npcflag=2,**calm),
    9700004:of(M,minlevel=10,maxlevel=10,npcflag=0,**calm),
    9700005:of(V,minlevel=20,maxlevel=20,npcflag=2,unit_flags=0x100,faction=1604,ScriptName='cots_companion',HealthModifier=4,DamageModifier=1.6,RangeAttackTime=2000),
    9700007:of(M,minlevel=18,maxlevel=18,npcflag=0,unit_flags=0x100,faction=1604,ScriptName='cots_companion',HealthModifier=4,ManaModifier=6,DamageModifier=1),
    9700006:of(17098,npcflag=2,**calm)}
    for i,n in enumerate((9700011,9700012,9700013)):out[n]=of(18799,name='Careless Traveler',subname=None,minlevel=20,maxlevel=20,npcflag=1,**calm)
    for i,n in enumerate(('Elithas','Morwenna','Jastor','Belorin','Sariel')):out[9700021+i]=of(V,name=n,subname='Fallen Farstrider',minlevel=12,maxlevel=12,npcflag=1,**calm)
    for n,name in ((9700010,'Careless Travelers sent to the ambassador'),(9700019,'Fallen Farstriders laid to rest'),(9700020,'Fallen Farstriders found')):out[n]=of(18799,name=name,subname=None,minlevel=1,maxlevel=1,npcflag=0,ScriptName='',**calm)
    return out
LOOKS={9700001:15930,9700002:15930,9700004:15930,9700007:15930,9700003:16069,9700005:16069,9700006:16850,9700011:18211,9700012:18212,9700013:16693,
 9700021:16088,9700022:16090,9700023:15906,9700024:16088,9700025:15520,9700010:11686,9700019:11686,9700020:11686}
EQUIP={9700001:(12328,0,0),9700002:(12328,0,0),9700004:(12328,0,0),9700007:(12328,0,0),9700003:(12890,0,5262),9700005:(12890,0,5262),9700021:(0,0,5259),9700022:(0,0,5262),9700023:(0,0,5259),9700024:(0,0,5259),9700025:(0,0,5262)}
# model in his project -> (display of the game, what it is, note)
MODEL={'TAURENSACK02':(323,'Sack',''),'BE_BOTTLE01':(6802,'Bottle',''),'BE_BOTTLE03':(8516,'Bottle',''),'INSCRIPTION_SCROLL_BOXSIDE':(8704,'Scrolls',''),'INSCRIPTION_SCROLL_BOXUP':(8705,'Scrolls',''),
 'ELWYNNCAMPFIRE':(192,'Campfire',''),'PUMPKIN01':(60,'Pumpkin',''),'KARAZAHNCRATE01':(7489,'Crate',''),'BE_TABLE_SMALL01':(6916,'Table',''),'BE_CHAIR01':(6980,'Chair',''),'WOODCROSS01':(6501,'Grave',''),'WOODCROSS02':(12,'Grave',''),
 # the game has these seven models, but no number under which they can be placed: ours, in the client patch and in gameobjectdisplayinfo_dbc
 'BE_PILLOW_01':(9660,'Pillow',''),'BE_PLANTER_SHORT_01':(9661,'Planter',''),'BE_TENT01':(9662,'Tent',''),'SILVERMOONTREE09':(9663,'Elderbloom',''),
 'GHOSTLAND_PLANTER_01':(9664,'Planter',''),'GHOSTLAND_PLANTER_02':(9665,'Planter',''),'GHOSTLAND_PLANTER_03':(9666,'Planter','')}
# beside the two guards at the entrance, with the pumpkin in its planter again
MOVED={'BE_PLANTER_SHORT_01':(7562.2,-6775.6,90.31),'GHOSTLAND_PLANTER_02':(7549.3,-6780.0,90.04),'PUMPKIN01':(7549.346,-6780.035,93.125)}
GRAVE=['Elithas','Morwenna','Jastor','Belorin','Sariel']
def phase(o):
    s=o['set']
    return {'A':4,'B':1,'C':4,'D':8,'E':16,'F':1,'I':1,'J':32}[s] if s!='G' else 4<<GRAVE.index(o['name'])
CANDLE=dict(map=530,x=8717.429,y=-6659.4116,z=72.75457,o=2.1132357,display=100,name='Candle')
