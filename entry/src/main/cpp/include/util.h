//
// Created on 2025/10/12.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#ifndef PAL_HARMONY_1_UTIL_H
#define PAL_HARMONY_1_UTIL_H
#include "samples/sample_xcomponent.h"
#include "ui.h"
#include <uv/unix.h>


#define max(a, b) (((a) > (b)) ? (a) : (b))
#define min(a, b) (((a) < (b)) ? (a) : (b))
// 打开文件
RawFile *UTIL_OpenRequiredFile(const char *);
// 打开文件
RawFile *UTIL_OpenFile(const char *lpszFileName);
// 关闭文件
void fclose(RawFile *);
// 关闭文件
void UTIL_CloseFile(RawFile *fp);
// 移动指针
void fseek(RawFile *, int, int);
// 读取数据
void fread(void *, int, int, RawFile *);
// 随机数
static int lrand(void);
// 随机数
static void lsrand(unsigned int iInitialSeed);
// 随机数
float RandomFloat(float from, float to);
// 随机数
int RandomLong(int from, int to);
// 删除空格
void trim(char *str);
// 申请内存空间
void *UTIL_calloc(size_t n, size_t size);
// 申请内存空间
void *UTIL_malloc(size_t buffer_size);
// 保存游戏存档
int test_write_file(int filename);
char *va(const char *format, ...);
void SDL_Delay(int i);
void UTIL_Delay(unsigned int ms);
char *fgets(char *buf, int size, RawFile *fp);
uint32_t SDL_GetTicks();
#endif // PAL_HARMONY_1_UTIL_H
