# Poker Chipper v2

Eight-column poker chip dispenser for 39 x 3.25 mm chips. Snapshot from 2026-12-22.

**Live design:** https://claude.ai/artifact/FL11Xjt4yWV81ENhaLYCUu
The live design is the master copy, and moves on to v3 after this. These files are exports and do not update by themselves.

## Where it stands

- Short version with the shallow front tray. In Version history it is "v2: short, shallow tray".
- Size: 456 mm wide, 281 mm deep, about 370 mm tall. About 2.1 kg of PETG plus supports.
- Columns: one 25c, four $1, two $5, one $20. 85 chips per tube, enough for 20 buy-ins of 4 x 25c, 14 x $1 and 5 x $5.
- Columns 1-7 use the Waveshare ST3215-HS (12 V serial bus).
- Column 8 ($20) uses the small 9 g test servo (5 V, PWM). Never connect it to 12 V. Start with 10 chips, stop at 40.
- No chip sensors. Those start in v3, which changes the housing and tube holder.
- Buy-ins: $20 is 4 x 25c, 14 x $1 and 1 x $5. $40 is the same with 5 x $5.
- Crank pins are 4 x 10 mm steel dowels.
- The tubes are meant to be braced by a rail in the case, using the clip near the top of each tube.
- To bring back the tall base and center funnel, set "0 is the short version, 1 adds the tall base and center collector" to 1.

## Folders

- `CAD`: STEP file of all the printed parts in place, for FreeCAD.
- `Print test column PLA`: the $20 column, to print first. `column_20_open_front_PLA.3mf` has everything.
- `Print all 8 columns PETG`: ten plates, and STLs named with how many to print.
- `Design snapshot`: the design's own source files, as a backup.

## Before using it

- Nothing has been printed or tested for real yet. Print and test one column before the other seven.
- Never run a column without its front guard. It is meant to keep fingers off the pusher.
- Set the ST3215-HS torque limit and angle limits before the first move, and keep it in servo mode. The crank only has room for a half turn.
- Have someone qualified check the design before regular use.

## Picking this up later

Give Claude the link above and say which version to start from. Note test results here:

