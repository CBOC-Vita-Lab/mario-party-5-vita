/* WS1/WS2: override tables for the 16:9 (native) layout.  Edited by whoever fixes a scene; the generic rules live in widescreen.c.
 *
 * Generic rule (no row needed): a 2D element (sprite group, window, text block) whose 4:3 x-centre (0..576 logical px) is in the left third
 * (< 192) moves out to the left edge by PORT_WS_PAD (93.2 px), in the right third (> 384) to the right edge; the centre third stays; an element
 * that is >= 576 px wide (a plate / background) is stretched to fill the 16:9 width.  Settings > HUD: Centred switches the edge move off.
 *
 * Group rows (kGroup): { scene, group, path mask, anchor, x-range } - 'scene' is the module name from ovl_table.h ("instdll"), 'group' is the HUSPRGRPID
 * (-1 = every group of the scene), 'path' is PORT_WSP_SPRITE / PORT_WSP_TEXT / PORT_WSP_ALL, 'anchor' is a PORT_WSA_*, and [x0, x1) restricts the row to
 * groups whose 4:3 centre x is in that range (use -1e9 .. 1e9 for no restriction).  The first matching row wins.  Find a group id with MP5_WS_LOG=2
 * (logs every group the generic rule placed, once per change: scene, group id, 4:3 box, decision).
 *
 * Scene rows (kScene): flags per module (PORT_WSF_*).
 *
 * Both tables end with a { NULL } row.  Keep rows in scene order; one comment line per row saying what it fixes.  WS2 (minigames) adds its rows below WS1's. */
#include "port/test_env.h"
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include "port/ws_overrides.h"

typedef struct { const char* ovl; int group; int path; int anchor; float x0, x1; } WsGroupRow;
typedef struct { const char* ovl; unsigned flags; } WsSceneRow;

#define ANY_X -1.0e9f, 1.0e9f

static const WsGroupRow kGroup[] = {
    /* ---- WS1 (menus / 2D screens) ---- */
    /* boot logos: the plate is the logo sprite itself; keep its size and extend the plate colour out to the edges (stretching would distort the logo) */
    { "bootdll", -1, PORT_WSP_SPRITE, PORT_WSA_EXTEND, ANY_X },
    /* ---- WS2 (minigames) ---- */
    /* HUDWS m531 (idx 30): the power numbers stand over the two players, m509 (idx 8): the name plates of the intro stand in the four fields: 3D places, no edge */
    { "m531dll", -1, PORT_WSP_SPRITE, PORT_WSA_CENTRE, ANY_X },
    { "m509dll", -1, PORT_WSP_SPRITE, PORT_WSA_CENTRE, 100.0f, 470.0f },
    /* HUDWS m540 (idx 39): the question list: icons, cursor and marks (x 100..160) belong to five centred 368 px windows */
    { "m540dll", -1, PORT_WSP_ALL, PORT_WSA_CENTRE, 60.0f, 260.0f },
    /* ---- WS1 ---- */
    /* mgfree (Free Play): the name list is text windows with no frame of their own, two columns at x 150 and 416 and the counter at 470, all on one centred panel
     * (lbl_1_data_330 in mgfreeDll/decide.c): by the thirds rule they left the panel for the screen edges.  The centres are those of the window sprites (156, 422, 453). */
    { "mgfreedll", -1, PORT_WSP_ALL, PORT_WSA_CENTRE, 150.0f, 162.0f },
    { "mgfreedll", -1, PORT_WSP_ALL, PORT_WSA_CENTRE, 416.0f, 428.0f },
    { "mgfreedll", -1, PORT_WSP_ALL, PORT_WSA_CENTRE, 448.0f, 458.0f },
    { NULL, 0, 0, 0, 0, 0 }
};

static const WsSceneRow kScene[] = {
    /* ---- WS1 ---- */
    /* menus whose sprite panels are paired with 3D portraits / bubbles placed from the sprite's 4:3 position: keep their layout centred, plates still fill the width.
     * WS3 checked each one and kept it centred on purpose: instdll (ring of portraits around one 3D preview, a help bubble that follows the 3D guide star), resultdll /
     * partyresultdll / storyresultdll (one centred ranking panel; podiums and coin bags are 3D objects placed from 4:3 tables), mdpartydll / mdstorydll / mdminidll
     * (a grid of portraits around the guide star), systemdll (debug model viewer, no caller in the game).  fileseldll is edge-anchored: its three file panels move out and
     * filesel.c adds PortWsGroupShift() to the 3D plane's position (the ball inside each panel). */
    { "instdll", PORT_WSF_HUD_CENTRED },
    { "resultdll", PORT_WSF_HUD_CENTRED },
    { "partyresultdll", PORT_WSF_HUD_CENTRED },
    { "storyresultdll", PORT_WSF_HUD_CENTRED },
    { "mdpartydll", PORT_WSF_HUD_CENTRED },
    { "mdstorydll", PORT_WSF_HUD_CENTRED },
    { "mdminidll", PORT_WSF_HUD_CENTRED },
    { "systemdll", PORT_WSF_HUD_CENTRED },
    /* Options: record lists, pack lists and counters are windows without a frame of their own on one centred 3D board: at the screen edge they stood across its rim */
    { "mdoptiondll", PORT_WSF_HUD_CENTRED },
    /* Decathlon: ranks and results are lines without a frame on the stadium's screen; the thirds rule put the outer columns over the spectators */
    { "decathlondll", PORT_WSF_HUD_CENTRED },
    /* Duel tournament: portraits are 3D objects at 4:3 places over the sprites of the tree */
    { "mgtourdll", PORT_WSF_HUD_CENTRED },
    /* ---- WS3 ---- */
    /* staff roll: credits on black around a letterboxed movie strip in the middle; the name windows slide in from the left, so they stay centred (edge anchoring would pop them
     * to the edge mid-slide) */
    { "staffdll", PORT_WSF_HUD_CENTRED | PORT_WSF_NO_FILL },   /* (its END picture is enlarged evenly by the code) */
    /* ---- WS5 ---- */
    /* Piece Out (m552, idx 51): marks, scores and the clock stand on one centred machine; its two panels go on at both sides, see kBackdrop */
    { "m552dll", PORT_WSF_HUD_CENTRED },
    /* ---- WS2 ---- */
    /* Super Duel battle: two views side by side; its module name does not match the minigames' m4xx / m5xx, so it was drawn 4:3 with the edge columns repeated */
    { "sd00dll", PORT_WSF_SPLIT_WIDE },
    /* Super Duel desk, shop and garage: the machine stands in frames of one centred panel; these small views made the picture 4:3 as soon as one opened */
    { "sdroomdll", PORT_WSF_INSET | PORT_WSF_HUD_CENTRED },
    { NULL, 0 }
};

/* HUDWS / WSGAPS: painted backdrops (boards, curtains, sky strips, walls) that were cut to the 4:3 view; what each mode does: port/ws_overrides.h.
 * PORT_WSB_EXTEND: a clamped power-of-two texture goes on mirrored, a repeating one goes on repeating, any other is stretched; an object may only be listed when
 * nothing stands behind it.  PORT_WSB_MIRROR_*: a few more faces, no other change, for scenery whose texture does not end where the mesh ends.  The names (and
 * material numbers) are those of the module's own HSF models.  The flat clear colours set by the modules (Hu3DBGColorSet, WS4/WS5) stay as a last resort. */
#define EXTEND(e) (e), PORT_WSB_EXTEND, 0, -1, 0.0f
#define EXTEND_N(e, faces) (e), PORT_WSB_EXTEND, 0, (faces), 0.0f   /* only the mesh with that many faces: another one has the same name */
#define SCALE(e) (e), PORT_WSB_SCALE, 0, -1, 0.0f
#define EXTEND_ROWS(e) (e), PORT_WSB_EXTEND_ROWS, 0, -1, 0.0f
#define UP(e, part) (e), PORT_WSB_UP, 0, -1, (part)
#define MIRROR_X(w, side, mat) (w), PORT_WSB_MIRROR_X, (side), (mat), 0.0f
#define OUT_X(e, from) (e), PORT_WSB_OUT_X, 0, -1, (from)
#define MIRROR_Y(w, side) (w), PORT_WSB_MIRROR_Y, (side), -1, 0.0f
#define MIRROR_Z(w, side, mat, inner) (w), PORT_WSB_MIRROR_Z, (side), (mat), (inner)
#define ACROSS_X(w, side) (w), PORT_WSB_ACROSS_X, (side), -1, 0.0f
static const PortWsBackRow kBackdrop[] = {
    { "mdminidll", "sphere7", SCALE(0.2f) },   /* Mini-Game Mode: the eight-sided tunnel ended inside the picture (black corners) */
    { "mdminidll", "sphere8", SCALE(0.2f) },
    { "mgfreedll", "grid24", EXTEND(0.35f) },  /* Free Play: the sky board ended left and right */
    { "mgfreedll", "grid35", EXTEND(0.35f) },  /*        and the haze on the horizon */
    { "mgfreedll", "grid27", EXTEND(0.35f) },  /*        and the sea, which left a black wedge at the horizon's ends */
    { "mgfreedll", "grid28", EXTEND(0.35f) },
    { "m501dll", "bg", EXTEND(0.35f) },        /* idx 0: the painted curtain of the dessert world ended before the right edge */
    { "m502dll", "hasira", OUT_X(170.0f, 700.0f) },   /* idx 1: the rock at both sides of the shaft, in the opening */
    { "m503dll", "grid61", EXTEND(0.35f) },    /* idx 2: the plain board behind the trees */
    { "m503dll", "grid3", MIRROR_X(1500.0f, PORT_WSB_MAX, -1) },         /* idx 2: the waterfall on the right */
    { "m504dll", "bg03", EXTEND(0.35f) },      /* idx 3: the sky in the opening */
    { "m505dll", "ao", ACROSS_X(25.0f, PORT_WSB_MIN) },                  /* idx 4: the basin's right side was part of the shore, which is hidden once the game runs */
    { "m506dll", "obj8", EXTEND_N(0.25f, 8) },   /* idx 5: the sky boards behind the vines ended inside the outer views */
    { "m506dll", "m506_space", EXTEND(0.25f) },
    { "m510dll", "grid2", EXTEND(0.35f) },     /* idx 9: the stadium's back wall */
    { "m510dll", "grid1", MIRROR_X(300.0f, PORT_WSB_BOTH, -1) },         /*        and its lawn */
    { "m513dll", "wall", MIRROR_X(450.0f, PORT_WSB_MAX, 7) },            /* idx 12: the red theatre walls, right */
    { "m513dll", "wall", MIRROR_Z(450.0f, PORT_WSB_MAX, 2, 0.0f) },      /*         and left */
    { "m514dll", "cube6", MIRROR_Z(100.0f, PORT_WSB_MAX, -1, 0.0f) },   /* idx 13: the sky wall ended to the left of the opening camera */
    { "m516dll", "sola2", EXTEND(0.25f) },     /* idx 15: sky, cliffs and fence around the castle */
    { "m516dll", "gake2", MIRROR_X(900.0f, PORT_WSB_BOTH, -1) },
    { "m516dll", "saku0", MIRROR_X(700.0f, PORT_WSB_BOTH, -1) },
    { "m518dll", "cube10", EXTEND(0.35f) },    /* idx 17 (read from the model's size, not seen short) */
    { "m521dll", "grid7", MIRROR_X(900.0f, PORT_WSB_BOTH, -1) },         /* idx 20: the cabin wall and the deck around the clocks */
    { "m521dll", "grid5", MIRROR_X(900.0f, PORT_WSB_BOTH, -1) },
    { "m521dll", "tokeiL", MIRROR_X(250.0f, PORT_WSB_MAX, 75) },
    { "m521dll", "tokeiL", MIRROR_X(250.0f, PORT_WSB_MAX, 76) },
    { "m521dll", "tokeiL1", MIRROR_X(250.0f, PORT_WSB_MAX, 81) },
    { "m521dll", "tokeiL1", MIRROR_X(250.0f, PORT_WSB_MAX, 82) },
    { "m527dll", "m527_m1", EXTEND(0.35f) },   /* idx 26 (same) */
    { "m530dll", "wb", OUT_X(1500.0f, 2500.0f) },   /* idx 29: the haze before the sky ended in two upright lines */
    { "m530dll", "bg", SCALE(0.12f) },         /* idx 29: the turning sky disc left the upper corners open */
    { "m531dll", "up_obj", MIRROR_X(350.0f, PORT_WSB_BOTH, 410) },       /* idx 30: the yard's ground and its back walls */
    { "m531dll", "up_obj", MIRROR_X(350.0f, PORT_WSB_MIN, 399) },
    { "m531dll", "up_obj", MIRROR_X(350.0f, PORT_WSB_MIN, 401) },
    { "m531dll", "up_obj", MIRROR_X(350.0f, PORT_WSB_MAX, 325) },
    { "m532dll", "bg", EXTEND(0.35f) },        /* idx 31: the cloud board */
    { "m534dll", "grid1", EXTEND(0.25f) },     /* idx 33: the sky board ended before both edges */
    { "m539dll", "maine", MIRROR_X(900.0f, PORT_WSB_MIN, 5) },           /* idx 38: ceiling, back wall and floor of the slot machine hall */
    { "m539dll", "maine", MIRROR_X(900.0f, PORT_WSB_MIN, 6) },
    { "m539dll", "maine", MIRROR_X(900.0f, PORT_WSB_MAX, 7) },
    { "m539dll", "yuka", EXTEND_ROWS(900.0f) },   /*        its floor widens towards the back: mirrored, it left black wedges beside it */
    { "m547dll", "grid75", EXTEND(0.25f) },   /* idx 46: the sky behind the player under the parachute */
    { "m552dll", "m552panel01_main", MIRROR_Y(60.0f, PORT_WSB_BOTH) },
    { "m552dll", "m552panel02_main", MIRROR_Y(60.0f, PORT_WSB_BOTH) },
    { "m552dll", "m552panel01_main", MIRROR_X(260.0f, PORT_WSB_MIN, -1) },   /* idx 51: the red and the blue panel */
    { "m552dll", "m552panel02_main", MIRROR_X(260.0f, PORT_WSB_MAX, -1) },
    { "m552dll", "m552_panel01_trashback", MIRROR_X(700.0f, PORT_WSB_MIN, -1) },   /* what stands behind the panels' openings */
    { "m552dll", "m552_panel02_trashback", MIRROR_X(700.0f, PORT_WSB_MAX, -1) },
    { "m565dll", "cyl1", EXTEND(0.2f) },       /* idx 64: the painted deep below the island */
    { "m565dll", "grid11", EXTEND(0.35f) },    /* idx 64: the sky board */
    { "m566dll", "yuka", MIRROR_Z(1700.0f, PORT_WSB_MIN, -1, 0.0f) },    /* idx 65: the floor, far right corner */
    { "m567dll", "back", EXTEND(0.35f) },      /* idx 66: the wall behind the table, in the winners' view */
    { "m567dll", "grid20", MIRROR_X(900.0f, PORT_WSB_BOTH, -1) },   /*        and the far corners of the table */
    { "m569dll", "cube5", UP(160.0f, 0.5f) },  /* idx 68: the side curtains and their green rails go on beyond the upper edge of the picture */
    { "m569dll", "cube8", UP(160.0f, 0.5f) },
    { "m569dll", "cube9", UP(160.0f, 0.0f) },
    { "m569dll", "cube11", UP(160.0f, 0.0f) },
    { "m574dll", "daiL4", MIRROR_X(660.0f, PORT_WSB_MIN, -1) },          /* idx 73: the pinball board's frame, clouds and flowers go on at both sides */
    { "m574dll", "daiL6", MIRROR_X(660.0f, PORT_WSB_MIN, -1) },
    { "m574dll", "dai_L", MIRROR_X(520.0f, PORT_WSB_MIN, 1) },
    { "m574dll", "dai_R", MIRROR_X(520.0f, PORT_WSB_MIN, 35) },
    { "m574dll", "itaLS", MIRROR_X(500.0f, PORT_WSB_MIN, -1) },
    { "m574dll", "iataRS", MIRROR_X(500.0f, PORT_WSB_MAX, -1) },
    { "m574dll", "itaLU", MIRROR_X(500.0f, PORT_WSB_MIN, -1) },
    { "m574dll", "itaRU1", MIRROR_X(500.0f, PORT_WSB_MIN, -1) },
    { "m576dll", "m576_m0", MIRROR_Z(700.0f, PORT_WSB_MAX, -1, 500.0f) },   /* idx 75: the cave's side walls go on towards the camera */
    { NULL }
};

const PortWsBackRow* PortWsBackdrop(const char* ovl, int i)
{
    const PortWsBackRow* r;
    if (!ovl) return NULL;
    for (r = kBackdrop; r->ovl; r++) {
        if (strcasecmp(r->ovl, ovl)) continue;
        if (i-- == 0) return r;
    }
    return NULL;
}

int PortWsOverrideAnchor(const char* ovl, int group, int path, float x43)
{
    const WsGroupRow* r;
    if (!ovl) return PORT_WSA_AUTO;
    for (r = kGroup; r->ovl; r++) {
        if (strcasecmp(r->ovl, ovl)) continue;
        if (r->group >= 0 && r->group != group) continue;
        if (!(r->path & path)) continue;
        if (x43 < r->x0 || x43 >= r->x1) continue;
        return r->anchor;
    }
    return PORT_WSA_AUTO;
}

unsigned PortWsSceneFlags(const char* ovl)
{
    const WsSceneRow* r;
    unsigned f = 0;
    if (!ovl) return 0;
    for (r = kScene; r->ovl; r++)
        if (!strcasecmp(r->ovl, ovl)) f |= r->flags;
    return f;
}

/* WS2: every minigame module (m4xx / m5xx) draws its split screens wide: the cameras' aspect is widened per viewport (Hu3DCameraSet) and the split-screen HUD
 * follows its quarter (PORT_WSA_SPREAD, chosen in widescreen.c for a picture with partial viewports). */
int PortWsSplitWide(const char* ovl)
{
    static int off = -1;   /* MP5_WS_SPLIT=0: the old behaviour (split screens stay 4:3), for before/after pictures */
    if (off < 0) { const char* e = MP5_TEST_ENV("MP5_WS_SPLIT"); off = e && *e == '0'; }
    return !off && ovl && (ovl[0] == 'm' || ovl[0] == 'M') && ovl[1] >= '4' && ovl[1] <= '5' && ovl[2] >= '0' && ovl[2] <= '9' && ovl[3] >= '0' && ovl[3] <= '9' && !strcasecmp(ovl + 4, "dll");
}

int PortWsOverrideBlocked(const char* ovl, int blocked)
{
    const char* e = MP5_TEST_ENV("MP5_WS_SPLIT");
    if (blocked && (PortWsSplitWide(ovl) || ((PortWsSceneFlags(ovl) & (PORT_WSF_SPLIT_WIDE | PORT_WSF_INSET)) && !(e && *e == '0')))) return 0;
    return blocked;
}
