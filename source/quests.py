"""Act One: everything about quests 1 to 11 that is not in the texts. Quest number = 121000 + number in the campaign."""
Q0=121000
# people of ours; numbers as in cots_act_one.h
P=dict(MirvedaRoad=9700001,MirvedaCamp=9700002,ValannaCamp=9700003,MirvedaEscort=9700004,ValannaBeside=9700005,DawnsingerOutside=9700006,MirvedaBeside=9700007,
 CreditTravelers=9700010,CreditLaidToRest=9700019,CreditFound=9700020)
STOCK=dict(Mirveda=15402,Valanna=16219,Dawnsinger=17098,Sorrelon=16288)
ITEM={'Living Root':(1699,'Deprecated Jungle Stalker Tail'),'Jar of Grave Soil':(5438,'OLDPlague Vials'),'Warding Crystal':(22899,'Etched Crystal')}
# number: giver, taker, level, minimum, kills [(creature, count, line in the log)], items [(item, count, dropped by, chance)], after, category, reputation, log, back, gestures offer/open/done/reward
QUESTS={
1:dict(s=15402,e=15402,lv=9,mn=7,kill=[(15654,10,''),(15657,6,'')],after=[8488],sort=3430,rep=911,log='Kill 10 Plaguebone Pillagers and 6 Darkwraiths around the East Sanctum, then return to Apprentice Mirveda.',back='Return to Apprentice Mirveda at the East Sanctum in Eversong Woods.',em=((1,274,1,25),6,1,(274,1,1,273))),
2:dict(s=15402,e=15402,lv=9,mn=7,item=[('Living Root',8,[15637],50)],after=[Q0+1],sort=3430,rep=911,log='Collect 8 Living Roots from the Withered Green Keepers in Eversong Woods, then return to Apprentice Mirveda.',back='Return to Apprentice Mirveda at the East Sanctum in Eversong Woods.',em=((1,1,274,1),1,1,(16,1,274,1))),
3:dict(s=15402,e=9700001,lv=10,mn=8,kill=[(9700004,1,'Mirveda escorted across the Elrendar')],after=[Q0+2,9255],sort=3430,rep=911,log='Escort Apprentice Mirveda across the Elrendar and along the road into the Ghostlands.',back='Speak with Apprentice Mirveda beside the road in the Ghostlands.',em=((1,274,25,1),1,1,(274,1,25,2))),
4:dict(s=16219,e=16219,lv=12,mn=10,kill=[(9700020,5,'Fallen Farstriders found'),(9700019,5,'Fallen Farstriders laid to rest')],after=[9143],sort=3433,rep=911,log="Find the 5 Fallen Farstriders on the far side of the lake, carry them to the old tree near Zeb'Sora and lay them to rest there. Then return to Ranger Valanna.",back="Return to Ranger Valanna near Zeb'Sora in the Ghostlands.",em=((1,274,1,25),1,1,(66,1,273,1))),
5:dict(s=9700003,e=9700003,lv=17,mn=14,kill=[(16344,10,''),(16346,8,'')],after=[Q0+4,9146],sort=3433,rep=922,log="Kill 10 Shadowpine Headhunters and 8 Shadowpine Hexxers in the southern Ghostlands, then return to Ranger Valanna at her camp.",back='Return to Ranger Valanna at her camp in the southern Ghostlands.',em=((1,274,25,1),6,6,(273,1,1,25))),
6:dict(s=9700002,e=9700002,lv=17,mn=14,item=[('Jar of Grave Soil',10,[16302,16305],50)],after=[Q0+3,Q0+5],sort=3433,rep=922,log="Collect 10 Jars of Grave Soil from the Risen Stalkers and Dreadbone Sentinels in the southern Ghostlands, then return to Apprentice Mirveda at Valanna's camp.",back="Return to Apprentice Mirveda at Valanna's camp in the southern Ghostlands.",em=((1,274,1,25),6,1,(274,1,1,0))),
7:dict(s=9700003,e=9700003,lv=19,mn=17,kill=[(16317,10,''),(16319,8,'')],after=[Q0+6],needs=9164,sort=3433,rep=922,log="Kill 10 Deatholme Necromancers and 8 Nerubis Centurions with Valanna and Mirveda, then return to Valanna's camp.",back='Return to Ranger Valanna at her camp in the southern Ghostlands.',em=((25,1,1,274),5,1,(1,1,274,1))),
8:dict(s=9700003,e=9700005,lv=20,mn=17,kill=[(16329,1,"Dar'Khan Drathir slain")],after=[Q0+7],needs=9167,sort=3433,rep=922,hard=1,log="Slay Dar'Khan Drathir in his tower at Deatholme.",back="Speak with Ranger Valanna beside Dar'Khan's body.",em=((1,5,274,25),5,1,(1,274,1,25))),
9:dict(s=17098,e=9700006,lv=20,mn=18,kill=[(9700010,3,'Careless Travelers sent to the ambassador')],after=[],sort=1637,rep=911,log='Find the 3 Careless Travelers in the Drag and send them to Ambassador Dawnsinger, who waits outside, beside Grommash Hold.',back='Speak with Ambassador Dawnsinger outside, beside Grommash Hold in Orgrimmar.',em=((1,1,25,2),6,1,(273,1,274,2))),
10:dict(s=16288,e=16288,lv=15,mn=12,item=[('Warding Crystal',10,[1912,1867],50)],after=[],sort=130,rep=922,log='Collect 10 Warding Crystals from the Dalaran Protectors and Dalaran Apprentices around Ambermill, then return to Advisor Sorrelon at the Sepulcher.',back='Return to Advisor Sorrelon at the Sepulcher in Silverpine Forest.',em=((1,274,1,25),6,1,(1,274,1,2))),
11:dict(s=16288,e=16288,lv=18,mn=14,kill=[(1940,8,''),(1943,6,'')],after=[Q0+10],sort=130,rep=68,log='Kill 8 Rot Hide Plague Weavers and 6 Raging Rot Hides along Lordamere Lake, then return to Advisor Sorrelon at the Sepulcher.',back='Return to Advisor Sorrelon at the Sepulcher in Silverpine Forest.',em=((1,274,1,25),6,1,(273,1,274,1))),
}
# by quest level; 14 and up is the scale of Individual Progression as found in Ashes 5.0.4, below that its straight continuation
XP={9:780,10:840,12:900,15:1050,17:1250,18:1350,19:1450,20:1550}
MONEY={9:300,10:350,12:500,15:750,17:900,18:1000,19:1100,20:1200}
AREA={'eversong':462,'ghostlands':463,'orgrimmar':321,'silverpine':21}
MAPAREA={1:462,2:462,3:463,4:463,5:463,6:463,7:463,8:463,9:321,10:21,11:21}
# where a hand-in or a deed has one fixed place: (map, x, y)
SPOT={9700001:(530,7878.5,-6809.4),9700002:(530,7420.3,-6731.1),9700003:(530,7422.5,-6735.7),9700004:(530,7878.5,-6809.4),9700005:(530,6478.9,-6373.7),9700006:(1,1995.2,-4248.4),9700019:(530,8062.8,-7583.3),16329:(530,6478.9,-6373.7)}
SPOTS={9700020:[(530,7931,-7731),(530,7986,-7704),(530,8022,-7734),(530,8015,-7791),(530,7961,-7812)],9700010:[(1,1778.2,-4481.6),(1,1929.7,-4512.1),(1,1908.2,-4454.8)]}
