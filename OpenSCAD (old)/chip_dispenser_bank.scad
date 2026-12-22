// Poker chip dispenser bank - N columns, each with its own slider ejector
// Ceramic chips: 39 mm x 3.25 mm
//
// Coordinates: X across the bank, Y = chip exit direction (front), Z up.
// Base top surface is Z = 0. Column i is centered at X = i * PITCH.
//
// Each column: a tube holds the stack; a 2.7 mm slider (thinner than one
// chip) is driven by a servo crank, pushes only the bottom chip forward
// through a 4.4 mm gate (taller than one chip, shorter than two). On the
// return stroke the next chip drops onto the floor.
//
//
// Open in OpenSCAD and use Window > Customizer to change parameters.
// Pick a part in "What to render", press F6, then File > Export > STL.
//
// Print list for a 5-column bank:
//   5 x Chamber block   - PETG, print as modeled (gate side on the bed), no supports
//   5 x Base segment    - PETG or PLA (or cut one piece from 6 mm plywood/aluminum)
//   5 x Slider          - PETG, flat; check it measures SLIDER_T after printing
//   5 x Link            - PETG
//   5 x Tube            - stand-in until the 1-3/4" OD x 1/16" wall acrylic tube arrives
// Hardware per column: MG90S servo, 3 mm IR LED + IR phototransistor,
//   4 x M3 bolts chamber-to-base, 2 x M3 bolts to the neighboring chamber.

/* [What to render] */
// Which part to show. Assembly is for viewing only, not printing.
PART = "assembly"; // [assembly:Assembly (view only), chamber:Chamber block - print 1 per column, base:Base segment - print 1 per column, slider:Slider - print 1 per column, link:Link rod - print 1 per column, tube:Tube - print 1 per column (or use acrylic), servo:MG90S servo - reference model only, do not print]
// Assembly view: which column to show mid-dispense (-1 = none)
PREVIEW_COLUMN = 2; // [-1:1:9]
// Assembly view: how far that column's slider is pushed (0 = rest, 1 = full stroke)
PREVIEW_STROKE = 1.0; // [0:0.05:1]

/* [Chips] */
// Chip diameter (mm). Measure several of yours.
CHIP_D = 39.0; // [35:0.1:45]
// Chip thickness (mm). Most critical number: gate and slider derive from it.
CHIP_T = 3.25; // [2.5:0.05:4.5]

/* [Bank] */
// Number of columns (one per denomination, plus spares)
N_COLUMNS = 5; // [1:1:10]
// Column spacing = width of each module (mm). Below ~52 the crank arms of neighbors get tight.
PITCH = 52; // [48:1:70]

/* [Chamber block] */
// Chip bore through chamber and tube (mm). Chip diameter + about 1.5.
BORE = 40.5; // [36:0.1:48]
// Front and rear wall thickness at the bore (mm). Keeps material around the tube socket.
WALL = 8.0; // [4:0.5:15]
// Height of the chamber block (mm)
CHAMBER_H = 14; // [10:1:25]
// Front exit gate height (mm). Must be more than 1 chip and less than 2. Lower it if 2 chips come out; raise it if chips catch.
GATE_H = 4.4; // [3.5:0.1:6]
// Rear slot height for the slider (mm). Must be less than one chip so chips can't escape backward.
REAR_SLOT_H = 3.1; // [2.5:0.05:3.5]
// How deep the tube plugs into the chamber (mm)
SOCKET_DEPTH = 8; // [4:1:15]
// Tube outside diameter (mm). 44.45 = 1-3/4" acrylic. The printed stand-in tube uses the same OD so both fit the socket.
TUBE_OD = 44.45; // [42:0.05:50]
// Acrylic tube inside diameter (mm). 41.28 = 1-3/4" OD x 1/16" wall. (1/8" wall = 38.1 ID, too small for chips.)
TUBE_ID = 41.28; // [39.5:0.05:46]
// Extra clearance in the tube socket (mm). Increase if the tube is too tight.
SOCKET_CLR = 0.4; // [0:0.05:1]
// Hole for the 3 mm IR emitter (top) and receiver (base) that count each exiting chip (mm)
BEAM_HOLE_D = 3.2; // [2.5:0.1:5.5]

/* [Slider] */
// Slider thickness (mm). Must be less than one chip, about 80-85% of CHIP_T.
SLIDER_T = 2.7; // [2:0.05:3.5]
// Slider width (mm)
SLIDER_W = 28; // [20:1:36]
// Slider travel (mm) = 2 x servo crank radius. Must push the chip past the front wall.
STROKE = 52; // [40:1:70]
// Clearance between slider and its rails/slot (mm)
SLIDER_CLR = 0.3; // [0.1:0.05:0.8]
// Diameter of the pin the link rides on (mm)
PIN_D = 4.0; // [3:0.1:6]
// Pin height above the slider (mm)
PIN_H = 6.0; // [3:0.5:10]
// Pin distance from the slider's rear end (mm)
PIN_FROM_REAR = 6; // [4:0.5:15]

/* [Base] */
// Base plate thickness (mm)
BASE_T = 5; // [3:0.5:12]
// Exit ramp angle below horizontal (deg). Starts at the chamber's front face; chips tip and slide off into the tray.
EXIT_ANGLE = 38; // [20:1:60]
// Width of each slider rail (mm)
RAIL_W = 5; // [3:0.5:10]
// Rail lip overhang that holds the slider down (mm)
RAIL_LIP = 2; // [1:0.5:4]
// Rail length behind the chamber (mm)
RAIL_LEN = 40; // [20:1:80]

/* [Servo (MG90S / SG90 class)] */
// Defaults measured from "MG90s Dimension Reference (Measured)" by Victor Cheung on GrabCAD (Parts/MG90_Rebuild.step)
// Servo body length (mm)
SERVO_L = 22.8; // [20:0.1:42]
// Servo body width (mm)
SERVO_W = 12.5; // [10:0.1:22]
// Mounting tab span, end to end (mm)
SERVO_TAB_SPAN = 32.2; // [25:0.1:55]
// Mounting screw hole spacing, center to center (mm)
SERVO_HOLE_SP = 27.8; // [20:0.1:50]
// Height from case bottom to the top of the mounting tabs (mm)
SERVO_TAB_TOP = 21.5; // [10:0.1:40]
// Mounting tab thickness (mm)
SERVO_TAB_T = 2.8; // [1:0.1:5]
// Case height, bottom to top of case (mm), not counting the gear boss
SERVO_CASE_H = 22.5; // [15:0.1:45]
// Gear boss on top of the case: diameter and height (mm)
SERVO_BOSS_D = 11.6; // [6:0.1:20]
SERVO_BOSS_H = 5.0; // [1:0.1:10]
// Output shaft: diameter and height above the boss (mm)
SERVO_SHAFT_D = 5.0; // [3:0.1:8]
SERVO_SHAFT_H = 4.0; // [1:0.1:8]
// Shaft center distance from the body end (mm)
SERVO_SHAFT_OFF = 5.75; // [4:0.1:12]
// Link rod length, hole center to hole center (mm). Longer = smoother push.
LINK_L = 50; // [30:1:90]

/* [Tube] */
// Tube height (mm). 3.25 mm per chip: 300 mm holds about 90 chips.
TUBE_H = 300; // [60:5:400]
// Width of the viewing slot down the front of the tube (mm)
SLOT_W = 8; // [0:1:20]

/* [Hidden] */
$fn = 96;

// ---------- derived ----------
R       = BORE / 2;
Y_FRONT = R + WALL;              // outer face of front wall
Y_REAR  = -(R + WALL);           // outer face of rear wall
SL_REST_FRONT = -(R + 0.25);     // slider tip at rest, just inside rear wall
SL_EXT_FRONT  = SL_REST_FRONT + STROKE;
SLIDER_L = SL_EXT_FRONT - (Y_REAR - 15);   // keeps 15 mm in the rails when extended
PIN_REST = SL_REST_FRONT - SLIDER_L + PIN_FROM_REAR;
CRANK_R  = STROKE / 2;
SERVO_Y  = PIN_REST + CRANK_R - LINK_L;    // servo shaft position (crank at 180 deg = rest)
BASE_REAR = SERVO_Y - SERVO_SHAFT_OFF - 10;
BASE_FRONT = Y_FRONT + BASE_T / tan(EXIT_ANGLE);

assert(GATE_H > CHIP_T && GATE_H < 2 * CHIP_T, "gate must pass 1 chip only");
assert(SLIDER_T < CHIP_T, "slider must be thinner than a chip");
assert(REAR_SLOT_H < CHIP_T, "rear slot must not pass a chip");
assert(SL_EXT_FRONT - 1.0 > Y_FRONT, "stroke too short: chip would not clear the front wall");
assert(Y_FRONT - (TUBE_OD + SOCKET_CLR)/2 >= 3, "front wall too thin around tube socket");
assert(TUBE_OD - BORE >= 3, "printed stand-in tube wall would be under 1.5 mm");
echo(str("Slider length ", SLIDER_L, " mm; chip rear edge at full stroke y=",
         SL_EXT_FRONT, " vs front wall face y=", Y_FRONT));
echo(str("Base depth ", BASE_FRONT - BASE_REAR, " mm; bank width ", N_COLUMNS * PITCH, " mm"));

// ---------- parts ----------
module chamber() {
    difference() {
        translate([-PITCH/2, Y_REAR, 0]) cube([PITCH, Y_FRONT - Y_REAR, CHAMBER_H]);
        // chip bore
        translate([0, 0, -1]) cylinder(d = BORE, h = CHAMBER_H + 2);
        // lead-in chamfer from the acrylic tube ID down to the chamber bore
        translate([0, 0, CHAMBER_H - SOCKET_DEPTH - 1.5])
            cylinder(d1 = BORE, d2 = max(BORE, TUBE_ID) + 0.4, h = 1.51);
        // tube socket
        translate([0, 0, CHAMBER_H - SOCKET_DEPTH])
            cylinder(d = TUBE_OD + SOCKET_CLR, h = SOCKET_DEPTH + 1);
        // front gate
        translate([-BORE/2, 0, -1]) cube([BORE, Y_FRONT + 1, GATE_H + 1]);
        // rear slider slot
        translate([-(SLIDER_W + 2*SLIDER_CLR)/2, Y_REAR - 1, -1])
            cube([SLIDER_W + 2*SLIDER_CLR, R + WALL, REAR_SLOT_H + 1]);
        // IR emitter hole from top, over the gate
        translate([0, Y_FRONT - 2.5, GATE_H - 0.5]) cylinder(d = BEAM_HOLE_D, h = CHAMBER_H);
        // M3 bolts to base (4 corners)
        for (sx = [-1, 1], sy = [Y_REAR + 4, Y_FRONT - 4])
            translate([sx * (PITCH/2 - 3.5), sy, -1]) cylinder(d = 3.4, h = CHAMBER_H + 2);
        // alignment pin holes, 4 mm deep in each side: a 3 x 8 mm dowel pin lines up neighbouring chambers
        for (sx = [-1, 1], y = [Y_REAR + 2.5, Y_FRONT - 2.5])
            translate([sx * PITCH/2 - 4, y, GATE_H + 4.5]) rotate([0, 90, 0]) cylinder(d = 3.2, h = 8);
    }
}

module base_segment() {
    difference() {
        union() {
            translate([-PITCH/2, BASE_REAR, -BASE_T])
                cube([PITCH, BASE_FRONT - BASE_REAR, BASE_T]);
            // slider rails with lips
            for (s = [-1, 1])
                translate([s * (SLIDER_W/2 + SLIDER_CLR + RAIL_W/2) - RAIL_W/2, Y_REAR - RAIL_LEN, 0])
                    rail(s);
        }
        // exit ramp: drops away from the chamber's front face so chips tip and slide off
        translate([-PITCH, Y_FRONT, 0]) rotate([-EXIT_ANGLE, 0, 0])
            cube([2*PITCH, 40, 20]);
        // IR receiver hole from below
        translate([0, Y_FRONT - 2.5, -BASE_T - 1]) cylinder(d = BEAM_HOLE_D, h = BASE_T + 2);
        // servo cutout (body hangs below), shaft at SERVO_Y
        translate([-SERVO_W/2 - 0.3, SERVO_Y - SERVO_SHAFT_OFF - 0.3, -BASE_T - 1])
            cube([SERVO_W + 0.6, SERVO_L + 0.6, BASE_T + 2]);
        for (d = [-1, 1])
            translate([0, SERVO_Y - SERVO_SHAFT_OFF + SERVO_L/2 + d * SERVO_HOLE_SP/2, -BASE_T - 1])
                cylinder(d = 1.8, h = BASE_T + 2);   // M2 self-tapping screws from below
        // chamber bolts
        for (sx = [-1, 1], sy = [Y_REAR + 4, Y_FRONT - 4])
            translate([sx * (PITCH/2 - 3.5), sy, -BASE_T - 1]) cylinder(d = 3.4, h = BASE_T + 2);
        // rear hold-down bolts into the mounting plate
        for (sx = [-1, 1])
            translate([sx * 18, -80, -BASE_T - 1]) cylinder(d = 3.4, h = BASE_T + 2);
    }
}

module rail(s) {
    // s = -1 left rail, +1 right rail; lip points toward slider
    cube([RAIL_W, RAIL_LEN, SLIDER_T + SLIDER_CLR + 1.6]);
    translate([s < 0 ? RAIL_W : -RAIL_LIP, 0, SLIDER_T + SLIDER_CLR])
        cube([RAIL_LIP, RAIL_LEN, 1.6]);
}

module slider() {
    // tip has a shallow concave arc that cradles the chip edge
    difference() {
        translate([-SLIDER_W/2, -SLIDER_L, 0]) cube([SLIDER_W, SLIDER_L, SLIDER_T]);
        translate([0, (CHIP_D + 1)/2 - 1.0, -1]) cylinder(d = CHIP_D + 1, h = SLIDER_T + 2);
    }
    // pin for the link
    translate([0, -SLIDER_L + PIN_FROM_REAR, 0]) cylinder(d = PIN_D, h = SLIDER_T + PIN_H);
}

module link() {
    difference() {
        hull() {
            cylinder(d = 9, h = 3);
            translate([0, LINK_L, 0]) cylinder(d = 9, h = 3);
        }
        translate([0, 0, -1]) cylinder(d = PIN_D + 0.4, h = 5);       // slider pin
        translate([0, LINK_L, -1]) cylinder(d = 2.2, h = 5);          // servo horn screw
    }
}

module tube() {
    difference() {
        cylinder(d = TUBE_OD, h = TUBE_H);
        translate([0, 0, -1]) cylinder(d = BORE, h = TUBE_H + 2);
        translate([-SLOT_W/2, 0, 20]) cube([SLOT_W, TUBE_OD, TUBE_H - 30]);
    }
}

// MG90S reference model. Origin: shaft axis at the top face of the mounting
// tabs (the face that screws against the underside of the base). +Z = shaft
// direction, body extends toward +Y from the shaft.
module servo() {
    y0 = -SERVO_SHAFT_OFF;
    zb = -SERVO_TAB_TOP;                       // case bottom
    difference() {
        union() {
            translate([-SERVO_W/2, y0, zb]) cube([SERVO_W, SERVO_L, SERVO_CASE_H]);
            translate([-SERVO_W/2, y0 + SERVO_L/2 - SERVO_TAB_SPAN/2, -SERVO_TAB_T])
                cube([SERVO_W, SERVO_TAB_SPAN, SERVO_TAB_T]);
        }
        for (d = [-1, 1])
            translate([0, y0 + SERVO_L/2 + d * SERVO_HOLE_SP/2, -SERVO_TAB_T - 1])
                cylinder(d = 2.0, h = SERVO_TAB_T + 2);
    }
    zt = zb + SERVO_CASE_H;
    translate([0, 0, zt]) cylinder(d = SERVO_BOSS_D, h = SERVO_BOSS_H);
    translate([0, 0, zt + SERVO_BOSS_H]) cylinder(d = SERVO_SHAFT_D, h = SERVO_SHAFT_H);
    // cable exit stub
    translate([-1.5, y0 + SERVO_L, zb + 3]) cube([3, 3, 3]);
}

module chip(z) { translate([0, 0, z]) cylinder(d = CHIP_D, h = CHIP_T); }

// ---------- output ----------
CHIP_COLORS = ["DarkOrchid", "RoyalBlue", "OrangeRed", "ForestGreen", "Goldenrod"];

module column_assembly(i, frac) {
    // frac: 0 = slider at rest, 1 = full stroke
    translate([i * PITCH, 0, 0]) {
        color("SaddleBrown") base_segment();
        color("Gainsboro", 0.55) chamber();
        color("LightSkyBlue", 0.35) translate([0, 0, CHAMBER_H - SOCKET_DEPTH]) tube();
        color("DimGray") translate([0, SL_REST_FRONT + frac * STROKE, 0]) slider();
        color(CHIP_COLORS[i % len(CHIP_COLORS)]) {
            // bottom chip rides out with the slider; the rest drop onto the slider
            translate([0, frac * STROKE, 0]) chip(0);
            for (k = [1 : 12])
                chip(frac > 0 ? SLIDER_T + (k - 1) * CHIP_T : k * CHIP_T);
        }
        // servo body (hangs below base), crank and link
        cy = SERVO_Y - CRANK_R * cos(180 * frac);
        cx = CRANK_R * sin(180 * frac);
        py = PIN_REST + frac * STROKE;
        color("Black") translate([0, SERVO_Y, -BASE_T]) servo();
        color("White") translate([0, 0, SLIDER_T + 2]) {
            hull() { translate([0, SERVO_Y, 0]) cylinder(d = 7, h = 2);
                     translate([cx, cy, 0]) cylinder(d = 5, h = 2); }
            translate([0, 0, 2.2]) hull() { translate([cx, cy, 0]) cylinder(d = 9, h = 3);
                                             translate([0, py, 0]) cylinder(d = 9, h = 3); }
        }
    }
}

if (PART == "assembly") {
    for (i = [0 : N_COLUMNS - 1]) column_assembly(i, i == PREVIEW_COLUMN ? PREVIEW_STROKE : 0);
} else if (PART == "chamber") chamber();
else if (PART == "base") base_segment();
else if (PART == "slider") slider();
else if (PART == "link") link();
else if (PART == "tube") tube();
else if (PART == "servo") servo();
