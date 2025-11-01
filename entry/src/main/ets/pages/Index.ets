/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
// [Start display_sync_create_xcomponent]
import testNapi from 'libentry.so';
import XComponentContext from '../interface/XComponentContext';

import { window } from '@kit.ArkUI';
import { KeyCode } from '@kit.InputKit';
import { common } from '@kit.AbilityKit';
import { deviceInfo } from '@kit.BasicServicesKit';


@Entry
@Component
struct Index {
  private readonly xComponentOriginSize: Size = { width: 1280, height: 800 }; // 记录 XComponent 原始大小
  private xComponentContext1: XComponentContext | undefined = undefined; // XComponent 上下文
  @State XComponentWidth: number = 0; // XComponent 宽度
  @State XComponentHeight: number = 0; // XComponent 高度
  @State XComponentScale: number = 1; // XComponent 缩放
  @State virtualKeySize: number = 60; // 虚拟按键大小
  private context = this.getUIContext().getHostContext() as common.UIAbilityContext; // 上下文对象
  private mainWindow: window.Window = this.context.windowStage.getMainWindowSync(); // 主窗口
  private resMgr = this.context.resourceManager; // 资源管理器

  aboutToAppear() {
    // 监听窗口大小变化事件
    this.mainWindow.on('windowSizeChange', (size: Size) => {
      this.setXComponentSurfaceRect(size)
    })
  }

  aboutToDisappear() {
    this.mainWindow.off('windowSizeChange')
  }

  build() {
    Stack() {
      //主画面
      XComponent({
        id: 'xcomponentId_30',
        type: XComponentType.SURFACE,
        libraryname: 'entry'
      })
        .onLoad((xComponentContext) => {
          // 加载完成，设置默认窗口大小
          const avoidArea = this.mainWindow.getWindowAvoidArea(window.AvoidAreaType.TYPE_SYSTEM)
          console.log(`窗口的大小为" ${JSON.stringify(avoidArea)}`)
          const rect = this.mainWindow.getWindowProperties().windowRect
          this.setXComponentSurfaceRect(rect)
          // 设置资源管理器和沙箱地址
          this.xComponentContext1 = xComponentContext as XComponentContext;
          let sandboxPath = this.context.filesDir;
          this.xComponentContext1?.register(this.resMgr, sandboxPath);
          // 开始渲染游戏
          testNapi.startGame();
        })
        .width("1280px")
        .height("800px")
        .scale({ x: this.XComponentScale, y: this.XComponentScale })
      // 虚拟键盘, 只在手机和平板设备进行显示
      if (deviceInfo.deviceType === 'phone' || deviceInfo.deviceType === 'tablet') {
        Row() {
          Column({ space: 6 }) {
            Row({ space: 6 }) {
              Image($rawfile('1.png'))
                .onTouch((event: TouchEvent) => {
                  if (event.type === TouchType.Down) {
                    this.emitKeyEvent(12, 1)
                  } else if (event.type === TouchType.Up) {
                    this.emitKeyEvent(12, 0)
                  }
                })
                .width(this.virtualKeySize)
                .height(this.virtualKeySize)
              Image($rawfile('2.png'))
                .onTouch((event: TouchEvent) => {
                  if (event.type === TouchType.Down) {
                    this.emitKeyEvent(10, 1)
                  } else if (event.type === TouchType.Up) {
                    this.emitKeyEvent(10, 0)
                  }
                })
                .width(this.virtualKeySize)
                .height(this.virtualKeySize)
            }

            Row({ space: 6 }) {
              Image($rawfile('4.png'))
                .onTouch((event: TouchEvent) => {
                  if (event.type === TouchType.Down) {
                    this.emitKeyEvent(11, 1)
                  } else if (event.type === TouchType.Up) {
                    this.emitKeyEvent(11, 0)
                  }
                })
                .width(this.virtualKeySize)
                .height(this.virtualKeySize)

              Image($rawfile('3.png'))
                .onTouch((event: TouchEvent) => {
                  if (event.type === TouchType.Down) {
                    this.emitKeyEvent(13, 1)
                  } else if (event.type === TouchType.Up) {
                    this.emitKeyEvent(13, 0)
                  }
                })
                .width(this.virtualKeySize)
                .height(this.virtualKeySize)
            }
          }
          .justifyContent(FlexAlign.End)
          .alignItems(HorizontalAlign.Start)
          .rotate({ centerX: '50%', centerY: '50%', angle: -45 })


          Column() {
            Image($rawfile('21.png'))
              .onTouch((event: TouchEvent) => {
                if (event.type === TouchType.Down) {
                  this.emitKeyEvent(20, 1)
                } else if (event.type === TouchType.Up) {
                  this.emitKeyEvent(20, 0)
                }
              })
              .width(this.virtualKeySize)
              .height(this.virtualKeySize)
            Image($rawfile('22.png'))
              .onTouch((event: TouchEvent) => {
                if (event.type === TouchType.Down) {
                  this.emitKeyEvent(21, 1)
                } else if (event.type === TouchType.Up) {
                  this.emitKeyEvent(21, 0)
                }
              })
              .width(this.virtualKeySize)
              .height(this.virtualKeySize)
          }
          .justifyContent(FlexAlign.End)
          .alignItems(HorizontalAlign.End)

        }
        .width("100%")
        .height("100%")
        .padding(40)
        .justifyContent(FlexAlign.SpaceBetween)
        .alignItems(VerticalAlign.Bottom)
      }
    }
    .width('100%')
    .height('100%')
    .backgroundImage($rawfile("00.png"))
    .backgroundImageSize(ImageSize.FILL)
    .onKeyEvent((event: KeyEvent) => {
      // 判断按键按下事件
      if (event.type === KeyType.Down) {
        // 通过 keyCode 映射具体按键
        switch (event.keyCode) {
          case KeyCode.KEYCODE_ENTER: // 回车键
            this.emitKeyEvent(20, event.type === KeyType.Down ? 1 : 0);
            break;
          case KeyCode.KEYCODE_DPAD_DOWN: // 下
            this.emitKeyEvent(11, event.type === KeyType.Down ? 1 : 0);
            break;
          case KeyCode.KEYCODE_DPAD_UP: // 上
            this.emitKeyEvent(10, event.type === KeyType.Down ? 1 : 0);
            break;
          case KeyCode.KEYCODE_DPAD_LEFT: // 左
            this.emitKeyEvent(12, event.type === KeyType.Down ? 1 : 0);
            break;
          case KeyCode.KEYCODE_DPAD_RIGHT: // 右
            this.emitKeyEvent(13, event.type === KeyType.Down ? 1 : 0);
            break;
          case KeyCode.KEYCODE_SPACE: // 空格键
            this.emitKeyEvent(20, event.type === KeyType.Down ? 1 : 0);
            break;
          case KeyCode.KEYCODE_ESCAPE: // 取消
            this.emitKeyEvent(21, event.type === KeyType.Down ? 1 : 0);
            break;
          case KeyCode.KEYCODE_A: // 围攻
            console.log('KEYCODE_A');
            break;
        }
      }
    })
  }

  // 按键触发
  emitKeyEvent(key: number, isDown: 0 | 1) {
    this.xComponentContext1?.input(key, isDown);
  }

  // 设置画布大小
  setXComponentSurfaceRect(size: Size) {
    // 计算宽和高的缩放
    const widthScale = size.width / this.xComponentOriginSize.width;
    const heightScale = size.height / this.xComponentOriginSize.height;
    // 获取缩放中较小的用于真实缩放
    this.XComponentScale = Math.min(widthScale, heightScale)
  }
}