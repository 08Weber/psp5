/* psp5 – made by 08Weber */
/* Test av kategorierna i scan.c på datorn – körs med tools/tests/scan/run.sh. */
#include <assert.h>
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "scan.h"
#include "iso.h"
#include "system.h"

/* "ms0:/PSP" -> "ms0/PSP" */
static const char *host(const char *path)
{
    static char buf[512];
    snprintf(buf, sizeof(buf), "%.3s%s", path, path + 4);
    return buf;
}

int sceIoOpen(const char *path, int flags, int mode) { return open(host(path), flags, mode); }

int sceIoGetstat(const char *path, SceIoStat *st)
{
    struct stat s;
    if (stat(host(path), &s) < 0)
        return -1;
    memset(st, 0, sizeof(*st));
    st->st_mode = S_ISDIR(s.st_mode) ? 1 : 0;
    st->st_size = s.st_size;
    st->sce_st_mtime.year = 2026;
    return 0;
}

static struct { DIR *d; char path[256]; } s_dirs[8];

int sceIoDopen(const char *path)
{
    int i = 0;
    while (s_dirs[i].d)
        i++;
    if (!(s_dirs[i].d = opendir(host(path))))
        return -1;
    snprintf(s_dirs[i].path, sizeof(s_dirs[i].path), "%s", path);
    return i;
}

int sceIoDread(int d, SceIoDirent *ent)
{
    struct dirent *e = readdir(s_dirs[d].d);
    if (!e)
        return 0;
    char path[600];
    snprintf(path, sizeof(path), "%s/%s", s_dirs[d].path, e->d_name);
    snprintf(ent->d_name, sizeof(ent->d_name), "%s", e->d_name);
    return sceIoGetstat(path, &ent->d_stat) < 0 ? -1 : 1;
}

int sceIoDclose(int d) { closedir(s_dirs[d].d); s_dirs[d].d = NULL; return 0; }

/* ISO:n "går inte att läsa": scan.c visar den då med filnamnet som titel */
int sys_ms_is_ef(void) { return 0; }
int iso_open(IsoReader *r, const char *path) { return 0; }
void iso_close(IsoReader *r) { }
int iso_read(IsoReader *r, void *buf, u32 size, u32 offset) { return -1; }
int iso_find(IsoReader *r, const char *path, IsoFile *out) { return 0; }
void *iso_load(IsoReader *r, const char *path, u32 *size_out, u32 max_size) { return NULL; }

/* skapar filen med mappar – en EBOOT.PBP får ett tomt PBP-huvud */
static void put(const char *path)
{
    char p[256];
    snprintf(p, sizeof(p), "%s", path);
    for (char *s = strchr(p, '/'); s; s = strchr(s + 1, '/')) {
        *s = 0;
        mkdir(p, 0777);
        *s = '/';
    }
    u32 h[10] = { 0x50425000 };
    FILE *f = fopen(p, "wb");
    assert(f && fwrite(h, sizeof(h), 1, f) == 1);
    fclose(f);
}

static const char *cat(const EntryList *l, const char *title)
{
    for (int i = 0; i < l->count; i++)
        if (!strcmp(l->items[i].title, title))
            return l->items[i].category;
    assert(!"spelet saknas");
    return NULL;
}

int main(void)
{
    put("ms0/ISO/Racing/Ridge.iso");
    put("ms0/ISO/Racing/Wipeout.iso");
    put("ms0/PSP/GAME/Racing/PortA/EBOOT.PBP");  /* ensam i sin mapp, men ISO/Racing finns */
    put("ef0/PSP/GAME/RACING/PortB/EBOOT.PBP");  /* samma mapp på ef0:, andra skiftlägen (issue #58) */
    put("ms0/PSP/GAME/Puzzle/PuzzleA/EBOOT.PBP"); /* ett spel var på ms0: och ef0: (issue #47) */
    put("ef0/PSP/GAME/Puzzle/PuzzleB/EBOOT.PBP");
    put("ms0/ISO/Tekken/Tekken.iso");            /* en mapp per spel är ingen kategori */
    put("ef0/PSP/GAME/g_GBA/Gba/EBOOT.PBP");     /* prefixet gör den till en ändå */
    put("ef0/PSP/GAME/Loose/EBOOT.PBP");

    for (int pass = 0; pass < 2; pass++) { /* andra gången ur listcachen */
        EntryList l = { 0 };
        scan_all(&l, NULL, "ms0:/list.bin", NULL);
        assert(l.count == 9);
        assert(!strcmp(cat(&l, "Ridge"), "Racing") && !strcmp(cat(&l, "Wipeout"), "Racing"));
        assert(!strcmp(cat(&l, "PortA"), "Racing"));
        assert(!strcmp(cat(&l, "PortB"), "RACING"));
        assert(!strcmp(cat(&l, "PuzzleA"), "Puzzle") && !strcmp(cat(&l, "PuzzleB"), "Puzzle"));
        assert(!cat(&l, "Tekken")[0]);
        assert(!strcmp(cat(&l, "Gba"), "g_GBA"));
        assert(!cat(&l, "Loose")[0]);
        scan_free(&l);
    }
    puts("scan: ok");
    return 0;
}
