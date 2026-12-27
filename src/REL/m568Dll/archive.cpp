#include <math.h> // the original archive.o does have the sqrtf pool constants (0.5/3.0) in .rodata
#include <string.h>
#include "game/data.h"
#include "REL/mg_cpp/assert.h"
#include "REL/m568Dll.h"
#ifdef TARGET_PC
#include "port/byteswap.h"
#endif

using namespace m568;

struct ZeroInit { int v; };

CArchive::CArchive(int dataNum)
{
    static ZeroInit lbl_1_data_0 = { 0 };
    for (s8 *p = (s8 *)&m_size; p != (s8 *)&m_data; p++) {
        *p = lbl_1_data_0.v;
    }
    m_data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
    m_relocated = 0;
    setup(m_data, 0);
}

CArchive::~CArchive()
{
}

void CArchive::relocate()
{
    if (m_reloc != NULL && m_relocTable != NULL && m_relocated == 0) {
        u32 first = *(u32 *)((u8 *)m_reloc + *m_relocTable);
#ifdef TARGET_PC
        byteswap_u32(&first);
#endif
        if (first < (u32)m_reloc) {
            for (u32 i = 0; i < m_relocNum; i++) {
                u32 *p = (u32 *)((u8 *)m_reloc + m_relocTable[i]);
#ifdef TARGET_PC
                byteswap_u32(p); // the relocated word is a big-endian file offset (the table itself is swapped in setup)
#endif
                *p += (u32)m_reloc;
            }
            m_relocated = 1;
        }
    }
}

int CArchive::GetPublicNum()
{
    return m_publicNum;
}

void *CArchive::getPublic(int idx)
{
    ASSERT_FILE(idx >=0 && idx <= GetPublicNum(), "archive.cpp", 0x5C);
    return (u8 *)m_reloc + m_publicTable[idx].offset;
}

int CArchive::setup(void *src, int)
{
    // ENDIAN: the archive header words are big-endian
    static ZeroInit lbl_1_data_34 = { 0 };
    u32 ofs;
    for (s8 *p = (s8 *)&m_size; p != (s8 *)&m_data; p++) {
        *p = lbl_1_data_34.v;
    }
    m_one = 1;
    m_size = ((u32 *)src)[0];
    m_relocSize = ((u32 *)src)[1];
    m_relocNum = ((u32 *)src)[2];
    m_publicNum = ((u32 *)src)[3];
    m_nameSize = ((u32 *)src)[4];
    m_b18 = ((u8 *)src)[0x14];
    m_b19 = ((u8 *)src)[0x15];
    m_b1A = ((u8 *)src)[0x16];
    m_b1B = ((u8 *)src)[0x17];
    m_pair = *(Pair *)((u8 *)src + 0x18);
#ifdef TARGET_PC
    // header words are big-endian (bytes 0x14..0x17 are a byte tag, left alone)
    byteswap_u32(&m_size);
    byteswap_u32(&m_relocSize);
    byteswap_u32(&m_relocNum);
    byteswap_u32(&m_publicNum);
    byteswap_u32(&m_nameSize);
    byteswap_s32(&m_pair.v[0]);
    byteswap_s32(&m_pair.v[1]);
#endif
    ofs = 0;
    ofs += 0x20;
    if (m_relocSize != 0) {
        m_reloc = (u8 *)src + ofs;
        ofs += m_relocSize;
    }
    if (m_relocNum != 0) {
        m_relocTable = (u32 *)((u8 *)src + ofs);
        ofs += m_relocNum * 4;
    }
    if (m_publicNum != 0) {
        m_publicTable = (Public *)((u8 *)src + ofs);
        ofs += m_publicNum * 8;
    }
    if (m_nameSize != 0) {
        m_p30 = (u8 *)src + ofs;
        ofs += m_nameSize * 8;
    }
    if (ofs < m_size) {
        m_names = (char *)src + ofs;
    }
#ifdef TARGET_PC
    // swap the tables whose layout the code above just located: relocation offsets and public (offset, nameOffset) pairs.
    // The name strings are bytes. The typed data tables are swapped by their user (CStage::setupArchive).
    if (m_relocNum != 0) {
        byteswap_u32_array(m_relocTable, (s32)m_relocNum);
    }
    if (m_publicNum != 0) {
        byteswap_u32_array((u32 *)m_publicTable, (s32)(m_publicNum * 2));
    }
#endif
    m_src = src;
    relocate();
    return 0;
}

const char *CArchive::getPublicName(int idx)
{
    if (idx < 0 || m_publicNum <= (u32)idx) {
        return NULL;
    }
    return m_names + m_publicTable[idx].nameOffset;
}

void *CArchive::findPublic(const char *name)
{
    Public *table = m_publicTable;
    char *names = m_names;
    int num = m_publicNum;
    for (int i = 0; i < num; i++) {
        if (strcmp(names + table[i].nameOffset, name) == 0) {
            return getPublic(i);
        }
    }
    return NULL;
}

void *CArchive::find(const char *name)
{
    return findPublic(name);
}
