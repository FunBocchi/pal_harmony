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
  context = this.getUIContext();


  onPageShow(): void {
    window.getLastWindow(this.context.getHostContext()).then((data) => {
      // get window attribute
      let properties = data?.getWindowProperties();
      this.screenWidth = properties.windowRect.width;
      this.screenHeight = properties.windowRect.height;
      if (this.is_2in1) {
        this.XComponentWidth = this.screenWidth;
        this.XComponentHeight = this.screenHeight;
        // this.control_leavl = 2;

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
            Column() {
              Row() {
                Image($rawfile('1.png'))
                  .onTouch((event: TouchEvent) => {
                    switch (event.type) {
                      case TouchType.Down:
                        if (this.xComponentContext1) {
                          this.xComponentContext1.input(12, 1);
                        }
                        // console.log('按下');
                        break;
                      case TouchType.Up:
                        if (this.xComponentContext1) {
                          this.xComponentContext1.input(12, 0);
                        }
                        // console.log('抬起');
                        // 执行抬起后的逻辑（如提交操作）
                        break;
                    }
                  })
                  // .onClick(() => {
                  //   if (this.xComponentContext1) {
                  //     this.xComponentContext1.input(12, 1);
                  //   }
                  //   // if (this.xComponentContext2) {
                  //   //   this.xComponentContext2.register();
                  //   // }
                  // })
                  .width(this.arrow + "px")
                  .height(this.arrow + "px")
                Image($rawfile('2.png'))
                  .onTouch((event: TouchEvent) => {
                    switch (event.type) {
                      case TouchType.Down:
                        if (this.xComponentContext1) {
                          this.xComponentContext1.input(10, 1);
                        }
                        // console.log('按下');
                        break;
                      case TouchType.Up:
                        if (this.xComponentContext1) {
                          this.xComponentContext1.input(10, 0);
                        }
                        // console.log('抬起');
                        // 执行抬起后的逻辑（如提交操作）
                        break;
                    }
                  })
                  // .onClick(() => {
                  //   if (this.xComponentContext1) {
                  //     this.xComponentContext1.input(10, 1);
                  //   }
                  //   // if (this.xComponentContext2) {
                  //   //   this.xComponentContext2.unregister();
                  //   // }
                  // })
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
                        // console.log('抬起');
                        // 执行抬起后的逻辑（如提交操作）
                        break;
                    }
                  })
                  // .onClick(() => {
                  //   if (this.xComponentContext1) {
                  //     this.xComponentContext1.input(11, 1);
                  //   }
                  //   // if (this.xComponentContext2) {
                  //   //   this.xComponentContext2.unregister();
                  //   // }
                  // })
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
                        // console.log('抬起');
                        // 执行抬起后的逻辑（如提交操作）
                        break;
                    }
                  })
                  // .onClick(() => {
                  //   if (this.xComponentContext1) {
                  //     this.xComponentContext1.input(13, 1);
                  //   }
                  //   // if (this.xComponentContext2) {
                  //   //   this.xComponentContext2.unregister();
                  //   // }
                  // })
                  .width(this.arrow + "px")
                  .height(this.arrow + "px")
              }
            }
            .width("50%")
            .height("100%")
            .justifyContent(FlexAlign.End)
            .alignItems(HorizontalAlign.Start)

            // .translate({ x: 20 })
            // .rotate({ angle: 90, centerX: 80, centerY: 80 })
            // .alignItems()


            Column() {
              Image($rawfile('21.png'))
                .onTouch((event: TouchEvent) => {
                  switch (event.type) {
                    case TouchType.Down:
                      if (this.xComponentContext1) {
                        this.xComponentContext1.input(20, 1);
                      }
                      // console.log('按下');
                      break;
                    case TouchType.Up:
                      if (this.xComponentContext1) {
                        this.xComponentContext1.input(20, 0);
                      }
                      // console.log('抬起');
                      // 执行抬起后的逻辑（如提交操作）
                      break;
                  }
                })
                // .onClick(() => {
                //   if (this.xComponentContext1) {
                //     this.xComponentContext1.input(20, 1);
                //   }
                //   // if (this.xComponentContext2) {
                //   //   this.xComponentContext2.unregister();
                //   // }
                // })
                .width(this.arrow + "px")
                .height(this.arrow + "px")
              // .rotate({ angle: 90, centerX: 40, centerY: 40 })
              Image($rawfile('22.png'))
                .onTouch((event: TouchEvent) => {
                  switch (event.type) {
                    case TouchType.Down:
                      if (this.xComponentContext1) {
                        this.xComponentContext1.input(21, 1);
                      }
                      // console.log('按下');
                      break;
                    case TouchType.Up:
                      if (this.xComponentContext1) {
                        this.xComponentContext1.input(21, 0);
                      }
                      // console.log('抬起');
                      // 执行抬起后的逻辑（如提交操作）
                      break;
                  }
                })
                // .onClick(() => {
                //   if (this.xComponentContext1) {
                //     this.xComponentContext1.input(21, 1);
                //   }
                //   // if (this.xComponentContext2) {
                //   //   this.xComponentContext2.unregister();
                //   // }
                // })
                .width(this.arrow + "px")
                .height(this.arrow + "px")
              // .rotate({ angle: 90, centerX: 40, centerY: 40 })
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
              let sandboxPath = getContext().filesDir;
              if (this.xComponentContext1) {
                this.xComponentContext1.register(this.getUIContext().getHostContext()!.resourceManager, sandboxPath);
              }
              testNapi.startGame();
            })
            .width("640px")
            .height("400px")
            .scale({ x: this.XComponentWidth / 640, y: this.XComponentHeight / 400 })
            .backgroundColor(Color.White)
        }
        .height('100%')
        .zIndex(5)
        //背景图
        Image($rawfile("00.png"))
          .width('100%')    // 容器宽度
          .height('100%')      // 容器高度
          .objectFit(ImageFit.Fill) // 强制拉伸填满容器，忽略宽高比
          .zIndex(1)

      }

    }
  }
}