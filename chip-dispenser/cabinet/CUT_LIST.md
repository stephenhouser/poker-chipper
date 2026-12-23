# Cabinet cut list

Finished sizes. The millimeters come from the design, and the DXF files use them too. The inches are rounded to the nearest 1/32.

| Part | Qty | Material | mm | Inches | DXF |
|---|---|---|---|---|---|
| Base | 1 | 3/4 walnut plywood | 633.4 x 240.5 | 24-15/16 x 9-15/32 | `base_underside`, `base_top` |
| Left side | 1 | 3/4 walnut plywood | 368.7 x 167.4 | 14-1/2 x 6-19/32 | `side_left_outside`, `side_left_inside` |
| Right side | 1 | 3/4 walnut plywood | 368.7 x 167.4 | 14-1/2 x 6-19/32 | `side_right_outside` |
| Divider | 1 | 3/4 walnut plywood | 360.0 x 167.4 | 14-3/16 x 6-19/32 | `divider_left_face` |
| Back | 1 | 1/2 birch plywood | 633.4 x 368.7 | 24-15/16 x 14-1/2 | `back_outside` |
| Control panel | 1 | 6 mm birch plywood | 363.7 x 114.3 | 14-5/16 x 4-1/2 | `control_panel_blank` |
| Electronics cover | 1 | 6 mm birch plywood | 114.0 x 96.5 | 4-1/2 x 3-13/16 | `electronics_cover` |
| Window | 1 | 1/4 clear cast acrylic | 479.4 x 269.9 | 18-7/8 x 10-5/8 | `window` |
| Lid | 1 | 1/4 clear cast acrylic | 594.5 x 101.6 | 23-13/32 x 4 | `lid` |
| Side pane | 2 | 1/4 clear cast acrylic | 332.8 x 126.9 | 13-3/32 x 5 | `side_pane_cut_2` |
| Tube brace | 1 | 1x3 poplar | 462.0 x 63.5 x 19 | 18-3/16 x 2-1/2 x 3/4 | `tube_brace` |
| Brace block | 2 | poplar, 12.7 mm thick | 63.5 x 12 | 2-1/2 x 15/32 | `brace_block_cut_2` |
| Panel cleat | 2 | poplar | 352 x 19 x 12.7 | 13-7/8 x 3/4 x 1/2 | none, plain stick |
| Lid rest, left | 1 | poplar | 65 x 19 x 9.5 | 2-9/16 x 3/4 x 3/8 | none, plain stick |
| Cover rest | 2 | poplar | 76 x 19 x 9.5 | 3 x 3/4 x 3/8 | none, plain stick |
| Drilling template | 1 | 6 mm scrap | 236 x 208 | 9-5/16 x 8-3/16 | `drilling_template` |

**To buy:** one 2 x 4 ft sheet of 3/4 plywood, one 2 x 4 ft sheet of 1/2 plywood, a 1 x 2 ft piece of 6 mm plywood, one 24 x 48 in sheet of 1/4 cast acrylic, and 4 ft of 1x3 poplar.

## Reading the DXF files

- Units are mm. The lower left corner of each part is at 0,0.
- Each file shows the part as you see it with that face up. Nothing needs mirroring.
- The layer name gives the operation and depth, such as `POCKET_6.35mm_deep`. The lines are finished edges, so set the tool offset in your CAM program.
- `ALREADY_CUT` in `side_left_inside` is only for lining up the panel after you turn it over.
- Every inside corner in the plywood and acrylic suits a 1/4 in bit. The brace block has square ones: saw it, or let the bit leave them round and check the fit.
- The grooves run out past the top edge on purpose.

## Watch for

- **Measure your materials first.** The design assumes 18.26 mm (23/32) and 11.9 mm (15/32) plywood, and 5.9 mm acrylic. The base has to be 18 to 19 mm for its M3 x 25 screws. Cut a test groove in scrap for the window.
- **Side panes:** pilots go no deeper than 9.5 mm (3/8) below the pocket floor. Only about 2.4 mm of wood is left behind them.
- **Base:** `base_underside` has all the countersinks. If your CNC can't take a 25 in board, use the drilling template from the top face instead: `base_top` shows its two dowel holes. The template places 44 of the 52 small holes. Mark the other eight, at the right rear, from the board cradle and power tray.
- **Too long for a 16 x 16 in bed:** base, back, window, lid and tube brace. They are straight cuts for a table saw.
- **Electronics cover:** set its two rests lower than the divider's top by the real thickness of your 6 mm plywood, so the clear lid lies flat.
- Use cast acrylic, not extruded. Leave the film on while cutting, and smooth every edge.

The assembly steps are in Build it on the design page.
