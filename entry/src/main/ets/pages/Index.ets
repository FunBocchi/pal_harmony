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

import { display, router } from '@kit.ArkUI';
import { KeyCode } from '@kit.InputKit';

@Entry
@Component
struct Index {
  private xComponentContext1: XComponentContext | undefined = undefined;
  private screenWidth = px2vp(display.getDefaultDisplaySync().width);
  private screenHeight = px2vp(display.getDefaultDisplaySync().height);

  build() {
    Column() {
      Stack() {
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
                    this.xComponentContext1.input(20, 2);
                  }
                  break;
                case KeyCode.KEYCODE_DPAD_DOWN: // 下
                  console.log('KEYCODE_DPAD_DOWN');
                  if (this.xComponentContext1) {
                    this.xComponentContext1.input(11, 4);
                  }
                  break;
                case KeyCode.KEYCODE_DPAD_UP: // 上
                  console.log('KEYCODE_DPAD_UP');
                  if (this.xComponentContext1) {
                    this.xComponentContext1.input(10, 2);
                  }
                  break;
                case KeyCode.KEYCODE_DPAD_LEFT: // 左
                  console.log('KEYCODE_DPAD_LEFT');
                  if (this.xComponentContext1) {
                    this.xComponentContext1.input(12, 4);
                  }
                  break;
                case KeyCode.KEYCODE_DPAD_RIGHT: // 右
                  console.log('KEYCODE_DPAD_RIGHT');
                  if (this.xComponentContext1) {
                    this.xComponentContext1.input(13, 4);
                  }
                  break;
                case KeyCode.KEYCODE_SPACE: // 空格键
                  console.log('KEYCODE_SPACE');
                  if (this.xComponentContext1) {
                    this.xComponentContext1.input(20, 2);
                  }
                  break;
                case KeyCode.KEYCODE_ESCAPE: // 取消
                  console.log('KEYCODE_ESCAPE');
                  if (this.xComponentContext1) {
                    this.xComponentContext1.input(21, 2);
                  }
                  break;
                case KeyCode.KEYCODE_A: // 取消
                  console.log('KEYCODE_A');
                  break;
              }
            }
          })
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
            // .width('640px')
            .rotate({ angle: 90 })
            // .scale({x:this.screenHeight*0.8/this.screenWidth,y:this.screenWidth/(this.screenHeight*0.8)})
            .scale({ x: this.screenHeight / this.screenWidth, y: this.screenWidth / (this.screenHeight) })

            .backgroundColor(Color.White)


        }.height('100%')
        Column() {
          Column() {
            Row() {
              Image($rawfile('1.png'))
                .onClick(() => {
                  if (this.xComponentContext1) {
                    this.xComponentContext1.input(12, 2);
                  }
                  // if (this.xComponentContext2) {
                  //   this.xComponentContext2.register();
                  // }
                })
                .width(80)
                .height(80)
              Image($rawfile('2.png'))
                .onClick(() => {
                  if (this.xComponentContext1) {
                    this.xComponentContext1.input(10, 4);
                  }
                  // if (this.xComponentContext2) {
                  //   this.xComponentContext2.unregister();
                  // }
                })
                .width(80)
                .height(80)
            }

            Row() {
              Image($rawfile('4.png'))
                .onClick(() => {
                  if (this.xComponentContext1) {
                    this.xComponentContext1.input(11, 4);
                  }
                  // if (this.xComponentContext2) {
                  //   this.xComponentContext2.unregister();
                  // }
                })
                .width(80)
                .height(80)

              Image($rawfile('3.png'))
                .onClick(() => {
                  if (this.xComponentContext1) {
                    this.xComponentContext1.input(13, 4);
                  }
                  // if (this.xComponentContext2) {
                  //   this.xComponentContext2.unregister();
                  // }
                })
                .width(80)
                .height(80)
            }
          }
          .width("100%")
          .translate({ x: 20 })
          .rotate({ angle: 90, centerX: 80, centerY: 80 })
          .alignItems(HorizontalAlign.Start)

          Blank()
          Row() {
            Image($rawfile('21.png'))
              .onClick(() => {
                if (this.xComponentContext1) {
                  this.xComponentContext1.input(20, 4);
                }
                // if (this.xComponentContext2) {
                //   this.xComponentContext2.unregister();
                // }
              })
              .width(80)
              .height(80)
              .rotate({ angle: 90, centerX: 40, centerY: 40 })
            Image($rawfile('22.png'))
              .onClick(() => {
                if (this.xComponentContext1) {
                  this.xComponentContext1.input(21, 4);
                }
                // if (this.xComponentContext2) {
                //   this.xComponentContext2.unregister();
                // }
              })
              .width(80)
              .height(80)
              .rotate({ angle: 90, centerX: 40, centerY: 40 })
          }
          .width("100%")
          .justifyContent(FlexAlign.Start)

        }
        .width("100%")
        .height("100%")
      }


      // [End display_sync_create_xcomponent]

      // [Start display_sync_start_and_stop_per_frame_callback]
      // Row() {
      //   Button('Start')
      //     .id('Start')
      //     .fontSize(14)
      //     .fontWeight(500)
      //     .margin({ bottom: 20, right: 6, left: 6 })
      //     .onClick(() => {
      //       let sandboxPath = getContext().filesDir;
      //       if (this.xComponentContext1) {
      //         this.xComponentContext1.register(this.getUIContext().getHostContext()!.resourceManager, sandboxPath);
      //       }
      //       // if (this.xComponentContext2) {
      //       //   this.xComponentContext2.register();
      //       // }
      //     })
      //
      //
      //     .width('30%')
      //     .height(40)
      //     .shadow(ShadowStyle.OUTER_DEFAULT_LG)
      //
      //   Button('Stop')
      //     .id('Stop')
      //     .fontSize(14)
      //     .fontWeight(500)
      //     .margin({ bottom: 20, left: 6 })
      //     .onClick(() => {
      //       if (this.xComponentContext1) {
      //         this.xComponentContext1.unregister();
      //       }
      //       // if (this.xComponentContext2) {
      //       //   this.xComponentContext2.unregister();
      //       // }
      //     })
      //     .width('30%')
      //     .height(40)
      //     .shadow(ShadowStyle.OUTER_DEFAULT_LG)
      //   // [End display_sync_start_and_stop_per_frame_callback]
      //
      // }
      // .width('100%')
      // .height('20%')

      // Row() {
      //
      //   Button('上')
      //     .id('01')
      //     .fontSize(14)
      //     .fontWeight(500)
      //     .margin({ bottom: 20, right: 6, left: 6 })
      //     .onClick(() => {
      //       if (this.xComponentContext1) {
      //         this.xComponentContext1.input(10, 2);
      //       }
      //       // if (this.xComponentContext2) {
      //       //   this.xComponentContext2.register();
      //       // }
      //     })
      //
      //     .width('15%')
      //     .height(40)
      //     .shadow(ShadowStyle.OUTER_DEFAULT_LG)
      //
      //   Button('下')
      //     .id('02')
      //     .fontSize(14)
      //     .fontWeight(500)
      //     .margin({ bottom: 20, left: 6 })
      //     .onClick(() => {
      //       if (this.xComponentContext1) {
      //         this.xComponentContext1.input(11, 4);
      //       }
      //       // if (this.xComponentContext2) {
      //       //   this.xComponentContext2.unregister();
      //       // }
      //     })
      //     .width('15%')
      //     .height(40)
      //     .shadow(ShadowStyle.OUTER_DEFAULT_LG)
      //
      //   Button('左')
      //     .id('03')
      //     .fontSize(14)
      //     .fontWeight(500)
      //     .margin({ bottom: 20, left: 6 })
      //     .onClick(() => {
      //       if (this.xComponentContext1) {
      //         this.xComponentContext1.input(12, 4);
      //       }
      //       // if (this.xComponentContext2) {
      //       //   this.xComponentContext2.unregister();
      //       // }
      //     })
      //     .width('15%')
      //     .height(40)
      //     .shadow(ShadowStyle.OUTER_DEFAULT_LG)
      //
      //   Button('右')
      //     .id('04')
      //     .fontSize(14)
      //     .fontWeight(500)
      //     .margin({ bottom: 20, left: 6 })
      //     .onClick(() => {
      //       if (this.xComponentContext1) {
      //         this.xComponentContext1.input(13, 4);
      //       }
      //       // if (this.xComponentContext2) {
      //       //   this.xComponentContext2.unregister();
      //       // }
      //     })
      //     .width('15%')
      //     .height(40)
      //     .shadow(ShadowStyle.OUTER_DEFAULT_LG)
      //   // [End display_sync_start_and_stop_per_frame_callback]
      //
      // }
      // .width('100%')
      // .height('10%')
      //
      // Row() {
      //   Button('')
      //     .defaultFocus(true) // 初始聚焦
      //     .onKeyEvent((event?: KeyEvent) => {
      //       if (!event) {
      //         return;
      //       }
      //       // 判断按键按下事件
      //       if (event.type === KeyType.Down) {
      //         // 通过keyCode识别具体按键
      //         switch (event.keyCode) {
      //           case KeyCode.KEYCODE_ENTER: // 回车键
      //             console.log('KEYCODE_ENTER');
      //             if (this.xComponentContext1) {
      //               this.xComponentContext1.input(20, 2);
      //             }
      //             break;
      //           case KeyCode.KEYCODE_DPAD_DOWN: // 下
      //             console.log('KEYCODE_DPAD_DOWN');
      //             if (this.xComponentContext1) {
      //               this.xComponentContext1.input(11, 4);
      //             }
      //             break;
      //           case KeyCode.KEYCODE_DPAD_UP: // 上
      //             console.log('KEYCODE_DPAD_UP');
      //             if (this.xComponentContext1) {
      //               this.xComponentContext1.input(10, 2);
      //             }
      //             break;
      //           case KeyCode.KEYCODE_DPAD_LEFT: // 左
      //             console.log('KEYCODE_DPAD_LEFT');
      //             if (this.xComponentContext1) {
      //               this.xComponentContext1.input(12, 4);
      //             }
      //             break;
      //           case KeyCode.KEYCODE_DPAD_RIGHT: // 右
      //             console.log('KEYCODE_DPAD_RIGHT');
      //             if (this.xComponentContext1) {
      //               this.xComponentContext1.input(13, 4);
      //             }
      //             break;
      //           case KeyCode.KEYCODE_SPACE: // 空格键
      //             console.log('KEYCODE_SPACE');
      //             if (this.xComponentContext1) {
      //               this.xComponentContext1.input(20, 2);
      //             }
      //             break;
      //           case KeyCode.KEYCODE_ESCAPE: // 取消
      //             console.log('KEYCODE_ESCAPE');
      //             if (this.xComponentContext1) {
      //               this.xComponentContext1.input(21, 2);
      //             }
      //             break;
      //           case KeyCode.KEYCODE_A: // 取消
      //             console.log('KEYCODE_A');
      //             break;
      //         }
      //       }
      //     })
      //   Button('确定')
      //     .id('11')
      //     .fontSize(14)
      //     .fontWeight(500)
      //     .margin({ bottom: 20, right: 6, left: 6 })
      //     .onClick(() => {
      //       if (this.xComponentContext1) {
      //         this.xComponentContext1.input(20, 2);
      //       }
      //       // if (this.xComponentContext2) {
      //       //   this.xComponentContext2.register();
      //       // }
      //     })
      //     .width('30%')
      //     .height(40)
      //     .shadow(ShadowStyle.OUTER_DEFAULT_LG)
      //
      //   Button('取消')
      //     .id('12')
      //     .fontSize(14)
      //     .fontWeight(500)
      //     .margin({ bottom: 20, left: 6 })
      //     .onClick(() => {
      //       if (this.xComponentContext1) {
      //         this.xComponentContext1.input(21, 4);
      //       }
      //       // if (this.xComponentContext2) {
      //       //   this.xComponentContext2.unregister();
      //       // }
      //     })
      //     .width('30%')
      //     .height(40)
      //     .shadow(ShadowStyle.OUTER_DEFAULT_LG)
      //
      //   // [End display_sync_start_and_stop_per_frame_callback]
      //
      // }
      // .width('100%')
      // .height('10%')
    }
  }
}