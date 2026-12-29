"""Azshara and the first council: everything about these 14 quests that is not in the texts. Same form as quests.py. Levels: the stock world (Individual Progression may differ; the installer counts the enemies)."""
Q0=121000
ITEM={'Whispering Shard':(23026,'NPC Equip 23026'),'Splinter of the Barrier':(22896,'Healing Crystal'),"Sealed Tablet of Beth'Amara":(20416,'Crest of Beckoning: Fire'),"Sealed Tablet of Sael'hai":(20418,'Crest of Beckoning: Thunder'),
 "Sealed Tablet of Jin'yael":(20419,'Crest of Beckoning: Earth'),'Sealed Tablet of Markri':(20420,'Crest of Beckoning: Water'),'Last Splinter of the Barrier':(23443,'NPC Equip 23443')}
AZ,OG,FER=181,321,121
V,M,N=9700211,9700212,9700213              # at Valormok
MR=9700216                                  # Mirveda in the ruins
DA,CA=17098,9700201                         # Blizzard's ambassador; Caelynn in the hut at Camp Mojache
vv='at Valormok in Azshara'
va,mi,ne=(f'{n} {vv}' for n in ('Ranger Valanna','Apprentice Mirveda','Nemeth Hawkeye'))
def q(s,lv,mn,after,log,back,em,e=None,**k):return {**dict(s=s,e=e or s,lv=lv,mn=mn,after=[a if a>1000 else Q0+a for a in after],area=AZ,sort=16,rep=911,log=log,back=back,em=em),**k}
QUESTS={
45:q(V,47,45,[],f'Kill 12 Spitelash Warriors and 10 Spitelash Screamers on the coast of Azshara, then return to {va}.',f'Return to {va}.',((1,274,1,25),6,1,(1,1,274,1)),kill=[(6190,12,''),(6193,10,'')]),
47:q(M,47,45,[],f'Collect 10 Whispering Shards from the Highborne Apparitions and Highborne Lichlings at the shrine in western Azshara, then return to {mi}.',f'Return to {mi}.',((1,274,1,1),1,1,(16,5,1,25)),item=[('Whispering Shard',10,[6116,6117],60)]),
49:q(N,48,46,[45],f'Kill 12 Timberweb Recluses on the way to the ridge above the ruins of Eldarath, then return to {ne}.',f'Return to {ne}.',((1,1,274,25),1,1,(1,1,274,1)),kill=[(8762,12,'')]),
57:q(V,52,49,[45,47],f"Kill 10 Blood Elf Reclaimers and 6 Blood Elf Surveyors in northern Azshara, recover the Sealed Tablet of Beth'Amara, and return to {va}.",f'Return to {va}.',((1,274,1,25),6,1,(1,274,1,1)),kill=[(6199,10,''),(6198,6,'')],item=[("Sealed Tablet of Beth'Amara",1,[6199,6198],20)]),
161:q(M,52,49,[47],f"Kill 10 Legashi Satyrs and 6 Legashi Hellcallers, recover the Sealed Tablet of Sael'hai, and return to {mi}.",f'Return to {mi}.',((1,1,274,1),6,1,(1,5,1,6)),kill=[(6200,10,''),(6202,6,'')],item=[("Sealed Tablet of Sael'hai",1,[6200,6202],20)]),
62:q(N,54,51,[47],f"Kill 8 Arkkoran Clackers and 6 Arkkoran Muckdwellers at the Temple of Arkkoran, recover the Sealed Tablet of Jin'yael, and return to {ne}.",f'Return to {ne}.',((1,1,274,25),1,1,(1,1,274,1)),kill=[(6135,8,''),(6136,6,'')],item=[("Sealed Tablet of Jin'yael",1,[6135,6136],20)]),
64:q(V,54,51,[47],f'Kill 10 Spitelash Battlemasters and 6 Spitelash Enchantresses at the Ravencrest Monument, recover the Sealed Tablet of Markri, and return to {va}.',f'Return to {va}.',((1,1,274,25),1,1,(1,274,1,1)),kill=[(7885,10,''),(7886,6,'')],item=[('Sealed Tablet of Markri',1,[7885,7886],20)]),
50:q(V,54,51,[49,57,62,64,161],f'Go with Valanna and Mirveda to the ridge above the ruins of Eldarath, then return to {va}.',f'Return to {va}.',((1,1,274,1),1,1,(1,1,274,1)),kill=[(9700274,1,'The ridge above Eldarath')]),
51:q(V,54,51,[50],f'Kill 14 Spitelash Myrmidons in the ruins of Eldarath, then return to {va}.',f'Return to {va}.',((1,274,1,25),1,1,(1,1,274,1)),kill=[(6196,14,'')]),
54:q(M,54,51,[50],f'Collect 12 Splinters of the Barrier from the Spitelash Sirens in the ruins of Eldarath, then return to {mi}.',f'Return to {mi}.',((1,1,274,1),1,1,(16,1,1,274)),item=[('Splinter of the Barrier',12,[6195],45)]),
69:q(M,55,52,[51,54],'Meet Mirveda, Valanna and Nemeth in the ruins of Eldarath, tell Mirveda that you are ready to speak the words, and live through the night on which the city fell.','Speak with Apprentice Mirveda in the ruins of Eldarath.',((1,274,1,1),1,1,(1,1,274,1)),e=MR,hard=1,
 kill=[(9700270,4,'The four who hold the barrier'),(9700271,1,'The streets of Eldarath'),(9700272,19,'People saved from Eldarath'),(9700273,1,'The voice in the deep')]),
162:q(M,55,52,[69],'Bring the Last Splinter of the Barrier to Ambassador Dawnsinger in Grommash Hold in Orgrimmar.','Speak with Ambassador Dawnsinger in Grommash Hold in Orgrimmar.',((1,274,1,1),1,1,(1,1,274,1)),e=DA,handarea=OG,start='Last Splinter of the Barrier',item=[('Last Splinter of the Barrier',1,[],0)]),
74:q(DA,55,52,[162],'Tell Ambassador Dawnsinger that you are ready, and attend the council of the blood elves.','Speak with Ambassador Dawnsinger in Grommash Hold in Orgrimmar.',((1,274,1,1),1,1,(1,1,274,1)),area=OG,sort=1637,kill=[(9700275,1,"The council of the sin'dorei")]),
163:q(DA,57,54,[74],'Speak with Magistrix Caelynn at Camp Mojache in Feralas.','Speak with Magistrix Caelynn at Camp Mojache in Feralas.',((1,1,274,2),1,1,(1,1,274,25)),e=CA,area=FER,sort=357),
}
XP={47:4200,48:4400,52:5100,54:5400,55:5600,57:6000}
MONEY={47:8100,48:8400,52:9600,54:10500,55:11000,57:12000}
DOOR={}
RUINS=(1,3545.5,-5177.4)
SPOT={V:(1,3566.5,-4403),M:(1,3568.3,-4395.5),N:(1,3566.9,-4399.5),MR:RUINS,DA:(1,1914.8,-4124),9700274:(1,3675.1,-5046.6),9700271:(1,3546,-5184),9700272:(1,3546.5,-5330),9700273:(1,3598.3,-6295.1),9700275:(1,1914.8,-4124)}
SPOTS={9700270:[(1,3410.8,-5245.1),(1,3544.3,-5152.2),(1,3634.7,-5290.7),(1,3464.8,-5289.6)]}
GIVERS={DA:(1,1914.8,-4124)}
