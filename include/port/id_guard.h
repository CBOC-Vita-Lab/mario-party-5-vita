#ifndef PORT_ID_GUARD_H
#define PORT_ID_GUARD_H
/* Ids that are not there.  The game often calls the engine with the id of something that was never made or is gone already (HU3D_MODELID_NONE,
 * HU3D_MOTID_NONE, HUSPR_NONE ... = -1): on the console that touched whatever lies in front of the table and nobody noticed; here other things lie
 * there.  The guards stand at the top of the engine's public functions and make such a call do nothing (a getter answers as for an empty slot).
 * They depend on game state only, so every console of a net game takes the same way.  Empty in the original build. */
#ifdef TARGET_PC
int PortIdBad(const char *fn, int id); /* notes the call in the log (the first ones), returns 1 */
int HuSprMemberOk(int grpId, int memberNo); /* sprman.c: there is a sprite at this place of the group */
#define ID_IN(id, max) ((unsigned)(int)(id) < (unsigned)(max))
#define ID_GUARD(okF, id, ret) if(!(okF) && PortIdBad(__func__, id)) { return ret; }
#define MDL_GUARD(id, ret) ID_GUARD(ID_IN(id, HU3D_MODEL_MAX), id, ret)
#define MDL_HSF_GUARD(id, ret) ID_GUARD(ID_IN(id, HU3D_MODEL_MAX) && Hu3DData[id].hsf, id, ret)
#define MOT_GUARD(id, ret) ID_GUARD(ID_IN(id, HU3D_MOTION_MAX), id, ret)
#define MOT_HSF_GUARD(id, ret) ID_GUARD(ID_IN(id, HU3D_MOTION_MAX) && Hu3DMotion[id].hsf, id, ret)
#define TEXANIM_GUARD(id, ret) ID_GUARD(ID_IN(id, HU3D_TEXANIM_MAX), id, ret)
#define TEXSCR_GUARD(id, ret) ID_GUARD(ID_IN(id, HU3D_TEXSCROLL_MAX), id, ret)
#define PARMAN_GUARD(id, ret) ID_GUARD(ID_IN(id, HU3D_PARMAN_MAX) && parManProc[id], id, ret)
#define SPR_GRP_GUARD(id, ret) ID_GUARD(ID_IN(id, HUSPR_GRP_MAX), id, ret)
#define SPR_GUARD(id, ret) ID_GUARD(ID_IN(id, HUSPR_MAX), id, ret)
#define SPR_MEMBER_GUARD(grpId, memberNo, ret) ID_GUARD(HuSprMemberOk(grpId, memberNo), memberNo, ret)
#define WIN_GUARD(id, ret) ID_GUARD(ID_IN(id, HUWIN_MAX), id, ret)
#define ESP_GUARD(id, ret) ID_GUARD(ID_IN(id, HUSPR_MAX), id, ret)
#else
#define ID_GUARD(okF, id, ret)
#define MDL_GUARD(id, ret)
#define MDL_HSF_GUARD(id, ret)
#define MOT_GUARD(id, ret)
#define MOT_HSF_GUARD(id, ret)
#define TEXANIM_GUARD(id, ret)
#define TEXSCR_GUARD(id, ret)
#define PARMAN_GUARD(id, ret)
#define SPR_GRP_GUARD(id, ret)
#define SPR_GUARD(id, ret)
#define SPR_MEMBER_GUARD(grpId, memberNo, ret)
#define WIN_GUARD(id, ret)
#define ESP_GUARD(id, ret)
#endif

/* One empty element in front of the tables that are indexed with ids: an id of -1 (none) in a direct access finds an empty slot there and not whatever
 * the linker put in front.  <name> is a macro for &<name>Tbl[1] (hu3d.h, sprite.h, window.h).  The sanitizer build keeps the plain arrays, so that it
 * can check their bounds. */
#if defined(TARGET_PC) && !defined(MP5_SANITIZE)
#define PORT_ID_TABLE(name, num) name##Tbl[(num)+1]
#define PORT_ID_FRONT 1
#else
#define PORT_ID_TABLE(name, num) name[num]
#endif
#endif
