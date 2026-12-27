-- Children of the Sun (mod-children-of-the-sun) 2.0.0 - writes its rows again at the next start of the server
-- Run it on the world database after an update of mod-individual-progression, whose SQL can put some of them back.
-- Characters and finished quests are not touched.

DELETE FROM `updates` WHERE `name` LIKE 'zz\_children\_of\_the\_sun\_%';
