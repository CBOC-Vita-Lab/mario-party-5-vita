/* PAL keyboard coordinates in the USA engine's cursor coordinate system. */
static NAMEKEYBOARD frenchMain[62];
static NAMEKEYBOARD frenchAccents[48];
static NAMEKEYBOARD frenchSymbols[39];

static void InitFrenchKeyboards(void)
{
    static const u8 accents[4][14] = {
        {149, 150, 145, 170, 151, 152, 153, 154, 159, 155, 156, 146, 157, 158},
        {147, 148, 231, 198, 199},
        {209, 224, 210, 211, 212, 213, 214, 215, 216, 225, 226, 217, 218, 230},
        {227, 228, 219, 220, 221, 229, 222, 223, 232},
    };
    static const NAMEKEYBOARD actions[] = {
        {41, 244, 0x100}, {101, 244, 0x200}, {161, 244, 0x300},
        {288, 244, 0x400}, {429, 244, 0x500}, {0, 0, 0},
    };
    const int mainCount = 56, symbolCount = 33;
    int count = 0;
    memcpy(frenchMain, keyboardMain, mainCount * sizeof(NAMEKEYBOARD));
    memcpy(frenchMain + mainCount, actions, sizeof actions);
    memcpy(frenchSymbols, keyboardNumSpc, symbolCount * sizeof(NAMEKEYBOARD));
    memcpy(frenchSymbols + symbolCount, actions, sizeof actions);
    for(int row=0; row<4; ++row) {
        for(int col=0; col<14 && accents[row][col]; ++col) {
            frenchAccents[count++] = (NAMEKEYBOARD){65 + 30*col, 80 + 30*row, accents[row][col]};
        }
    }
    memcpy(frenchAccents + count, actions, sizeof actions);
}
