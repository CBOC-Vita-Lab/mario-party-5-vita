/* SPDX-License-Identifier: GPL-3.0-or-later
 * Test-only environment hooks (MP5_TEST_*, MP5_NET_RECORD/REPLAY/DET*, MP5_NET_DIGEST_LOG/STATE_LOG ...).
 * MP5_TEST_ENV("NAME") is getenv("NAME") in test/host builds. In a player release build (MELEE_VITA_RELEASE) it is a
 * constant NULL and the name literal is discarded by the preprocessor, so the string never reaches the binary
 * (checked by vita/tools/release/check_release_elf.py). Keep any other literal that spells such a name (messages) under
 * #ifndef MELEE_VITA_RELEASE too. */
#ifndef MP5_PORT_TEST_ENV_H
#define MP5_PORT_TEST_ENV_H
#include <stdlib.h>
#ifdef MELEE_VITA_RELEASE
#define MP5_TEST_ENV(name) ((const char *)0)
#else
#define MP5_TEST_ENV(name) getenv(name)
#endif
#endif
