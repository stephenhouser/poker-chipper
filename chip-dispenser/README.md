# Chip Dispenser, v4

Eight-column poker chip dispenser for 39 x 3.25 mm chips, with an infrared chip sensor in every column and a wood and acrylic cabinet in the style of a small vending machine.

This folder always holds the current version. Older versions are in git.

**Rebuilding it?** Start with the [design spec](spec/README.md). It covers each part in its own file, with every size, fastener, setting and reason, and doesn't need the 3D files.

**Live design:** https://claude.ai/artifact/FL11Xjt4yWV81ENhaLYCUu
The live design is the master copy. These files are exports and do not update by themselves. This export matches "v4: cabinet and chip cradle" in its Version history, from 2026-12-22.

## The design

- Cabinet: 24.9 in wide, 9.5 in deep and 15.5 in tall with its feet. About 2.0 kg of PETG plus supports for the printed parts.
- The printed parts screw straight to the wood base. The window leans back 10 degrees with the tubes, the clear lid lifts off for filling, and the tray sticks out in front.
- The electronics sit behind the control panel, which is blank for now. A loose wood cover closes the top of that compartment, under the clear lid.
- Columns: one 25c, four $1, two $5, one $20. 85 chips per tube, enough for 20 buy-ins.
- Buy-ins: $20 is 4 x 25c, 14 x $1 and 1 x $5. $40 is the same with 5 x $5.
- Columns 1-7 use the Waveshare ST3215-HS (12 V serial bus).
- Column 8 ($20) uses the small 9 g test servo (5 V, PWM). Never connect it to 12 V. Start with 10 chips, stop at 40.
- The pusher is flat on both sides, for cutting from 3/32 in acetal later. Its front edge is hollowed to a 40 mm circle, which keeps the chip centered.
- Crank pins are 4 x 10 mm steel dowels.
- A 1x3 across the back of the cabinet braces all eight tubes by their clips.
- 52 M3 x 25 countersunk screws hold the printed parts, from under the base.

## Chip sensors

Per column: one 3 mm infrared LED (940 nm) with a 220 ohm resistor from 5 V, and one 3 mm receiver (940 nm) with a pull-up to **3.3 V, never 5 V**: 10 k for a phototransistor, 100 k for a photodiode. An 8-channel analog multiplexer board reads all eight on one analog pin. It has no mount of its own, so tape it down in front of the board cradle.

| Situation | Beam (worked out from the shapes, not tested) |
|---|---|
| At rest | Clear |
| Chip coming out | Blocked about 12 mm into the push, clear at about 30 mm |
| Empty tube | Blocked only at about 40 mm, by the pusher |
| Chip stuck in the exit | Still blocked at rest |

Room light and dust could upset the readings, more so with clear sides and a clear lid. Test one column first.

## Folders

- `spec`: the v4 design spec. [Requirements](spec/01-requirements.md), [column](spec/02-dispenser-column.md), [tubes](spec/03-tubes-and-clips.md), [tray](spec/04-chip-tray.md), [cabinet](spec/05-cabinet.md), [electronics](spec/06-electronics.md), [firmware](spec/07-firmware.md), [assembly](spec/08-assembly.md), [tests and open issues](spec/09-tests-and-open-issues.md), [history and options](spec/10-history-and-options.md).
- `cad`: two STEP files. `dispenser_printed_parts.step` has the printed parts in place, and `dispenser_with_cabinet.step` adds the wood and acrylic. `cad/source` has the design's own text files, for git to compare and as a backup. It leaves out the generated `.mesh.txt` files.
- `cabinet`: a DXF for each wood and acrylic part, the drilling template for the base, and `CUT_LIST.md`.
- `print/test-column-pla`: the $20 column. `test_column_PLA.3mf` has everything, with the one-piece tube. The housing, tube holder and tube are also there as single files.
- `print/all-columns-petg`: eight plates, and STLs named with how many to print. Plates 3 and 4 held the old electronics bay and are gone, so the numbers skip them.
- `firmware`: the PlatformIO project for the Heltec board. It drives PWM servos only so far. It has no ST3215-HS or chip sensor support yet.
- `pcb`: for the KiCad project, once there is one. Put the Gerbers for boards you order in `pcb/fab`.

The plates have supports on where needed. The STLs carry no settings: the housing and the ST3215-HS crank arm need supports.

## If you printed v2

That was `Poker Chipper v2` in the first commit. The servo housing and tube holder changed since, and they go together. The pusher has a new hollow front edge, but the old one still fits. The electronics bay is no longer used. Everything else still fits. The v2 housing has no opening at the back for the servo cables.

## Before using it

- Nothing has been printed or tested for real yet. Print and test one column before the other seven.
- **The cabinet can tip backward.** By weight alone it goes past about 24 degrees. An estimated push of about 5 lb at the very top could start it when empty. Stand it against a wall or screw it to the table. Lift it by the base, never by the tray or tubes.
- The cabinet has not been stress tested.
- Never run a column without its front guard. It is meant to keep fingers off the pusher.
- Set the ST3215-HS torque limit and angle limits before the first move, and keep it in servo mode. The crank only has room for a half turn.
- Have someone qualified check the design before regular use.

## Picking this up later

Give Claude the link above and say which version to start from. Note test results here:

