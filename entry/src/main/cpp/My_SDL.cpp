//
// Created on 2025/10/12.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".
#include "My_SDL.h"
#include "common/log_common.h"
#include "samples/sample_xcomponent.h"
#include "util.h"
#include <cstdint>
#include <uv.h>

uint32_t palteet[256];
void SDL_FreeSurface(SDL_Surface *gpScreen) { free(gpScreen); }

bool SDL_MUSTLOCK(SDL_Surface *f) { return true; };
int SDL_LockSurface(SDL_Surface *f) { return 1; };
void SDL_UnlockSurface(SDL_Surface *f) { SAMPLE_LOGI("占位函数"); };
// 初始化SDL_Surface
SDL_Surface *SDL_CreateRGBSurface(int type_, int w, int h, int int_color, int r_, int g_, int b_, int a_) {
    SAMPLE_LOGI("SDL_CreateRGBSurface");
    SDL_Surface *tmp_;
    tmp_ = (SDL_Surface *)malloc(1 * 1 * sizeof(SDL_Surface));

    tmp_->w = w;
    tmp_->h = h;
    tmp_->rect.w = w;
    tmp_->rect.h = h;
    tmp_->rect.x = 0;
    tmp_->rect.y = 0;
    // 8位色图
    if (int_color == 8) {
        tmp_->type_color = 1;
        tmp_->Palette_ = (SDL_Palette *)calloc(1, sizeof(SDL_Palette));
        tmp_->Palette_->ncolor = 256;
        tmp_->Palette_->colors = (SDL_Color *)calloc(256, sizeof(SDL_Color));
        for (int i = 0; i < 256; i++) {
            tmp_->Palette_->colors[i].r = 0xff;
            tmp_->Palette_->colors[i].g = 0xff;
            tmp_->Palette_->colors[i].b = 0xff;
//            tmp_->Palette_->colors[i].a = 0xff;
        }

        tmp_->pitch = w;
        tmp_->pixels = (unsigned char *)malloc(w * h * sizeof(unsigned char));
        unsigned char *t = (unsigned char *)tmp_->pixels;
        if (tmp_->pixels != NULL) {
            for (int i = 0; i < w * h; i++) {
                t[i] = 0xff;
            }
            return tmp_;
        } else {
            return NULL;
        }
    }
//        uv_mutex_lock(&counter_mutex);
    // 32位色图
    if (int_color == 32) {
        tmp_->type_color = 4;
        tmp_->pitch = w * sizeof(uint32_t);
        tmp_->pixels = (uint32_t *)malloc(w * h * sizeof(uint32_t));
        uint32_t *t = (uint32_t *)tmp_->pixels;
        if (tmp_->pixels != NULL) {
            for (int i = 0; i < w * h; i++) {
                t[i] = 0xffff00ff;
            }
            return tmp_;
        } else {
            return NULL;
        }
    }
//        uv_mutex_unlock(&counter_mutex);
    return NULL;
}
// 根据提供的颜色填充矩形区域
void SDL_FillRect(SDL_Surface *tmp_face, SDL_Rect *rect, uint32_t color_) {
    // 当为8位色时
    if (tmp_face->type_color == 1) {
        uint8_t *buf = (uint8_t *)tmp_face->pixels;
        for (int y = 0; y < tmp_face->h; y++) {
            for (int x = 0; x < tmp_face->w; x++) {
                if (x >= rect->x && x <= rect->w && y >= rect->y && y <= rect->h) {
                    *buf++ = (uint8_t)color_;
                } else {
                    buf++;
                }
            }
        }
    }
//    uv_mutex_lock(&counter_mutex);
    // 当为32位色时
    if (tmp_face->type_color == 4) {
        uint32_t *buf = (uint32_t *)tmp_face->pixels;
        for (int y = 0; y < tmp_face->h; y++) {
            for (int x = 0; x < tmp_face->w; x++) {
                if (x >= rect->x && x <= rect->w && y >= rect->y && y <= rect->h) {
                    *buf++ = color_;
                } else {
                    buf++;
                }
            }
        }
    }

//    uv_mutex_unlock(&counter_mutex);
}

void SDL_UpdateRect(SDL_Surface *tmp_face, int x, int y, int w, int h) {
    uv_mutex_lock(&counter_mutex);

    uint32_t *t2 = (uint32_t *)tmp_face->pixels;

    uint32_t a = t2[2];
    // 当为32位色时
    if (tmp_face->type_color == 4) {
        SAMPLE_LOGI("显示颜色 32位 ");
        // 默认情况 参数全填0
        if (x == 0 && y == 0 && w == 0 && h == 0) {
            int dx, dy;

            dx = window_width / tmp_face->w;
            dy = window_height / tmp_face->h;

            uint32_t *tmp2 = (uint32_t *)tmp_face->pixels;

            if (tmp_face->pixels != NULL) {
                SAMPLE_LOGI("图像缓存设置成功！");
                // 从指定位置渲染图像
                for (int y_ = 0; y_ < window_height; y_++) {
                    for (int x_ = 0; x_ < window_width; x_++) {
                        if (x_ < dx * tmp_face->w && y_ < dy * tmp_face->h) {
                            *tmp_face_buf++ = tmp2[x_ / dx + (int)(y_ / dy) * tmp_face->w];
                        } else {
                            *tmp_face_buf++ = 0xff000000;
//                            SAMPLE_LOGE("0xff000000");
                        }
                    }
                }
            } else {
                SAMPLE_LOGE("内存访问失败");
            }
        } else {
            int dx, dy;

            dx = window_width / tmp_face->w;
            dy = window_height / tmp_face->h;
            uint32_t *tmp2 = (uint32_t *)tmp_face->pixels;
//            uint32_t *t3 = (uint32_t *)tmp_face->pixels;
            uint32_t *tmp_ = tmp_face_buf;

//            uint32_t a3 = t3[2];
            if (tmp_face->pixels != NULL) {
                SAMPLE_LOGI("图像缓存获取成功成功！");
                // 从指定位置渲染图像
                for (int y_ = y; y_ < window_height; y_++) {
                    for (int x_ = x; x_ < window_width; x_++) {
                        if (x_ < dx * tmp_face->w && y_ < dy * tmp_face->h) {
                            *tmp_++ = tmp2[x_ / dx + (int)(y_ / dy) * tmp_face->w];
                        } else {
                            *tmp_++ = 0xff000000;
                        }
                    }
                }
//                SAMPLE_LOGI("从指定位置开始的循环结束！！");
            } else {
                SAMPLE_LOGE("内存访问失败");
            }
        }
    }
    // 当为8位色时
    if (tmp_face->type_color == 1) {
        SAMPLE_LOGE("SDL_UpdateRect 方法未实现8位色方法，待补全");
    }
    uv_mutex_unlock(&counter_mutex);
}

void SDL_SoftStretch(SDL_Surface *gpScreen_1, SDL_Rect *dstrect, SDL_Surface *gpScreen_2, SDL_Rect *dstrectReal) {
    SAMPLE_LOGI("SDL_SoftStretch");
    if (dstrect == NULL) {
        dstrect = &gpScreen_1->rect;
    }

    if (dstrectReal == NULL) {
        dstrectReal = &gpScreen_2->rect;
    }

    // 需要颜色转换
    if (gpScreen_1->type_color == 1 && gpScreen_2->type_color == 4) {

        uint8_t *buf8 = (uint8_t *)gpScreen_1->pixels;
        uint32_t *buf32 = (uint32_t *)gpScreen_2->pixels;
        int x_2, y_2, dx, dy;
        // 计算偏移量
        dx = dstrectReal->x;
        dy = dstrectReal->y;
        uint32_t tmp_;
        SDL_Color t_color;
        for (int y = dstrect->y; y < dstrect->h; y++) {
            for (int x = dstrect->x; x < dstrect->w; x++) {
                // 获取偏移后的坐标值
                x_2 = dx + x;
                y_2 = dy + y;
                // 判断是否偏出绘图区域 超出区域的图像不做处理
                if (x_2 < gpScreen_2->w && y_2 < gpScreen_2->h) {
                    // 测试代码 判断颜色顺序
                    // buf32[x_2 + y_2 * gpScreen_2->w] = 0xff0000ff;
                    // 通过调色板进行颜色转换
                    t_color = gpScreen_1->Palette_->colors[buf8[x + y * gpScreen_1->w]];
                    tmp_ = (0xff << 8) + t_color.b;
                    tmp_ = (tmp_ << 8) + t_color.g;
                    tmp_ = (tmp_ << 8) + t_color.r;
                    buf32[x_2 + y_2 * gpScreen_2->w] = tmp_;
                }
            }
        }
    }

    // 不需要颜色转换
    if (gpScreen_1->type_color == 1 && gpScreen_2->type_color == 1) {
        uint8_t *buf8 = (uint8_t *)gpScreen_1->pixels;
        uint8_t *buf8_2 = (uint8_t *)gpScreen_2->pixels;
        int x_2, y_2, dx, dy;
        // 计算偏移量
        dx = dstrectReal->x;
        dy = dstrectReal->y;

        for (int y = dstrect->y; y < dstrect->h; y++) {
            for (int x = dstrect->x; x < dstrect->w; x++) {
                // 获取偏移后的坐标值
                x_2 = dx + x;
                y_2 = dy + y;
                // 判断是否偏出绘图区域 超出区域的图像不做处理
                if (x_2 < gpScreen_2->w && y_2 < gpScreen_2->h) {
                    buf8_2[x_2 + y_2 * gpScreen_2->w] = buf8[x + y * gpScreen_1->w];
                }
            }
        }
    }

    if (gpScreen_1->type_color == 4 && gpScreen_2->type_color == 4) {
        SAMPLE_LOGE("SDL_SoftStretch 方法未实现32位色拉伸32位色方法，待补全");
    }
}

void SDL_SetSurfacePalette(SDL_Surface *face, SDL_Palette *palette) {

    face->Palette_->ncolor = 256;
    for (int i = 0; i < 256; i++) {

        face->Palette_->colors[i] = palette->colors[i];
//        face->Palette_->colors[i].b = palette->colors[i].b;
//        face->Palette_->colors[i].r = palette->colors[i].r;
//        face->Palette_->colors[i].g = palette->colors[i].g;
    }
};
// 复制像素 返回-1失败 返回0 成功
int SDL_BlitSurface(SDL_Surface *gpScreen_1, const SDL_Rect *dstrect, SDL_Surface *gpScreen_2, SDL_Rect *dstrectReal) {


    if (dstrect == NULL) {
        dstrect = &gpScreen_1->rect;
    }

    if (dstrectReal == NULL) {
        dstrectReal = &gpScreen_2->rect;
    }
    // 不需要颜色转换
    if (gpScreen_1->type_color == 1 && gpScreen_2->type_color == 1) {
        uint8_t *buf8 = (uint8_t *)gpScreen_1->pixels;
        uint8_t *buf8_2 = (uint8_t *)gpScreen_2->pixels;
        int x_2, y_2, dx, dy;
        // 计算偏移量
        dx = dstrectReal->x;
        dy = dstrectReal->y;
        // 按目标区域的大小进行循环
        for (int y = 0; y < dstrectReal->h; y++) {
            for (int x = 0; x < dstrectReal->w; x++) {
                buf8_2[(x + dstrectReal->x) + (y + dstrectReal->y) * gpScreen_2->w] =
                    buf8[(x + dstrect->x) + (y + dstrect->y) * gpScreen_1->w];
            }
        }


//        for (int y = dstrect->y; y < (dstrect->h + dstrect->y); y++) {
//            for (int x = dstrect->x; x < (dstrect->w + dstrect->x); x++) {
//                // 获取偏移后的坐标值
//                x_2 = dx + x;
//                y_2 = dy + y;
//                // 判断是否偏出绘图区域 超出区域的图像不做处理
//                if (x_2 < gpScreen_2->w && y_2 < gpScreen_2->h) {
//                    buf8_2[x_2 + y_2 * gpScreen_2->w] = buf8[x + y * gpScreen_1->w];
//                }
//            }
//        }
        return 0;
    }
    SAMPLE_LOGE("SDL_BlitSurface 方法未实现除8位色->8位色以外的方法，待补全");
    return -1;
}