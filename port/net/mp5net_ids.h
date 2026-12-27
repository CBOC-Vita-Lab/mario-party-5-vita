/* mp5net identity: every constant that names Mario Party 5 on the wire, in one place (design section 5.1 "identity").
 *
 * The vendored transports (port/net/vendor) were byte copies of Melee HD's. Task M2-1 APPLIED this mechanical rename to the copy (checked by
 * tests/identity_check.sh, which compares the sources with the values below) (the same kind of change Melee made to Galaxy's stack, see
 * vendor/vlink/PROVENANCE.txt):
 *     frame magic      MLHK / MLHF   (vlink/vlink.cpp kMagic 0x4D4C484B, kFragMagic 0x4D4C4846; hdnet_tx_vlink.cpp kVlinkProtoFp 0x4d4c4844)
 *                      -> MP5K / MP5F (0x4D50354B, 0x4D503546); proto fingerprint -> MP5_VLINK_PROTO_FP below
 *     UDP port         41200 (vlink np_net.h kDefaultPort, np_glue.cpp MLH_LINK_PORT, vlink_vita.cpp) -> MP5NET_PORT
 *     ad hoc id/group  MLHD00001 / MLHDMP01 (vlink_vita_radio.cpp) -> MP5NET_ADHOC_ID / MP5NET_ADHOC_GROUP
 *     user agent       MeleeVita (np_https*, np_online) -> MP5NET_USER_AGENT;   X-Msc-Game: melee -> MP5NET_GAME_HEADER
 * The plain-UDP loopback tests do not use the VLink ones; the hub tests' "wifi" cases do. */
#ifndef MP5NET_IDS_H
#define MP5NET_IDS_H

#define MP5NET_PORT 24505          /* below 32768: Galaxy 3.2 audit (ephemeral range) */
#define MP5NET_PROTO 0x54          /* 0x54: "you were dropped" says whether the sender had lost everybody itself, 0x53: the room's salt in the handshake, 0x52: consoles are known by their key (roster ids); wire protocol byte (Melee's is 1: a Melee HD datagram is never taken for ours) */
#define MP5NET_ADHOC_ID "MP5VT0001"
#define MP5NET_ADHOC_GROUP "MP5VITA1"
#define MP5NET_USER_AGENT "MP5Vita"
#define MP5NET_GAME_HEADER "mp5"
#define MP5NET_SERVICE_HOST "mp5.psvita.dev"
#define MP5_VLINK_MAGIC 0x4D50354Bu      /* "MP5K": VLink frame magic (vendor/vlink/vlink.cpp kMagic) */
#define MP5_VLINK_FRAG_MAGIC 0x4D503546u /* "MP5F": VLink fragment magic (kFragMagic) */
#define MP5_VLINK_PROTO_FP 0x4d503544u /* "MP5D" */
#define MP5NET_VERSION_MAX 24      /* bytes incl. NUL: the build's human version, "1.2", shown in the mismatch sentence */

#endif
