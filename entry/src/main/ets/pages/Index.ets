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
import { PAL_KEY } from '../constants/PalKey'
import { window } from '@kit.ArkUI';
import { KeyCode } from '@kit.InputKit';
import { common } from '@kit.AbilityKit';
import { deviceInfo } from '@kit.BasicServicesKit';


@Entry
@Component
struct Index {
  @State XComponentScale: number = 1; // XComponent 缩放比例
  @State virtualKeySize: number = 60; // 虚拟按键大小
  private readonly xComponentOriginSize: Size = { width: 1280, height: 800 }; // 记录 XComponent 原始大小
  private xComponentContext: XComponentContext | undefined = undefined; // XComponent 上下文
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
          const rect = this.mainWindow.getWindowProperties().windowRect
          this.setXComponentSurfaceRect(rect)
          // 设置资源管理器和沙箱地址
          this.xComponentContext = xComponentContext as XComponentContext;
          let sandboxPath = this.context.filesDir;
          this.xComponentContext?.register(this.resMgr, sandboxPath);
          // 开始渲染游戏
          testNapi.startGame();
        })
        .width(`${this.xComponentOriginSize.width}px`)
        .height(`${this.xComponentOriginSize.height}px`)
        .scale({ x: this.XComponentScale, y: this.XComponentScale })
      // 虚拟键盘, 只在手机和平板设备进行显示
      if (deviceInfo.deviceType === 'phone' || deviceInfo.deviceType === 'tablet') {
        Row() {
          Column({ space: 6 }) {
            Row({ space: 6 }) {
              Image($r('app.media.arrowTopLeft'))
                .onTouch((event: TouchEvent) => {
                  if (event.type === TouchType.Down) {
                    this.emitKeyEvent(PAL_KEY.kKeyLeft, true)
                  } else if (event.type === TouchType.Up) {
                    this.emitKeyEvent(PAL_KEY.kKeyLeft, false)
                  }
                })
                .width(this.virtualKeySize)
                .height(this.virtualKeySize)
                .hitTestBehavior(HitTestMode.Block)
              Image($r('app.media.arrowTopRight'))
                .onTouch((event: TouchEvent) => {
                  if (event.type === TouchType.Down) {
                    this.emitKeyEvent(PAL_KEY.kKeyUp, true)
                  } else if (event.type === TouchType.Up) {
                    this.emitKeyEvent(PAL_KEY.kKeyUp, false)
                  }
                })
                .width(this.virtualKeySize)
                .height(this.virtualKeySize)
                .hitTestBehavior(HitTestMode.Block)
            }

            Row({ space: 6 }) {
              Image($r('app.media.arrowBottomLeft'))
                .onTouch((event: TouchEvent) => {
                  if (event.type === TouchType.Down) {
                    this.emitKeyEvent(PAL_KEY.kKeyDown, true)
                  } else if (event.type === TouchType.Up) {
                    this.emitKeyEvent(PAL_KEY.kKeyDown, false)
                  }
                })
                .width(this.virtualKeySize)
                .height(this.virtualKeySize)
                .hitTestBehavior(HitTestMode.Block)

              Image($r('app.media.arrowBottomRight'))
                .onTouch((event: TouchEvent) => {
                  if (event.type === TouchType.Down) {
                    this.emitKeyEvent(PAL_KEY.kKeyRight, true)
                  } else if (event.type === TouchType.Up) {
                    this.emitKeyEvent(PAL_KEY.kKeyRight, false)
                  }
                })
                .width(this.virtualKeySize)
                .height(this.virtualKeySize)
                .hitTestBehavior(HitTestMode.Block)
            }
          }
          .justifyContent(FlexAlign.End)
          .alignItems(HorizontalAlign.Start)
          .rotate({ centerX: '50%', centerY: '50%', angle: -45 })

          Column() {
            Image($r('app.media.confirm'))
              .onTouch((event: TouchEvent) => {
                if (event.type === TouchType.Down) {
                  this.emitKeyEvent(PAL_KEY.kKeySearch, true)
                } else if (event.type === TouchType.Up) {
                  this.emitKeyEvent(PAL_KEY.kKeySearch, false)
                }
              })
              .width(this.virtualKeySize)
              .height(this.virtualKeySize)
              .hitTestBehavior(HitTestMode.Block)
            Image($r('app.media.cancel'))
              .onTouch((event: TouchEvent) => {
                if (event.type === TouchType.Down) {
                  this.emitKeyEvent(PAL_KEY.kKeyMenu, true)
                } else if (event.type === TouchType.Up) {
                  this.emitKeyEvent(PAL_KEY.kKeyMenu, false)
                }
              })
              .width(this.virtualKeySize)
              .height(this.virtualKeySize)
              .hitTestBehavior(HitTestMode.Block)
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
    .backgroundImage($r('app.media.gameBackgroundImage'))
    .backgroundImageSize(ImageSize.FILL)
    .onKeyEvent((event: KeyEvent) => {
      switch (event.keyCode) {
        case KeyCode.KEYCODE_DPAD_DOWN: // 下
          this.emitKeyEvent(PAL_KEY.kKeyDown, event.type === KeyType.Down);
          break;
        case KeyCode.KEYCODE_DPAD_UP: // 上
          this.emitKeyEvent(PAL_KEY.kKeyUp, event.type === KeyType.Down);
          break;
        case KeyCode.KEYCODE_DPAD_LEFT: // 左
          this.emitKeyEvent(PAL_KEY.kKeyLeft, event.type === KeyType.Down);
          break;
        case KeyCode.KEYCODE_DPAD_RIGHT: // 右
          this.emitKeyEvent(PAL_KEY.kKeyRight, event.type === KeyType.Down);
          break;
        case KeyCode.KEYCODE_ENTER:
        case KeyCode.KEYCODE_SPACE: // 调查、对话
          this.emitKeyEvent(PAL_KEY.kKeySearch, event.type === KeyType.Down);
          break;
        case KeyCode.KEYCODE_ESCAPE: // 菜单、取消
          this.emitKeyEvent(PAL_KEY.kKeyMenu, event.type === KeyType.Down);
          break;
        case KeyCode.KEYCODE_D: // 自动防御
          this.emitKeyEvent(PAL_KEY.kKeyDefend, event.type === KeyType.Down);
          break;
        case KeyCode.KEYCODE_R: // 重复上一回合的动作
          this.emitKeyEvent(PAL_KEY.kKeyRepeat, event.type === KeyType.Down);
          break;
        case KeyCode.KEYCODE_F: // 自动使用最强的法术攻击（如果真气不足则采用一般攻击）
          this.emitKeyEvent(PAL_KEY.kKeyForce, event.type === KeyType.Down);
          break;
        case KeyCode.KEYCODE_A: // 全员围攻（取消按ESC）
          this.emitKeyEvent(PAL_KEY.kKeyAuto, event.type === KeyType.Down);
          break;
        case KeyCode.KEYCODE_S: // 查看全员状态
          this.emitKeyEvent(PAL_KEY.kKeyStatus, event.type === KeyType.Down);
          break;
        case KeyCode.KEYCODE_W: // 投掷/使用装备
          this.emitKeyEvent(PAL_KEY.kKeyThrowItem, event.type === KeyType.Down);
          break;
        case KeyCode.KEYCODE_E: // 使用道具（如果道具不足则自动防御）
          this.emitKeyEvent(PAL_KEY.kKeyUseItem, event.type === KeyType.Down);
          break;
        case KeyCode.KEYCODE_Q: // 该回合全员逃跑/退出游戏
          this.emitKeyEvent(PAL_KEY.kKeyFlee, event.type === KeyType.Down);
          break;
        case KeyCode.KEYCODE_PAGE_UP: // 上一页
          this.emitKeyEvent(PAL_KEY.kKeyPgUp, event.type === KeyType.Down);
          break;
        case KeyCode.KEYCODE_PAGE_DOWN: // 下一页
          this.emitKeyEvent(PAL_KEY.kKeyPgDn, event.type === KeyType.Down);
          break;
      }
    })
  }

  // 按键触发
  emitKeyEvent(keyCode: PAL_KEY, isPress: boolean) {
    this.xComponentContext?.input(keyCode, isPress);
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