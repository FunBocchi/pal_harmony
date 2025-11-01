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
import { deviceInfo } from '@kit.BasicServicesKit';

@Entry
@Component
struct Index {
  private xComponentContext1: XComponentContext | undefined = undefined;
  @State screenWidth: number = 0;
  @State screenHeight: number = 0;
  @State is_2in1: boolean = false;
  @State XComponentWidth: number = 0;
  @State XComponentHeight: number = 0;
  @State arrow: number = 80;
  @State keysize: number = 80;

  context = this.getUIContext().getHostContext() as common.UIAbilityContext
  mainWindow: window.Window = this.context.windowStage.getMainWindowSync()

  aboutToAppear(): void {
    // 监听窗口大小变化事件 通过计算求出XComponent组件的实际尺寸，将320*200的游戏图像进行拉伸
    this.mainWindow.on('windowSizeChange', (size: Size) => {
      this.screenWidth = size.width;
      this.screenHeight = size.height;
      if (this.is_2in1) {
        this.XComponentWidth = this.screenWidth;
        this.XComponentHeight = this.screenHeight;

      } else {
        this.XComponentWidth = this.screenWidth * 0.6;
        this.XComponentHeight = this.screenHeight;
        this.arrow = this.screenWidth * 0.1
        this.keysize = this.arrow * 0.6
      }
    })
  }

  onPageShow(): void {
    //判断是否是2in1设备（有键盘）
    if (deviceInfo.deviceType === '2in1') {
      this.is_2in1 = true;
    }
    //通过计算求出XComponent组件的实际尺寸，将320*200的游戏图像进行拉伸
    window.getLastWindow(this.context).then((data) => {
      // get window attribute
      let properties = data?.getWindowProperties();
      this.screenWidth = properties.windowRect.width;
      this.screenHeight = properties.windowRect.height;
      if (this.is_2in1) {
        this.XComponentWidth = this.screenWidth;
        this.XComponentHeight = this.screenHeight;

      } else {
        this.XComponentWidth = this.screenWidth * 0.6;
        this.XComponentHeight = this.screenHeight;
        this.arrow = this.screenWidth * 0.1
        this.keysize = this.arrow * 0.6
      }

    });
  }

  build() {
    Column() {
      Stack() {
        Column() {
          //屏幕键盘开关
          Row() {
            Image($rawfile(this.is_2in1 ? 'key1.png' : 'key2.png'))
              .onClick(() => {
                this.is_2in1 = !this.is_2in1;
                if (this.is_2in1) {
                  this.XComponentWidth = this.screenWidth;
                  this.XComponentHeight = this.screenHeight;
                } else {
                  this.XComponentWidth = this.screenWidth * 0.6;
                  this.XComponentHeight = this.screenHeight;
                  this.arrow = this.screenWidth * 0.1
                  this.keysize = this.arrow * 0.6
                }
              })
              .width(this.keysize + "px")
              .height(this.keysize + "px")
          }
          .width("100%")
          .height("50%")
          .justifyContent(FlexAlign.End)
          .alignItems(VerticalAlign.Top)

          //屏幕键盘
          Row() {
            //按键倾斜45°是为了与游戏画面的人物移动方向保持一致 介意的可以设置旋转进行调整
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
                        // console.log('按下');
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
                        // console.log('按下');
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

            }
            .width("50%")
            .height("100%")
            .justifyContent(FlexAlign.End)
            .alignItems(HorizontalAlign.End)

          }
          .width("100%")
          .height("50%")
          .visibility(this.is_2in1 ? Visibility.Hidden : Visibility.Visible)
        }
        .width("100%")
        .height("100%")
        .zIndex(20)

        //接收键盘输入
        Button('')
          .defaultFocus(true) // 初始聚焦
          .onKeyEvent((event?: KeyEvent) => {
            if (!event) {
              return;
            }
            // 判断按键按下事件
            if (event.type === KeyType.Down) {
              // 通过keyCode识别具体按键
              switch (event.keyCode) {
                case KeyCode.KEYCODE_ENTER: // 回车键
                  console.log('KEYCODE_ENTER');
                  if (this.xComponentContext1) {
                    this.xComponentContext1.input(20, 1);
                  }
                  break;
                case KeyCode.KEYCODE_DPAD_DOWN: // 下
                  console.log('KEYCODE_DPAD_DOWN');
                  if (this.xComponentContext1) {
                    this.xComponentContext1.input(11, 1);
                  }
                  break;
                case KeyCode.KEYCODE_DPAD_UP: // 上
                  console.log('KEYCODE_DPAD_UP');
                  if (this.xComponentContext1) {
                    this.xComponentContext1.input(10, 1);
                  }
                  break;
                case KeyCode.KEYCODE_DPAD_LEFT: // 左
                  console.log('KEYCODE_DPAD_LEFT');
                  if (this.xComponentContext1) {
                    this.xComponentContext1.input(12, 1);
                  }
                  break;
                case KeyCode.KEYCODE_DPAD_RIGHT: // 右
                  console.log('KEYCODE_DPAD_RIGHT');
                  if (this.xComponentContext1) {
                    this.xComponentContext1.input(13, 1);
                  }
                  break;
                case KeyCode.KEYCODE_SPACE: // 空格键
                  console.log('KEYCODE_SPACE');
                  if (this.xComponentContext1) {
                    this.xComponentContext1.input(20, 1);
                  }
                  break;
                case KeyCode.KEYCODE_ESCAPE: // 取消
                  console.log('KEYCODE_ESCAPE');
                  if (this.xComponentContext1) {
                    this.xComponentContext1.input(21, 1);
                  }
                  break;
                case KeyCode.KEYCODE_A: // 围攻
                  console.log('KEYCODE_A');
                  break;
              }
            }

            // 判断按键按下事件
            if (event.type === KeyType.Up) {
              // 通过keyCode识别具体按键
              switch (event.keyCode) {
                case KeyCode.KEYCODE_ENTER: // 回车键
                  console.log('KEYCODE_ENTER');
                  if (this.xComponentContext1) {
                    this.xComponentContext1.input(20, 0);
                  }
                  break;
                case KeyCode.KEYCODE_DPAD_DOWN: // 下
                  console.log('KEYCODE_DPAD_DOWN');
                  if (this.xComponentContext1) {
                    this.xComponentContext1.input(11, 0);
                  }
                  break;
                case KeyCode.KEYCODE_DPAD_UP: // 上
                  console.log('KEYCODE_DPAD_UP');
                  if (this.xComponentContext1) {
                    this.xComponentContext1.input(10, 0);
                  }
                  break;
                case KeyCode.KEYCODE_DPAD_LEFT: // 左
                  console.log('KEYCODE_DPAD_LEFT');
                  if (this.xComponentContext1) {
                    this.xComponentContext1.input(12, 0);
                  }
                  break;
                case KeyCode.KEYCODE_DPAD_RIGHT: // 右
                  console.log('KEYCODE_DPAD_RIGHT');
                  if (this.xComponentContext1) {
                    this.xComponentContext1.input(13, 0);
                  }
                  break;
                case KeyCode.KEYCODE_SPACE: // 空格键
                  console.log('KEYCODE_SPACE');
                  if (this.xComponentContext1) {
                    this.xComponentContext1.input(20, 0);
                  }
                  break;
                case KeyCode.KEYCODE_ESCAPE: // 取消
                  console.log('KEYCODE_ESCAPE');
                  if (this.xComponentContext1) {
                    this.xComponentContext1.input(21, 0);
                  }
                  break;
                case KeyCode.KEYCODE_A: // 取消
                  console.log('KEYCODE_A');
                  break;
              }
            }
          })
          .zIndex(0)
        //主画面
        Row() {
          XComponent({
            id: 'xcomponentId_30',
            type: XComponentType.SURFACE,
            libraryname: 'entry'
          })
            .onLoad((xComponentContext) => {

              this.xComponentContext1 = xComponentContext as XComponentContext;
              let sandboxPath =this.context.filesDir;
              if (this.xComponentContext1) {
                this.xComponentContext1.register(this.context!.resourceManager, sandboxPath);
              }
              testNapi.startGame();
            })
            //320*200为游戏的原始尺寸 修改这部分数值会影响C++代码渲染画面造成黑边 建议不要修改
            .width("320px")
            .height("200px")
            .scale({ x: this.XComponentWidth / 320, y: this.XComponentHeight / 200 })
            .backgroundColor(Color.White)
        }
        .height('100%')
        .zIndex(5)
        //背景图 显示屏幕按键后会产生两侧白边，用来背景图来填充，美术好的可以进行替换
        Image($rawfile("00.png"))
          .width('100%')    // 容器宽度
          .height('100%')      // 容器高度
          .objectFit(ImageFit.Fill) // 强制拉伸填满容器，忽略宽高比
          .zIndex(1)

      }

    }
  }
}