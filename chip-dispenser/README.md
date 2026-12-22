# Chip Dispenser

Eight-column poker chip dispenser for 39 x 3.25 mm chips, with an infrared chip sensor in every column.

This folder always holds the current version. Older versions are in git.

**Live design:** https://claude.ai/artifact/FL11Xjt4yWV81ENhaLYCUu
The live design is the master copy. These files are exports and do not update by themselves. This export matches "v3: chip sensors" in its Version history, from 2026-12-22.

## The design

- 456 mm wide, 281 mm deep, about 370 mm tall. About 2.2 kg of PETG plus supports.
- Columns: one 25c, four $1, two $5, one $20. 85 chips per tube, enough for 20 buy-ins.
- Buy-ins: $20 is 4 x 25c, 14 x $1 and 1 x $5. $40 is the same with 5 x $5.
- Columns 1-7 use the Waveshare ST3215-HS (12 V serial bus).
- Column 8 ($20) uses the small 9 g test servo (5 V, PWM). Never connect it to 12 V. Start with 10 chips, stop at 40.
- Crank pins are 4 x 10 mm steel dowels.
- Brace the tubes with a rail in the case, using the clip near the top of each tube.

## Chip sensors

Per column: one 3 mm infrared LED (940 nm) with a 220 ohm resistor from 5 V, and one 3 mm receiver (940 nm) with a pull-up to **3.3 V, never 5 V**: 10 k for a phototransistor, 100 k for a photodiode. An 8-channel analog multiplexer board reads all eight on one analog pin. It has no mount of its own, so tie it down in the bay.

| Situation | Beam (worked out from the shapes, not tested) |
|---|---|
| At rest | Clear |
| Chip coming out | Blocked about 12 mm into the push, clear at about 30 mm |
| Empty tube | Blocked only at about 40 mm, by the pusher |
| Chip stuck in the exit | Still blocked at rest |

Room light and dust could upset the readings. Test one column first.

## Folders

- `cad`: STEP file of all the printed parts in place. `cad/source` has the design's own text files, for git to compare and as a backup. It leaves out the generated `.mesh.txt` files.
- `print/test-column-pla`: the $20 column. `test_column_PLA.3mf` has everything, with the one-piece tube. The housing, tube holder and tube are also there as single files.
- `print/all-columns-petg`: ten plates, and STLs named with how many to print.
- `firmware`: the PlatformIO project for the Heltec board. It drives PWM servos only so far. It has no ST3215-HS or chip sensor support yet.
- `pcb`: for the KiCad project, once there is one. Put the Gerbers for boards you order in `pcb/fab`.

The plates have supports on where needed. The STLs carry no settings: the housing and the ST3215-HS crank arm need supports.

## If you printed v2

That was `Poker Chipper v2` in the first commit. Only the servo housing and tube holder changed since, and they go together. Everything else still fits. The v2 housing has no opening at the back for the servo cables.

## Before using it

- Nothing has been printed or tested for real yet. Print and test one column before the other seven.
- Never run a column without its front guard. It is meant to keep fingers off the pusher.
- Set the ST3215-HS torque limit and angle limits before the first move, and keep it in servo mode. The crank only has room for a half turn.
- Have someone qualified check the design before regular use.

## Picking this up later

Give Claude the link above and say which version to start from. Note test results here:

