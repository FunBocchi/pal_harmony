//
// Created on 2025/10/12.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".
#include "util.h"
#include "common/log_common.h"
#include "palette.h"
#include <cstddef>
#include <cstdint>
#include <rawfile/raw_file.h>
#include <rawfile/raw_file_manager.h>
#include <thread>
#include <uv.h>

auto pointBegin = std::chrono::steady_clock::now();

/*++
目的：
打开所需的文件。如果失败，退出程序。0
参数：
[IN]lpszFileName-要打开的文件名。
返回值：
指向文件的指针。
--*/
RawFile *UTIL_OpenRequiredFile(const char *lpszFileName) {
    RawFile *fp;
    fp = OH_ResourceManager_OpenRawFile(mNativeResMgr, lpszFileName);

    if (fp == NULL) {
        SAMPLE_LOGE("File not found: %{public}s!", lpszFileName);
    }
    return fp;
}

void fclose(RawFile *fp) { OH_ResourceManager_CloseRawFile(fp); }


// fseek(fp, 4 * uiChunkNum, SEEK_SET);
void fseek(RawFile *fp, int n, int type_) { OH_ResourceManager_SeekRawFile(fp, n, SEEK_SET); }

// fread(&uiOffset, 4, 1, fp);
void fread(void *buf, int size_1, int size_2, RawFile *fp) { OH_ResourceManager_ReadRawFile(fp, buf, size_1 * size_2); }
// 重构FGETS使其可以读取鸿蒙资源文件
char *fgets(char *buf, int size, RawFile *fp) {
    char ch;
    int bufIndex = 0;
    int size_ = size - 1;
    if (fp == NULL) {
        return NULL;
    }

    while (OH_ResourceManager_ReadRawFile(fp, &ch, 1) == 1) {
        if (bufIndex < size_) {
            if (ch != '\n') {
                buf[bufIndex++] = ch;
            } else {
                // 遇到换行，结束当前行：添加 \0
                buf[bufIndex] = '\0';
                return buf;
            }
        } else {
            buf[bufIndex] = '\0';
            return buf;
        }
    }
    if (bufIndex > 0) {
        buf[bufIndex] = '\0';
        return buf;
    } else {
        return NULL;
    }
}


/*++
目的：
打开一个文件。如果失败，则返回NULL。
参数：
[IN]lpszFileName-要打开的文件名。
返回值：
指向文件的指针。
--*/
RawFile *UTIL_OpenFile(const char *lpszFileName) {
    RawFile *fp;
    fp = UTIL_OpenRequiredFile(lpszFileName);
    return fp;
}
/*++
目的：
关闭文件。
参数：
[IN]fp-要关闭的文件句柄。
返回值：
没有。
--*/
void UTIL_CloseFile(RawFile *fp) {
    if (fp != NULL) {
        OH_ResourceManager_CloseRawFile(fp);
    }
}

void *UTIL_malloc(size_t buffer_size) {
    // handy wrapper for operations we always forget, like checking malloc's returned pointer.

    void *buffer;

    // first off, check if buffer size is valid
    if (buffer_size == 0)
        SAMPLE_LOGE("UTIL_malloc() called with invalid buffer size: %{public}d", buffer_size);

    buffer = malloc(buffer_size); // allocate real memory space

    // last check, check if malloc call succeeded
    if (buffer == NULL)
        SAMPLE_LOGE("UTIL_malloc() failure for %{public}d bytes (out of memory?)", buffer_size);

    return buffer; // nothing went wrong, so return buffer pointer
}

// 申请内存，参数为申请地址的单位元素长度,元素个数
void *UTIL_calloc(size_t n, size_t size) {
    // handy wrapper for operations we always forget, like checking calloc's returned pointer.

    void *buffer;

    // first off, check if buffer size is valid
    if (n == 0 || size == 0)
        SAMPLE_LOGE("UTIL_calloc() called with invalid parameters");

    buffer = calloc(n, size); // allocate real memory space

    // last check, check if malloc call succeeded
    if (buffer == NULL)
        SAMPLE_LOGE("UTIL_calloc() failure for %{public}d bytes (out of memory?)", size * n);

    return buffer; // nothing went wrong, so return buffer pointer
}

/*++
目的：删除字符串中的前导和尾随空格。
参数：
str-要继续的字符串。
返回值：
没有。
--*/
void trim(char *str) {
    int pos = 0;
    char *dest = str;

    //
    // skip leading blanks
    //
    while (str[pos] <= ' ' && str[pos] > 0)
        pos++;

    while (str[pos]) {
        *(dest++) = str[pos];
        pos++;
    }

    *(dest--) = '\0'; // store the null

    //
    // remove trailing blanks
    //
    while (dest >= str && *dest <= ' ' && *dest > 0)
        *(dest--) = '\0';
}

static int glSeed = 0;
/*++
目的：
此函数根据传入的初始种子值初始化随机种子iInitialSeed参数。
参数：
[IN]iInitialSeed-初始随机种子。
返回值：
没有。
--*/
static void lsrand(unsigned int iInitialSeed) {
    //
    // fill in the initial seed of the random number generator
    //
    glSeed = 1664525L * iInitialSeed + 1013904223L;
}
/*++
目的：
此函数相当于rand（）标准C库函数，除了
而rand（）仅适用于短整数（即不高于32767），此函数为
能够生成32位随机数。
参数：
没有。
返回值：
生成的随机数。
--*/
static int lrand(void) {
    if (glSeed == 0)                          // if the random seed isn't initialized...
        lsrand((unsigned int)time(NULL));     // initialize it first
    glSeed = 1664525L * glSeed + 1013904223L; // do some twisted math (infinite suite)
    return ((glSeed >> 1) + 1073741824L);     // and return the result.
}
/*++
目的：
此函数返回一个介于（包括）开始和结束之间的随机整数
由参数传入和传入的结束值。
参数：
from-起始值。
to-结束值。
返回值：
生成的随机数。
--*/
int RandomLong(int from, int to) {
    if (to <= from)
        return from;

    return from + lrand() / (INT_MAX / (to - from + 1));
}
/*++
目的：
此函数返回起始值（包括起始值）之间的随机浮点数以及由参数传入和传入的结束值。
参数：
from-起始值。
to-结束值。
返回值：
生成的随机数。
--*/
float RandomFloat(float from, float to) {
    if (to <= from)
        return from;

    return from + (float)lrand() / (INT_MAX / (to - from));
}

int test_write_file(int filename) {
    // todo修改文件名引用
//    char *buff = va("%s/%d%s", pathBuf, filename, ".rpg");
//    SAMPLE_LOGI("========%{public}s", buff);
    std::string sandboxPath(pathBuf, pathLength);

    // 拼接完整文件路径
    std::string filePath = std::string(sandboxPath) + "/" + std::to_string(filename) + ".rpg";

    // 打开文件（写入模式）
    FILE *file = fopen(filePath.c_str(), "w");
    if (file == nullptr) {

        int errorCode = errno; // 获取系统错误码
        SAMPLE_LOGE("文件创建失败 | 路径:%{public}s | 错误码:%{public}d", filePath.c_str(), errorCode);
        return -1;
    }

    // 写入数据
    const char *content = "Hello, HarmonyOS!";
    fwrite(content, sizeof(char), strlen(content), file);

    // 关闭文件
    fclose(file);
    return 0;
}

/*++
目的：
varargs是否将f打印到临时缓冲区中，因此我们不需要
所有文本函数的varargs版本。
参数：
format-格式字符串。
返回值：
指向结果字符串的指针。
--*/
char *va(const char *format, ...) {
    static char string[1024];
    va_list argptr;

    va_start(argptr, format);
    vsnprintf(string, 1024, format, argptr);
    va_end(argptr);

    return string;
}

void SDL_Delay(int i) {

    while (true) {
        if (!isshow) {
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    uv_mutex_lock(&counter_mutex);
    isshow = true;
    uv_mutex_unlock(&counter_mutex);
    std::this_thread::sleep_for(std::chrono::milliseconds(i));
}
void UTIL_Delay(unsigned int ms) {
    while (true) {
        if (!isshow) {
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    uv_mutex_lock(&counter_mutex);
    isshow = true;
    uv_mutex_unlock(&counter_mutex);
    std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}
uint32_t SDL_GetTicks() {
    // 使用std::chrono的steady_clock来获取时间
    auto now = std::chrono::steady_clock::now();
    // 计算从程序启动（某个固定的开始时间pointBegin）到现在的持续时间
    auto duration = now - pointBegin;
    // 将持续时间转换为毫秒
    return std::chrono::duration_cast<std::chrono::milliseconds>(duration).count();
};
