/* hsfmotion.c's inlined E2TrxPtr against GetObjTRXPtr: every channel number, every FORCE bit set, with and without constant data.
 * Build and run: port/tests/trxptr_test.sh [builddir-with-casefix] [outdir] */
#include <stdio.h>
#include <string.h>

#include "../../src/game/hsfmotion.c"

int main(void)
{
    static HSFOBJECT obj;
    static HSFCONSTDATA cd;
    u32 ch, bits, fails = 0, n = 0;
    int withConst;

    for (withConst = 0; withConst < 2; withConst++) {
        obj.constData = withConst ? &cd : NULL;
        for (bits = 0; bits < (withConst ? 1u << 12 : 1u); bits++) {
            cd.attr = bits;
            for (ch = 0; ch < 0x10000; ch += (bits & 63) && ch > 128 ? 257 : 1) {
                n++;
                if (E2TrxPtr(&obj, ch) != GetObjTRXPtr(&obj, (u16)ch)) {
                    if (fails++ < 10) printf("FAIL: channel %u attr %x const %d\n", (unsigned)ch, (unsigned)bits, withConst);
                }
            }
        }
    }
    printf("%s: %u cases, %u differ\n", fails ? "FAILED" : "PASSED", (unsigned)n, (unsigned)fails);
    return fails != 0;
}
