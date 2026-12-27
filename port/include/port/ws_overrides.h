/* WS1/WS2: per-scene and per-sprite-group overrides for the 16:9 (native) layout.  The table lives in port/runtime/ws_overrides.c (read its header
 * comment for the format).  widescreen.c consults it; nothing here changes game state, only where 2D elements are drawn. */
#ifndef PORT_WS_OVERRIDES_H
#define PORT_WS_OVERRIDES_H
#ifdef __cplusplus
extern "C" {
#endif

/* how a 2D element (a sprite group / window / text block) is placed in a 16:9 picture */
enum {
    PORT_WSA_AUTO = 0,   /* generic rule: x-centre in the left/right third -> moves out to that screen edge; centre third stays; >= 576 px wide -> stretched to fill */
    PORT_WSA_LEFT,       /* always moves out to the left edge */
    PORT_WSA_RIGHT,      /* always moves out to the right edge */
    PORT_WSA_CENTRE,     /* stays where the 4:3 layout puts it */
    PORT_WSA_FILL,       /* stretched horizontally to fill the whole width */
    PORT_WSA_FILL_L,     /* the left edge is extended out to the screen edge (right edge fixed): a plate that touches the left edge */
    PORT_WSA_FILL_R,     /* the right edge is extended out to the screen edge (left edge fixed) */
    PORT_WSA_EXTEND,     /* keeps its 4:3 size; the outermost texel columns of its quads are stretched out to the screen edges (logos on a solid plate) */
    PORT_WSA_SPREAD,     /* WS2: split-screen HUD: the group's centre moves with the widened view, x' = 288 + (x-288) * PORT_WS_SCALE (unscaled, so a quarter's HUD stays inside its quarter) */
    PORT_WSA_SLIDE,      /* HUDWS: only for sprites with an anchor set by code: the middle stays, the ends of a path that leaves the 4:3 picture are moved out of the wide one (START / FINISH letters) */
    PORT_WSA_HUD_L,      /* like PORT_WSA_LEFT, but Settings > HUD: Centred keeps it in place: a row whose length changes (hearts), which the thirds / spread rules would move about */
    PORT_WSA_HUD_R       /* the same for the right edge */
};

/* which drawing path an override applies to (bit mask) */
enum {
    PORT_WSP_SPRITE = 1,   /* HuSprDisp sprite groups (incl. windows' frames) */
    PORT_WSP_TEXT   = 2,   /* window / message text (MesDispFunc) */
    PORT_WSP_ALL    = 3
};

/* scene flags (PortWsSceneFlags) */
enum {
    PORT_WSF_HUD_CENTRED = 1,   /* this scene never anchors anything to the edges (everything stays in the 4:3 layout, backgrounds still fill) */
    PORT_WSF_NO_FILL     = 2,   /* this scene never widens full-width plates */
    PORT_WSF_NO_SPREAD   = 8,   /* WS2: a split-screen minigame whose HUD is laid out for the screen edges: generic anchoring instead of PORT_WSA_SPREAD */
    PORT_WSF_FIXED_43    = 16,  /* WS5: the scene's content is a fixed 4:3 picture (2D puzzle / pinball table): drawn 4:3 and shown with the edge-extended side bars instead of black columns */
    PORT_WSF_SPLIT_WIDE  = 4,   /* WS2 hook: partial viewports (split screen) of this scene are drawn wide too (the scene lays them out for 16:9 itself) */
    PORT_WSF_INSET       = 64,  /* the scene's cameras 3..5 with a partial viewport show something inside a frame of the 2D layout (the machine in the garage's window): the picture is wide
                                 * and those views keep to the centred 4:3 layout with their frames; its other partial cameras make pictures that are copied out of the EFB (tournament board, photos), drawn as in 4:3 */
    PORT_WSF_PILLAR_BLACK = 32  /* 4:3 scene whose outer columns must use black pillar bars instead of edge-blur (forwarded as bit 1 in gxglue_picture_tag) */
};

/* ovl: module name as in ovl_table.h ("instdll", case-insensitive); group: HUSPRGRPID or -1 for every group.  Returns the PORT_WSA_* for that group
 * in that scene (PORT_WSA_AUTO when no row matches).  x43: the group's 4:3 centre x (a row may restrict itself to a range). */
int PortWsOverrideAnchor(const char* ovl, int group, int path, float x43);
unsigned PortWsSceneFlags(const char* ovl);
/* WS2 hook for split screen: called by PortWsFrameBegin with the scene and the default "a camera shows a partial viewport" answer;
 * return 0 to draw the picture wide anyway.  Default: returns blocked. */
int PortWsOverrideBlocked(const char* ovl, int blocked);
/* WS2: 1 when the module is a minigame whose partial-viewport cameras are widened with the picture (see PortWsViewportWidens in widescreen.c) */
int PortWsSplitWide(const char* ovl);

/* HUDWS / WSGAPS: 3D scenery that ends inside the 16:9 view.  Row i of the current picture's module; NULL when there is no such row.  Hu3DModelCreate asks for
 * every model a module loads (Hu3DWsBackdropWiden in hsfman.c). */
enum {
    PORT_WSB_EXTEND,     /* the outer strips go on outwards, texture mirrored / repeated; ext = fraction of the object's width added on each side */
    PORT_WSB_SCALE,      /* larger about its middle (x and y); ext = 0.1 for 10 % */
    PORT_WSB_UP,         /* the vertices above 'part' (fraction of the height) move up by ext units */
    PORT_WSB_OUT_X,      /* the vertices farther than 'part' units from the middle (x = 0) move ext units outwards */
    PORT_WSB_MIRROR_X,   /* the outer strip (faces with a vertex within ext units of the end) once more, mirrored at the end */
    PORT_WSB_MIRROR_Y,   /* the same at the upper / lower end */
    PORT_WSB_MIRROR_Z,   /* the same along z: side walls that end in front of the camera */
    PORT_WSB_ACROSS_X,   /* the faces wholly within ext units of the end once more at the other side, mirrored about the mesh's middle */
    PORT_WSB_EXTEND_ROWS /* like PORT_WSB_EXTEND for slanted edges: the vertices at the ends of each row (same height and depth) move ext units outwards */
};
enum { PORT_WSB_MIN = 1, PORT_WSB_MAX = 2, PORT_WSB_BOTH = 3 };   /* the ends PORT_WSB_MIRROR_* works on (object space) */
typedef struct {
    const char* ovl;
    const char* obj;     /* object name in the module's HSF models */
    float ext;
    unsigned char mode, side;
    short mat;           /* PORT_WSB_MIRROR_*: only the faces of this material; PORT_WSB_EXTEND: only a mesh with this number of faces; -1: all */
    float part;          /* PORT_WSB_UP, see there; PORT_WSB_MIRROR_*: faces wholly within |x| < part stay out */
} PortWsBackRow;
const PortWsBackRow* PortWsBackdrop(const char* ovl, int i);

#ifdef __cplusplus
}
#endif
#endif
