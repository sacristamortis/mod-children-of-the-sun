"""Makes the module's SQL out of the quest lists, the texts and the places: make.py works out the rows, this file writes them down.

    python3 source/build_sql.py            writes data/sql/db-world/, tools/uninstall-world.sql and src/cots_experience.h
    python3 source/build_sql.py --stock 'mariadb -S /tmp/db.sock world'
                                           reads the rows of the original game that the module changes from an unchanged world, for the uninstaller

The SQL can run any number of times: it empties the module's own numbers and writes them anew, and gives rows of the original game whole values."""
import json,re,shlex,subprocess,sys,collections
from pathlib import Path
H=Path(__file__).resolve().parent;R=H.parent;sys.dont_write_bytecode=True;sys.path.insert(0,str(H))
CORE='1.0.0'
argv,sys.argv=sys.argv,[str(H/'make.py')];import make;sys.argv=argv
rows=json.loads((H/'out/rows.json').read_text());C=json.loads((H/'out/checks.json').read_text());S=json.loads((H/'out/schema.json').read_text())
experience={r['after']['entry']:r['after']['xpValue'] for r in rows if r['table']=='custom_quest_xp'}
# the core (mod-cornerstone 1.1.0) writes the looks of objects, 9660 to 9683. Experience is given by the module itself, because Individual Progression rebuilds its table
rows=[r for r in rows if r['table']!='custom_quest_xp' and r['table']!='gameobjectdisplayinfo_dbc']
v=lambda x:'NULL' if x is None else "'"+str(x).replace('\\','\\\\').replace("'","''").replace('\n','\\n')+"'"
where=lambda k:' AND '.join(f'`{c}`={v(x)}' for c,x in k.items())
borrowed=[i['entry'] for i in C['items']]
soft=[c for c in C['changes'] if c.get('soft')];hard=[c for c in C['changes'] if not c.get('soft')]
# ---- the original rows, once read from an unchanged world
F=H/'stock-rows.json'
if '--stock' in argv:
    cmd=shlex.split(argv[argv.index('--stock')+1]);st={}
    def q(s):
        r=subprocess.run(cmd+['-N','-B','--raw','--default-character-set=utf8mb4'],input=s,capture_output=True,text=True);assert not r.returncode,r.stderr;return r.stdout
    def row(t,k):
        cs=[c[0] for c in S[t]['columns']]
        o=q('SELECT '+",'|',".join(f"IF(`{c}` IS NULL,'N',HEX(CAST(`{c}` AS CHAR CHARACTER SET utf8mb4)))" for c in cs)+f' FROM `{t}` WHERE {where(k)};').strip('\n')
        if not o:return None
        return {c:None if x=='N' else bytes.fromhex(x).decode() for c,x in zip(cs,o.replace('\t','').split('|'))}
    st={'item_template':{e:row('item_template',{'entry':e}) for e in borrowed}}
    for c in hard:
        st.setdefault(c['table'],{})[json.dumps(c['key'])]=row(c['table'],c['key'])
        if 'like' in c:st[c['table']][json.dumps(c['like'])]=row(c['table'],c['like'])
    F.write_text(json.dumps(st,indent=0,ensure_ascii=False))
stock=json.loads(F.read_text());old=lambda c:stock[c['table']][json.dumps(c['key'])]
head=lambda what:f'-- Children of the Sun (mod-children-of-the-sun) - {what}\n'
def insert(t,rs,how='INSERT INTO',many=100):
    out=[];cs=list(rs[0]);assert all(list(r)==cs for r in rs),t
    for i in range(0,len(rs),many):out.append(f'{how} `{t}` ('+','.join(f'`{c}`' for c in cs)+') VALUES\n'+',\n'.join('('+','.join(v(r[c]) for c in cs)+')' for r in rs[i:i+many])+';')
    return out
Q='BETWEEN 121001 AND 121199';P='BETWEEN 9700000 AND 9709999'
own=['-- The module\'s own numbers, emptied before they are written again',f'DELETE FROM `creature_addon` WHERE `guid` {P};',f'DELETE FROM `creature` WHERE `guid` {P};',f'DELETE FROM `gameobject` WHERE `guid` {P};',f'DELETE FROM `gameobject_template` WHERE `entry` {P};',
 f'DELETE FROM `gameobject_loot_template` WHERE `Entry` {P};',f'DELETE FROM `creature_template_model` WHERE `CreatureID` {P};',f'DELETE FROM `creature_equip_template` WHERE `CreatureID` {P};',f'DELETE FROM `creature_template` WHERE `entry` {P};',
 'DELETE FROM `waypoint_data` WHERE `id` BETWEEN 97000000 AND 97099999;',
 f'DELETE FROM `npc_text` WHERE `ID` {P};',f'DELETE FROM `gossip_menu` WHERE `MenuID` {P};',
 *[f'DELETE FROM `{t}` WHERE `{c}` {Q};' for t,c in (('creature_queststarter','quest'),('creature_questender','quest'),('quest_poi_points','QuestID'),('quest_poi','QuestID'),('quest_details','ID'),('quest_offer_reward','ID'),('quest_request_items','ID'),('quest_template_addon','ID'),('quest_template','ID'))],
 f'DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=19 AND `SourceEntry` {Q};',
 "DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=19 AND `SourceEntry`=7461 AND `Comment` LIKE 'Children of the Sun%';",
 '-- Drops of the borrowed items: nothing in the original game drops them',f'DELETE FROM `creature_loot_template` WHERE `Item` IN ({",".join(borrowed)});',
 '-- Versions before the release wrote into this table of mod-individual-progression',"SET @t=(SELECT COUNT(*) FROM information_schema.TABLES WHERE TABLE_SCHEMA=DATABASE() AND TABLE_NAME='custom_quest_xp');",f"SET @s=IF(@t,'DELETE FROM `custom_quest_xp` WHERE `entry` {Q}','DO 0');",'PREPARE s FROM @s;','EXECUTE s;','DEALLOCATE PREPARE s;']
o=[head('quests, people, objects')+'-- Applied by the AzerothCore database updater. Made by source/build_sql.py: change the lists and texts there, not this file.\n','START TRANSACTION;',*own,'']
by=collections.OrderedDict()
for r in rows:by.setdefault(r['table'],[]).append(r['after'])
for t,rs in by.items():
    tables={'creature_template':P,'gameobject_template':P}
    o+=insert(t,rs)+['']
o.append('-- Unused items of the original game, borrowed for the quests')
for i in C['items']:
    x=stock['item_template'][i['entry']];d={c:b for c,b in i['after'].items() if x[c]!=b}
    o.append(f"UPDATE `item_template` SET {', '.join(f'`{c}`={v(b)}' for c,b in d.items())} WHERE `entry`={i['entry']};")
o.append('\n-- Rows of the original game that the module changes. docs/changed-rows.md explains them');undo=[];doc=[]
for c in hard:
    t,k,was=c['table'],c['key'],old(c)
    if c.get('delete'):
        o.append(f"DELETE FROM `{t}` WHERE {where(k)} AND `id`={v(c['expect']['id'])};");undo+=insert(t,[was],'INSERT IGNORE INTO');doc.append((t,k,'removed'));continue
    if was is None:
        full=c.get('row') or {**stock[t][json.dumps(c['like'])],**k,**c['set']};full={x[0]:full.get(x[0]) for x in S[t]['columns'] if x[0] in full}
        o+=insert(t,[full],'REPLACE INTO');undo.append(f'DELETE FROM `{t}` WHERE {where(k)};');doc.append((t,k,'new row'));continue
    a={**c.get('set',{}),**{x:was[x]+y for x,y in c.get('append',{}).items()}}
    for x,y in c['expect'].items():
        try:same=was[x]==y or abs(float(was[x])-float(y))<.01
        except (TypeError,ValueError):same=False
        assert same,(t,k,x,was[x],y)
    o.append(f"UPDATE `{t}` SET {', '.join(f'`{x}`={v(y)}' for x,y in a.items())} WHERE {where(k)};");undo.append(f"UPDATE `{t}` SET {', '.join(f'`{x}`={v(was[x])}' for x in a)} WHERE {where(k)};");doc.append((t,k,', '.join(a)))
o.append("\n-- Gestures in the quest windows of the original game's blood elves. A window that another mod has changed is left alone")
rs=[c['row'] for c in soft if c.get('row')];o+=insert('quest_details',rs,'INSERT IGNORE INTO')
for r in rs:undo.append(f"DELETE FROM `quest_details` WHERE {' AND '.join(f'`{c}`={v(x)}' for c,x in r.items() if x is not None)};")
for c in soft:
    if c.get('row'):continue
    o.append(f"UPDATE `{c['table']}` SET {', '.join(f'`{x}`={v(y)}' for x,y in c['set'].items())} WHERE {where(c['key'])} AND {where(c['expect'])};")
    undo.append(f"UPDATE `{c['table']}` SET {', '.join(f'`{x}`={v(c['expect'][x])}' for x in c['set'])} WHERE {where(c['key'])} AND {where(c['set'])};")
o+=['','COMMIT;','']
(R/'data/sql/db-world/zz_children_of_the_sun_00_world.sql').write_text('\n'.join(o))
u=[head('takes the module out of the world database')+"""-- Run it on the world database with the server stopped, after the module's folder is gone and the server is built again.
-- mod-cornerstone and every other mod stay as they are. What characters have done stays too, for a later installation.
""",'START TRANSACTION;',*own,'','-- The borrowed items, as they were']
for i in C['items']:
    x=stock['item_template'][i['entry']];u.append(f"UPDATE `item_template` SET {', '.join(f'`{c}`={v(x[c])}' for c,b in i['after'].items() if x[c]!=b)} WHERE `entry`={i['entry']};")
u+=['','-- The rows of the original game, as they were',*undo,'',"DELETE FROM `updates` WHERE `name` LIKE 'zz\\_children\\_of\\_the\\_sun\\_%';",'COMMIT;','']
(R/'tools/uninstall-world.sql').write_text('\n'.join(u))
(R/'tools/reapply.sql').write_text(head('writes its rows again at the next start of the server')+"""-- Run it on the world database after an update of mod-individual-progression, whose SQL can put some of them back.
-- Characters and finished quests are not touched.

DELETE FROM `updates` WHERE `name` LIKE 'zz\\_children\\_of\\_the\\_sun\\_%';
""")
(R/'docs/changed-rows.md').write_text('# Rows of the original game that this module changes\n\nEverything else it writes lies inside its own numbers (`docs/numbers.md`). `tools/uninstall-world.sql` puts all of this back.\n\n| Table | Row | What |\n|---|---|---|\n'+''.join(f"| `{t}` | {' '.join(str(x) for x in k.values())} | {w} |\n" for t,k,w in doc)+'| `conditions` | 7461 (two new rows) | The Madness Within opens for the Horde after Enough for Everyone (121181), for the Alliance as before |\n'+f'''| `item_template` | {", ".join(borrowed)} | unused items, borrowed: name, use and values |
| `quest_details`, `quest_offer_reward`, `quest_request_items` | {len(soft)} rows of blood elf quest givers | gestures only, and only where nobody else has changed the row |
''')
(R/'src/cots_experience.h').write_text('// Made by source/build_sql.py: the experience of every quest, in the values of the original game.\n#pragma once\n#include "Define.h"\nnamespace Cots { struct Experience { uint32 quest, value; }; constexpr Experience Values[] = {\n'+'\n'.join('    '+' '.join(f'{{ {a}, {b} }},' for a,b in list(sorted(experience.items()))[i:i+8]) for i in range(0,len(experience),8))+'\n}; }\n')
print(len(o),'lines of SQL,',len(experience),'values of experience,',len(undo),'rows to put back')

# ---- the objects of the memory, for the server's code
ob=[t for t in json.loads((H/'objects.json').read_text())['things'] if t['where']=='memory'];f=lambda x:(lambda s:s if '.' in s or 'e' in s else s+'.0')(repr(float(x)))+'f'
(R/'src/cots_memory_objects.h').write_text("// Made by source/build_sql.py from source/objects.json: the author's objects in Eldarath, for as long as the memory lasts\n#ifndef COTS_MEMORY_OBJECTS_H\n#define COTS_MEMORY_OBJECTS_H\n#include \"Define.h\"\nnamespace Cots\n{\nstruct Piece { uint32 entry; float x, y, z, o, q[4]; };\nconstexpr Piece TheCity[] = {\n"
 +''.join(f"    {{ {t['entry']}, {f(t['x'])}, {f(t['y'])}, {f(t['z'])}, {f(t['o'])}, {{ {', '.join(f(q) for q in t['q'])} }} }},      // {t['model']}\n" for t in ob)+'};\n}\n#endif\n')
