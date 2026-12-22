/* psp5 – made by 08Weber */
/* Filfunktionerna ligger i test.c: ms0:/ och ef0:/ blir mapparna ms0/ och ef0/ */
#pragma once
#include <fcntl.h>
#include <unistd.h>
#include "psptypes.h"
#define PSP_O_RDONLY O_RDONLY
#define PSP_O_WRONLY O_WRONLY
#define PSP_O_CREAT O_CREAT
#define PSP_O_TRUNC O_TRUNC
#define PSP_SEEK_SET SEEK_SET
#define FIO_S_ISDIR(m) ((m) == 1)
typedef struct { u16 year, month, day, hour, minute, second; u32 microsecond; } ScePspDateTime;
typedef struct { int st_mode; long long st_size; ScePspDateTime sce_st_mtime; } SceIoStat;
typedef struct { SceIoStat d_stat; char d_name[256]; } SceIoDirent;
int sceIoOpen(const char *path, int flags, int mode);
int sceIoGetstat(const char *path, SceIoStat *st);
int sceIoDopen(const char *path);
int sceIoDread(int d, SceIoDirent *ent);
int sceIoDclose(int d);
static inline int sceIoClose(int fd) { return close(fd); }
static inline int sceIoRead(int fd, void *b, int n) { return (int)read(fd, b, n); }
static inline int sceIoWrite(int fd, const void *b, int n) { return (int)write(fd, b, n); }
static inline int sceIoLseek32(int fd, int o, int w) { return (int)lseek(fd, o, w); }
