import { AbilityConstant, ConfigurationConstant, UIAbility, Want } from '@kit.AbilityKit';
import { hilog } from '@kit.PerformanceAnalysisKit';
import { window } from '@kit.ArkUI';
import { BusinessError, deviceInfo } from '@kit.BasicServicesKit';

const DOMAIN = 0x0000;

export default class EntryAbility extends UIAbility {
  onCreate(want: Want, launchParam: AbilityConstant.LaunchParam): void {
    this.context.getApplicationContext().setColorMode(ConfigurationConstant.ColorMode.COLOR_MODE_NOT_SET);
    hilog.info(DOMAIN, 'testTag', '%{public}s', 'Ability onCreate');
  }

  onWindowStageCreate(windowStage: window.WindowStage): void {
    hilog.info(DOMAIN, '[EntryAbility]', '%{public}s', 'Ability onWindowStageCreate');
    windowStage.loadContent('pages/Index', (err) => {
      if (err.code) {
        hilog.error(DOMAIN, 'testTag', 'Failed to load the content. Cause: %{public}s', JSON.stringify(err));
        return;
      }
      hilog.info(DOMAIN, 'testTag', 'Succeeded in loading the content.');
      // 设置沉浸式全屏
      const win = windowStage.getMainWindowSync()
      const deviceType = deviceInfo.deviceType
      if (canIUse('SystemCapability.Window.SessionManager')) {
        if (deviceType === '2in1') {
          win.maximize(window.MaximizePresentation.ENTER_IMMERSIVE_DISABLE_TITLE_AND_DOCK_HOVER)
        } else if (deviceType === 'phone' || deviceType === 'tablet') {
          win.setWindowLayoutFullScreen(true)
          win.setSpecificSystemBarEnabled('status', false)
          win.setSpecificSystemBarEnabled('navigationIndicator', false)
        } else {
          hilog.error(DOMAIN, '[EntryAbility]', 'Do not support this device type');
        }
      }

    });
  }
}