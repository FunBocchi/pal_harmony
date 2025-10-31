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

import { display, router, window } from '@kit.ArkUI';
import { KeyCode } from '@kit.InputKit';
import { common } from '@kit.AbilityKit';


@Entry
@Component
struct Index {
  private xComponentContext1: XComponentContext | undefined = undefined;
  @State screenWidth: number = 0;
  @State screenHeight: number = 0;
  @State is_2in1: boolean = true;
  @State XComponentWidth: number = 0;
  @State XComponentHeight: number = 0;
  @State arrow: number = 80;
  @State keysize: number = 80;
  context = this.getUIContext().getHostContext() as common.UIAbilityContext
  mainWindow: window.Window = this.context.windowStage.getMainWindowSync()
  resMgr = this.context.resourceManager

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
    Column() {
      Stack() {
        //主画面
        XComponent({
          id: 'xcomponentId_30',
          type: XComponentType.SURFACE,
          libraryname: 'entry'
        })
          .onLoad((xComponentContext) => {
            // 加载完成，设置默认窗口大小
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
          .scale({ x: this.XComponentWidth / 1280, y: this.XComponentHeight / 800 })
          .backgroundColor(Color.White)
        Column() {
          //屏幕键盘
          Row() {
            Column() {
              Row() {
                Image($rawfile('1.png'))
                  .onTouch((event: TouchEvent) => {
                    switch (event.type) {
                      case TouchType.Down:
                        if (this.xComponentContext1) {
                          this.xComponentContext1.input(12, 1);
                        }
                        break;
                      case TouchType.Up:
                        if (this.xComponentContext1) {
                          this.xComponentContext1.input(12, 0);
                        }
                        break;
                    }
                  })
                  .width(this.arrow + "px")
                  .height(this.arrow + "px")
                Image($rawfile('2.png'))
                  .onTouch((event: TouchEvent) => {
                    switch (event.type) {
                      case TouchType.Down:
                        if (this.xComponentContext1) {
                          this.xComponentContext1.input(10, 1);
                        }
                        break;
                      case TouchType.Up:
                        if (this.xComponentContext1) {
                          this.xComponentContext1.input(10, 0);
                        }
                        break;
                    }
                  })
                  .width(this.arrow + "px")
                  .height(this.arrow + "px")
              }

              Row() {
                Image($rawfile('4.png'))
                  .onTouch((event: TouchEvent) => {
                    switch (event.type) {
                      case TouchType.Down:
                        if (this.xComponentContext1) {
                          this.xComponentContext1.input(11, 1);
                        }
                        break;
                      case TouchType.Up:
                        if (this.xComponentContext1) {
                          this.xComponentContext1.input(11, 0);
                        }
                        break;
                    }
                  })
                  .width(this.arrow + "px")
                  .height(this.arrow + "px")

                Image($rawfile('3.png'))
                  .onTouch((event: TouchEvent) => {
                    switch (event.type) {
                      case TouchType.Down:
                        if (this.xComponentContext1) {
                          this.xComponentContext1.input(13, 1);
                        }
                        break;
                      case TouchType.Up:
                        if (this.xComponentContext1) {
                          this.xComponentContext1.input(13, 0);
                        }
                        break;
                    }
                  })
                  .width(this.arrow + "px")
                  .height(this.arrow + "px")
              }
            }
            .width("50%")
            .height("100%")
            .justifyContent(FlexAlign.End)
            .alignItems(HorizontalAlign.Start)


            Column() {
              Image($rawfile('21.png'))
                .onTouch((event: TouchEvent) => {
                  switch (event.type) {
                    case TouchType.Down:
                      if (this.xComponentContext1) {
                        this.xComponentContext1.input(20, 1);
                      }
                      break;
                    case TouchType.Up:
                      if (this.xComponentContext1) {
                        this.xComponentContext1.input(20, 0);
                      }
                      break;
                  }
                })
                .width(this.arrow + "px")
                .height(this.arrow + "px")
              Image($rawfile('22.png'))
                .onTouch((event: TouchEvent) => {
                  switch (event.type) {
                    case TouchType.Down:
                      if (this.xComponentContext1) {
                        this.xComponentContext1.input(21, 1);
                      }
                      break;
                    case TouchType.Up:
                      if (this.xComponentContext1) {
                        this.xComponentContext1.input(21, 0);
                      }
                      break;
                  }
                })
                .width(this.arrow + "px")
                .height(this.arrow + "px")
            }
            .width("50%")
            .height("100%")
            .justifyContent(FlexAlign.End)
            .alignItems(HorizontalAlign.End)

          }
          .width("100%")
          .height("50%")
        }
        .width("100%")
        .height("100%")
      }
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
  }

  // 按键触发
  emitKeyEvent(key: number, isDown: 0 | 1) {
    this.xComponentContext1?.input(key, isDown);
  }

  // 设置画布大小
  setXComponentSurfaceRect(size: Size) {
    if (size.width / size.height > 1) { // 宽比高大
      this.XComponentWidth = size.height * 8 / 5;
      this.XComponentHeight = size.height;
    } else { // 高比宽大
      this.XComponentWidth = size.width;
      this.XComponentHeight = size.width * 5 / 8;
    }
  }
}