#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

static uint32_t read_u32_le_fp(FILE *fp)
{
    uint8_t b[4];
    if (fread(b, 1, 4, fp) != 4) return 0xffffffffu;
    return (uint32_t)b[0] | ((uint32_t)b[1] << 8) | ((uint32_t)b[2] << 16) | ((uint32_t)b[3] << 24);
}

static int mkf_chunk_count(FILE *fp)
{
    uint32_t off;
    fseek(fp, 0, SEEK_SET);
    off = read_u32_le_fp(fp);
    if (off < 4) return 0;
    return (int)(off / 4 - 1);
}

static int mkf_chunk_size(FILE *fp, int chunk)
{
    uint32_t a, b;
    if (chunk < 0 || chunk >= mkf_chunk_count(fp)) return -1;
    fseek(fp, chunk * 4, SEEK_SET);
    a = read_u32_le_fp(fp);
    b = read_u32_le_fp(fp);
    if (b < a) return -1;
    return (int)(b - a);
}

static int mkf_read_chunk(FILE *fp, int chunk, uint8_t *buf, int cap)
{
    uint32_t a, b;
    int len;
    if (chunk < 0 || chunk >= mkf_chunk_count(fp)) return -1;
    fseek(fp, chunk * 4, SEEK_SET);
    a = read_u32_le_fp(fp);
    b = read_u32_le_fp(fp);
    if (b < a) return -1;
    len = (int)(b - a);
    if (len > cap) return -2;
    fseek(fp, a, SEEK_SET);
    if ((int)fread(buf, 1, len, fp) != len) return -1;
    return len;
}

static unsigned yj1_get_bits(const void *src, unsigned *bitptr, unsigned count)
{
    const uint8_t *temp = ((const uint8_t *)src) + ((*bitptr >> 4) << 1);
    unsigned bptr = *bitptr & 0xf;
    unsigned short mask;
    *bitptr += count;
    if (count > 16 - bptr)
    {
        count = count + bptr - 16;
        mask = 0xffff >> bptr;
        return (((temp[0] | (temp[1] << 8)) & mask) << count) | ((temp[2] | (temp[3] << 8)) >> (16 - count));
    }
    return (((unsigned short)((temp[0] | (temp[1] << 8)) << bptr)) >> (16 - count));
}

static unsigned short yj1_get_loop(const void *src, unsigned *bitptr, const uint8_t *header)
{
    if (yj1_get_bits(src, bitptr, 1))
        return header[0x13];
    {
        unsigned temp = yj1_get_bits(src, bitptr, 2);
        if (temp)
            return yj1_get_bits(src, bitptr, header[0x10 + temp]);
        return header[0x14];
    }
}

static unsigned short read_u16_mem(const uint8_t *p)
{
    return (unsigned short)(p[0] | (p[1] << 8));
}

static unsigned short yj1_get_count(const void *src, unsigned *bitptr, const uint8_t *header)
{
    unsigned short temp = yj1_get_bits(src, bitptr, 2);
    if (temp != 0)
    {
        if (yj1_get_bits(src, bitptr, 1))
            return yj1_get_bits(src, bitptr, header[0x0d + temp]);
        return read_u16_mem(header + 4 + temp * 2);
    }
    return read_u16_mem(header + 4);
}

static int probe_left[321];
static int probe_right[321];
static uint8_t probe_value[321];
static uint8_t probe_leaf[321];

static void build_tree(const uint8_t *src, int tree_len)
{
    int i;
    unsigned bitptr = 0;
    const uint8_t *flag = src + 16 + tree_len;

    probe_leaf[0] = 0;
    probe_value[0] = 0;
    probe_left[0] = 1;
    probe_right[0] = 2;

    for (i = 1; i <= tree_len; ++i)
    {
        probe_leaf[i] = !yj1_get_bits(flag, &bitptr, 1);
        probe_value[i] = src[15 + i];
        if (probe_leaf[i])
        {
            probe_left[i] = 0;
            probe_right[i] = 0;
        }
        else
        {
            probe_left[i] = (probe_value[i] << 1) + 1;
            probe_right[i] = probe_left[i] + 1;
        }
    }
    printf("tree1 value=%u leaf=%u\n", probe_value[1], probe_leaf[1]);
    printf("tree2 value=%u leaf=%u\n", probe_value[2], probe_leaf[2]);
}

int main(void)
{
    FILE *fp = fopen("/home/netwan/myprojects/Lc-linux/games/sdlpal.app/lavax/FBP.MKF", "rb");
    uint8_t *chunk;
    int len;
    const uint8_t *src;
    unsigned blocks;
    unsigned tree_len;
    unsigned src_idx;
    unsigned bitptr;
    unsigned loop;
    unsigned count;
    unsigned pos_sel;
    unsigned pos;
    unsigned i;
    unsigned dst_ptr = 0;

    if (!fp) return 2;
    len = mkf_chunk_size(fp, 0x26);
    printf("chunk_size=%d\n", len);
    chunk = (uint8_t *)malloc((size_t)len);
    if (!chunk) return 3;
    if (mkf_read_chunk(fp, 0x26, chunk, len) != len) return 4;
    fclose(fp);

    src = chunk;
    printf("sig=%08x\n", (unsigned)(src[0] | (src[1] << 8) | (src[2] << 16) | (src[3] << 24)));
    printf("unpack=%u\n", (unsigned)(src[4] | (src[5] << 8) | (src[6] << 16) | (src[7] << 24)));
    blocks = read_u16_mem(src + 12);
    tree_len = src[15] * 2u;
    src_idx = 16 + tree_len + ((((tree_len & 0xf) ? (tree_len >> 4) + 1 : (tree_len >> 4)) << 1));
    printf("blocks=%u tree=%u data=%u\n", blocks, tree_len, src_idx);
    build_tree(src, (int)tree_len);

    for (i = 0; i < 1; ++i)
    {
        const uint8_t *header = src + src_idx;
        unsigned j;
        unsigned node;
        uint8_t lit[64];
        printf("hdr_unc=%u hdr_cmp=%u\n", read_u16_mem(header), read_u16_mem(header + 2));
        printf("loop_h20=%u loop_h22=%u loop_h23=%u\n", header[20], header[22], header[23]);
        src_idx += 24;
        bitptr = 0;
        {
            unsigned dbg = 0;
            unsigned a = yj1_get_bits(src + src_idx, &dbg, 1);
            unsigned b = yj1_get_bits(src + src_idx, &dbg, 2);
            unsigned c = yj1_get_bits(src + src_idx, &dbg, 6);
            printf("dbg a=%u b=%u c=%u bp=%u\n", a, b, c, dbg);
        }
        loop = yj1_get_loop(src + src_idx, &bitptr, header);
        printf("lit_loop=%u bitptr0=%u\n", loop, bitptr);
        for (j = 0; j < loop; ++j)
        {
            node = 0;
            while (!probe_leaf[node])
            {
                if (yj1_get_bits(src + src_idx, &bitptr, 1))
                    node = probe_right[node];
                else
                    node = probe_left[node];
            }
            lit[j] = probe_value[node];
        }
        printf("lit_after_bitptr=%u first=%u,%u,%u,%u\n", bitptr, lit[0], lit[1], lit[2], lit[3]);
        dst_ptr += loop;
        loop = yj1_get_loop(src + src_idx, &bitptr, header);
        printf("lz_loop=%u\n", loop);
        count = yj1_get_count(src + src_idx, &bitptr, header);
        pos_sel = yj1_get_bits(src + src_idx, &bitptr, 2);
        printf("off_len=%u\n", header[12 + pos_sel]);
        pos = yj1_get_bits(src + src_idx, &bitptr, header[12 + pos_sel]);
        printf("bitptr=%u count=%u pos_sel=%u pos=%u dst_ptr=%u\n", bitptr, count, pos_sel, pos, dst_ptr);
    }

    free(chunk);
    return 0;
}
