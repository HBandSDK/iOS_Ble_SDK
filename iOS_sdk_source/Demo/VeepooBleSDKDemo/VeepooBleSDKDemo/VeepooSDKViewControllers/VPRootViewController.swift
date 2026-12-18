//
//  VPRootViewController.swift
//  VeepooBleSDKDemo
//
//  Created by 张冲 on 17/2/16.
//  Copyright © 2017年 zc.All rights reserved.
//

import UIKit
import SnapKit

//动态获取命名空间(CFBundleExecutable这个键对应的值就是项目名称,也就是命名空间)
let nameSpace = Bundle.main.infoDictionary!["CFBundleExecutable"] as! String

class VPRootViewController: UIViewController {

    //先初始化VPBleCentralManage
    let veepooBleManager: VPBleCentralManage = VPBleCentralManage.sharedBleManager()

    /// 主界面下边按钮的子控制器（顺序与功能按钮网格一一对应：tag-1 为数组下标）
    let controllers = [//2.2.121.x 新增演示页（V3 数据读取）：固定在首位，其他功能顺移
                       "VPV3DataReadController",
                       "VPTestHeartController",
                       "VPTestBloodController",
                       "VPTestOxygenController",
                       "VPTestFatigueController",
                       "VPTestSleepController",
                       "VPTestStepController",
                       "VPMessageRemindViewController",
                       "VPBaseFunctionRemindController",
                       "VPDFUController" ,
                       "VPOterFunctionSettingController",
                       "VPPTTTestController",
                       "VPSOSViewController"]

    // MARK: - 界面元素（原 VPRootViewController.xib 已迁移为 SnapKit 代码布局）

    /// 顶部-扫描设备按钮
    lazy var vpScanDeviceButton: UIButton = self.makeTopButton(title: "设备扫描", enabled: true)

    /// 顶部-断开连接按钮（与Xib一致：初始不可用，连接成功后启用）
    lazy var vpDisconnectDeviceButton: UIButton = self.makeTopButton(title: "断开连接", enabled: false)

    /// 设备名称
    lazy var vpDeviceNameLabel: UILabel = self.makeInfoLabel("设备名称:")
    /// MAC地址
    lazy var vpDeviceAddressLabel: UILabel = self.makeInfoLabel("MAC地址:")
    /// 固件版本
    lazy var vpDeviceVersionLabel: UILabel = self.makeInfoLabel("固件版本:")
    /// 电池电压
    lazy var vpDeviceBatteryLevelLabel: UILabel = self.makeInfoLabel("电池电压:")
    /// 实时步数
    lazy var vpDeviceCurrentStepLabel: UILabel = self.makeInfoLabel("实时步数:")

    /// demo的版本
    let AppVersion: String = Bundle.main.object(forInfoDictionaryKey: "CFBundleShortVersionString") as! String

    /// 获取实时计步的定时器
    var stepTimer: Timer!

//    let curveView: VPOxygenAnalysisSectionFourView = VPAnalysisViewFactory.createSectionFourView()

    override func touchesBegan(_ touches: Set<UITouch>, with event: UIEvent?) {
//        curveView.showType = 0;
//        curveView.update(withConnectState: true)
//        curveView.frame = CGRect(x: 0, y: 150, width: Width, height: 100)
//        self.view.addSubview(curveView)
    }

    override func viewDidLoad() {
        super.viewDidLoad()
        self.title = "VeepooBleSDK" + String(VeepooBleSDKVersion)//sdk的版本
        self.navigationController?.navigationBar.isTranslucent = false
        if #available(iOS 13.0, *) {
            let appearance = UINavigationBarAppearance.init()
            appearance.backgroundColor = .white
            self.navigationController?.navigationBar.standardAppearance = appearance
            self.navigationController?.navigationBar.scrollEdgeAppearance = appearance
        }
        //设置导航栏上的UI
        self.setRootViewControllerNaviItemUI()

        //搭建主界面布局（原Xib布局已迁移为SnapKit代码布局）
        self.setupUI()

        VPBleCentralManage.sharedBleManager().isLogEnable = true
//        VPBleCentralManage.sharedBleManager()?.automaticConnection = false
        //从2.0之后，要多加一步操作,下边两句任选其一，第一个是已经封装了SDK的，第二种是没有封装到数据库的，优点是自己对数据进行操作比较灵活
        VPBleCentralManage.sharedBleManager().peripheralManage = VPPeripheralManage.shareVPPeripheralManager()
//        VPBleCentralManage.sharedBleManager().peripheralManage = VPPeripheralV3Manage.shareVPPeripheralManager()

        //监听手机系统蓝牙状态改变
        veepooBleManager.vpBleCentralManageChangeBlock = {[weak self](centralManagerState: VPCentralManagerState) -> Void
            in
            switch centralManagerState {
            case .poweredOff: //系统蓝牙关闭
                _ = AppDelegate.showHUD(message: "检测到系统蓝牙关闭", hudModel: MBProgressHUDModeText, showView: self!.view)
            case .poweredOn://系统蓝牙打开
                _ = AppDelegate.showHUD(message: "检测到系统蓝牙打开", hudModel: MBProgressHUDModeText, showView: self!.view)
            case .unknown://未知
                _ = AppDelegate.showHUD(message: "未检测到系统蓝牙状态", hudModel: MBProgressHUDModeText, showView: self!.view)
            default:
                _ = AppDelegate.showHUD(message: "其他情况", hudModel: MBProgressHUDModeText, showView: self!.view)
            }
        }


        //监听设备连接状态改变
        veepooBleManager.vpBleConnectStateChangeBlock = {[weak self](deviceConnectState: VPDeviceConnectState) -> Void
            in
            switch deviceConnectState {
            case .connectStateDisConnect: //断开连接
                print(">> vpBleConnectStateChangeBlock 断开连接")
                self!.deviceDidDisConnect()
            case .connectStateConnecting: //连接中
                print(">> vpBleConnectStateChangeBlock 连接中")
            case .connectStateConnect://连接成功
                print(">> vpBleConnectStateChangeBlock 连接成功")
                _ = AppDelegate.showHUD(message: "连接成功", hudModel: MBProgressHUDModeText, showView: self!.view)
            case .connectStateVerifyPasswordSuccess://验证密码成功
                print(">> vpBleConnectStateChangeBlock 验证密码成功")
                _ = AppDelegate.showHUD(message: "验证密码成功", hudModel: MBProgressHUDModeText, showView: self!.view)
                self!.deviceVerifyPasswordSuccessful()
            case .connectStateVerifyPasswordFailure://验证密码失败
                print(">> vpBleConnectStateChangeBlock 验证密码失败")
                _ = AppDelegate.showHUD(message: "验证密码失败", hudModel: MBProgressHUDModeText, showView: self!.view)
            case .discoverNewUpdateFirm://发现新固件
                //可以给出用户弹窗询问用户是否前去升级，先判断是否还在连接
                _ = AppDelegate.showHUD(message: "发现新固件", hudModel: MBProgressHUDModeText, showView: self!.view)
            case .connectStateTimeout:// 连接超时
                _ = AppDelegate.showHUD(message: "连接超时", hudModel: MBProgressHUDModeText, showView: self!.view)
            case .confirmStateTimeout:
                _ = AppDelegate.showHUD(message: "设备确认超时", hudModel: MBProgressHUDModeText, showView: self!.view)
            }
        }
        VPPeripheralManage.shareVPPeripheralManager()?.receiveDeviceSOSCommand = {() -> Void in
            print("sos")
        }

        // BT连接状态监听，仅支持双模芯片
        VPPeripheralManage.shareVPPeripheralManager()?.vpbtConnectStateChangeBlock = {(btState: VPDeviceBTState, btSwitchOpen:Bool , mediaSwitch: Bool) -> Void
            in
            switch btState {
            case .disConnect:
                print("BT未连接\(mediaSwitch)")
            case .connected:
                print("BT已连接\(mediaSwitch)")
            case .advertising:
                print("BT广播中\(mediaSwitch)")
            default:
                break
            }
        }
        // 开启设备BT开关，会触发连接，如果未与系统配对，则会触发系统配对
//        veepooBleManager.peripheralManage.veepooSDK_openDeviceBTSwitch()
    }

    override func viewWillAppear(_ animated: Bool) {
        super.viewWillAppear(animated)
        startRealTimeStep()
    }

    override func viewWillDisappear(_ animated: Bool) {
        super.viewWillDisappear(animated)
        DestroyStepTimer()
    }

    /// 创建navi的item
    func setRootViewControllerNaviItemUI() {
        let rightNaviButton: UIButton = UIButton(type: .custom)
        rightNaviButton.frame = CGRect(x: 0, y: 0, width: 40, height: 38)
        rightNaviButton.setTitle("V" + AppVersion, for: .normal)
        rightNaviButton.setTitleColor(UIColor.black, for: .normal)
        navigationItem.rightBarButtonItem = UIBarButtonItem(customView: rightNaviButton)

        let textLabel = UILabel(frame: CGRect(x: 0, y: 0, width: 100, height: 100))
        textLabel.backgroundColor = UIColor.red
        textLabel.zc_x = 200
        textLabel.zc_y = 200
        textLabel.zc_width = 50
        textLabel.zc_height = 50
        textLabel.zc_centerX = 50
        textLabel.zc_centerY = 300
//        view.addSubview(textLabel)

    }

    // MARK: - 布局搭建（约束与原Xib一致）

    /// 搭建主界面：顶部扫描/断开按钮 → 设备信息面板 → 功能按钮网格（6行4列）→ 新增演示页按钮
    func setupUI() {
        view.backgroundColor = UIColor(red: 0.8, green: 0.8, blue: 0.8, alpha: 1)

        //顶部：设备扫描/断开连接（高44，左右各10，等宽，间距10）
        view.addSubview(vpScanDeviceButton)
        view.addSubview(vpDisconnectDeviceButton)
        //这两个按钮的点击事件原由 XIB connections 提供（enterScanDeviceController:/disconnectDeviceAction:），
        //XIB→SnapKit 迁移时未随布局一并补上，此处补回
        vpScanDeviceButton.addTarget(self, action: #selector(enterScanDeviceController(_:)), for: .touchUpInside)
        vpDisconnectDeviceButton.addTarget(self, action: #selector(disconnectDeviceAction(_:)), for: .touchUpInside)
        vpScanDeviceButton.snp.makeConstraints { make in
            make.top.equalTo(view.safeAreaLayoutGuide).offset(15)
            make.leading.equalToSuperview().offset(10)
            make.height.equalTo(44)
        }
        vpDisconnectDeviceButton.snp.makeConstraints { make in
            make.top.height.equalTo(vpScanDeviceButton)
            make.leading.equalTo(vpScanDeviceButton.snp.trailing).offset(10)
            make.width.equalTo(vpScanDeviceButton)
            make.trailing.equalToSuperview().offset(-10)
        }

        //设备信息面板（白底，高155，左右各10，与顶部按钮间距10）
        let messageView = UIView()
        messageView.backgroundColor = .white
        view.addSubview(messageView)
        messageView.snp.makeConstraints { make in
            make.top.equalTo(vpDisconnectDeviceButton.snp.bottom).offset(10)
            make.leading.equalToSuperview().offset(10)
            make.trailing.equalToSuperview().offset(-10)
            make.height.equalTo(155)
        }

        //面板内5行信息label（高25，上边距5，行间距5，左右各10）
        let infoLabels = [vpDeviceNameLabel, vpDeviceAddressLabel, vpDeviceVersionLabel, vpDeviceBatteryLevelLabel, vpDeviceCurrentStepLabel]
        for (index, label) in infoLabels.enumerated() {
            messageView.addSubview(label)
            label.snp.makeConstraints { make in
                make.leading.equalToSuperview().offset(10)
                make.trailing.equalToSuperview().offset(-10)
                make.height.equalTo(25)
                if index == 0 {
                    make.top.equalToSuperview().offset(5)
                } else {
                    make.top.equalTo(infoLabels[index - 1].snp.bottom).offset(5)
                }
            }
        }

        //功能按钮：4列等宽网格（列距10，行距10，高44，左右各10），全部按钮按顺序连续排布，不留空位
        //前13个（tag 1-13）走通用反射入口 enterDetailedFunctionViewControllerAction
        //（2.2.118.x V3读取 固定在首位：tag 1，其余功能顺移）；其余为独立入口（tag不参与分发）
        let tagButtons = [
            makeGridButton("V3读取", tag: 1),
            makeGridButton("心率", tag: 2),
            makeGridButton("血压", tag: 3),
            makeGridButton("血氧", tag: 4),
            makeGridButton("疲劳度", tag: 5),
            makeGridButton("睡眠", tag: 6),
            makeGridButton("计步", tag: 7),
            makeGridButton("信息提醒", tag: 8),
            makeGridButton("基本开关", tag: 9),
            makeGridButton("固件升级", tag: 10),
            makeGridButton("其他功能", tag: 11),
            makeGridButton("PTT", tag: 12),
            makeGridButton("联定制", tag: 13),
        ]
        let extraButtons = [
            makeGridButton("G15广播包", tag: 12, font: .systemFont(ofSize: 13), action: #selector(enterG15AdvertisementTestController(_:))),
            makeGridButton("血糖", tag: 12, font: .systemFont(ofSize: 13), action: #selector(enterBloodGlucoseTestController(_:))),
            makeGridButton("自扫描", tag: 12, font: .systemFont(ofSize: 13), action: #selector(enterSelfScanDeviceController(_:))),
            makeGridButton("手环运动", tag: 12, font: .systemFont(ofSize: 13), action: #selector(enterDeviceSportController(_:))),
            makeGridButton("多导心电", tag: 12, font: .systemFont(ofSize: 14), action: #selector(enterECGMultiLeadController(_:))),
            makeGridButton("测量间隔", tag: 12, font: .systemFont(ofSize: 14), action: #selector(enterAutoMonitSwitchVC(_:))),
            makeGridButton("手动测量", tag: 12, font: .systemFont(ofSize: 14), action: #selector(enterManualTestVC(_:))),
            makeGridButton("导出日志", tag: 12, font: .systemFont(ofSize: 14), action: #selector(exportLogsAction(_:))),
            makeGridButton("HRV", tag: 12, font: .systemFont(ofSize: 14), action: #selector(checkHRVDBData(_:))),
        ]
        tagButtons.forEach {
            $0.addTarget(self, action: #selector(enterDetailedFunctionViewControllerAction(_:)), for: .touchUpInside)
        }

        //按每行4个切块连续排布（末行不满时保持列宽）
        let allButtons = tagButtons + extraButtons
        var gridRows: [[UIButton]] = []
        for offset in stride(from: 0, to: allButtons.count, by: 4) {
            gridRows.append(Array(allButtons[offset..<min(offset + 4, allButtons.count)]))
        }
        for (rowIndex, row) in gridRows.enumerated() {
            for (columnIndex, button) in row.enumerated() {
                view.addSubview(button)
                button.snp.makeConstraints { make in
                    make.height.equalTo(44)
                    if columnIndex == 0 {
                        make.leading.equalToSuperview().offset(10)
                        if rowIndex == 0 {
                            make.top.equalTo(messageView.snp.bottom).offset(10)
                        } else {
                            make.top.equalTo(gridRows[rowIndex - 1][0].snp.bottom).offset(10)
                            //与首行按钮等宽（不满一行的末行按钮保持列宽，不会被拉伸）
                            make.width.equalTo(gridRows[0][0])
                        }
                    } else {
                        make.top.equalTo(row[0])
                        make.leading.equalTo(row[columnIndex - 1].snp.trailing).offset(10)
                        make.width.equalTo(row[0])
                    }
                    //满行的最后一个按钮撑到右边缘；不满行保持列宽
                    if row.count == gridRows[0].count && columnIndex == row.count - 1 {
                        make.trailing.equalToSuperview().offset(-10)
                    }
                }
            }
        }
    }

    /// 顶部深灰色按钮
    private func makeTopButton(title: String, enabled: Bool) -> UIButton {
        let button = UIButton(type: .system)
        button.setTitle(title, for: .normal)
        button.backgroundColor = UIColor(red: 0.2666666667, green: 0.2666666667, blue: 0.2666666667, alpha: 1)
        //深灰背景配白字，避免系统默认蓝色文字在灰底上看不清
        button.setTitleColor(.white, for: .normal)
        button.setTitleColor(UIColor.white.withAlphaComponent(0.4), for: .disabled)
        button.isEnabled = enabled
        return button
    }

    /// 设备信息面板label（与Xib一致：system 17，Default Label Color深色模式自适应）
    private func makeInfoLabel(_ text: String) -> UILabel {
        let label = UILabel()
        label.text = text
        label.font = .systemFont(ofSize: 17)
        if #available(iOS 13.0, *) {
            label.textColor = .label
        }
        return label
    }

    /// 功能网格按钮（tag与controllers数组对应：tag-1为数组下标；第4~6行各按钮传独立action）
    private func makeGridButton(_ title: String, tag: Int, font: UIFont? = nil, action: Selector? = nil) -> UIButton {
        let button = UIButton(type: .system)
        button.setTitle(title, for: .normal)
        button.tag = tag
        button.backgroundColor = UIColor(red: 0.5333333333, green: 0.5333333333, blue: 0.5333333333, alpha: 1)
        //中灰背景配白字，避免系统默认蓝色文字在灰底上看不清
        button.setTitleColor(.white, for: .normal)
        button.titleLabel?.font = font
        if let action = action {
            button.addTarget(self, action: action, for: .touchUpInside)
        }
        return button
    }

    /// 设备验证密码成功后的操作
    func deviceVerifyPasswordSuccessful() {//设备验证密码成功

        if VPBleCentralManage.sharedBleManager().vpBleDFUConnectStateChangeBlock != nil {//正在固件升级，自己也可以加判断条件
            print("进入固件升级模式了")
            return
        }
        //验证密码之后如果不是在DFU模式，第一步一定要先同步一下信息，最主要的是身高，同时App端修改个人信息后也一定要同步给设备，设置成功后在做其他事情，也可以像下方这么写，因为一定会设置成功
        VPPeripheralManage.shareVPPeripheralManager().veepooSDKSynchronousPersonalInformation(withStature: 175, weight: 60, birth: 1995, sex: 0, targetStep: 10000) { (settingResult) in

        }
        // 或者用下方的接口，可以设置目标睡眠
//        let personalInfo:VPSyncPersonalInfo = .init()
//        personalInfo.sex = 0
//        personalInfo.weight = 60
//        personalInfo.status = 175
//        personalInfo.age = 23
//        personalInfo.targetStep = 10000
//        personalInfo.targetSleepDuration = (8 * 60)
//        VPPeripheralManage.shareVPPeripheralManager().veepooSDKSynchronousPersonalInformation(personalInfo, result: nil)

        _ = navigationController?.popViewController(animated: true)
        vpDisconnectDeviceButton.isEnabled = true
        vpDeviceNameLabel.text = "设备名称:" + veepooBleManager.peripheralModel.deviceName

        vpDeviceAddressLabel.text = "MAC地址:" + veepooBleManager.peripheralModel.deviceAddress

        vpDeviceVersionLabel.text = "固件版本:" + veepooBleManager.peripheralModel.deviceVersion + "-" + String(veepooBleManager.peripheralModel.deviceNumber)

//        veepooBleManager.peripheralManage.veepooSDKReadDeviceBatteryPower { (batteryLevel) in
//            weakSelf.vpDeviceBatteryLevelLabel.text = "电池电压:" + String(batteryLevel)
//        }

//        veepooBleManager.peripheralManage.veepooSDKReadDeviceBatteryInfo { [weak self]isPercent, percenTypeIsLowBat, battery in
//            let str = isPercent ? "电量" : "电压"
//            let percentSign = isPercent ? "%" : ""
//            self?.vpDeviceBatteryLevelLabel.text = "电池" + str + ":" + String(battery) + percentSign
//        }

        veepooBleManager.peripheralManage.veepooSDKReadDeviceBatteryAndChargeInfo { [weak self]isPercent, chargeState, percenTypeIsLowBat, battery in
            let str = isPercent ? "电量" : "电压"
            var state = "正常使用"
            if chargeState == .charging {
                state = "充电中"
            }
            if chargeState == .full {
                state = "已充满"
            }
            print("充电状态：\(state)")
            let percentSign = isPercent ? "%" : ""
            self?.vpDeviceBatteryLevelLabel.text = "电池" + str + ":" + String(battery) + percentSign
        }

        if veepooBleManager.isDFULangMode == true {//如果处于DFULang模式则不再读取数据
            print("进入固件升级模式了")
            return
        }

        //多导心电项目，不读日常数据
        if veepooBleManager.peripheralManage.peripheralModel.ecgType == 7 {
            return
        }

        //获取实时计步
        startRealTimeStep()

        //
//        readDeviceDailyData()
    }
    
    
    /// 读取设备日常健康数据
    func readDeviceDailyData() {
        //密码验证后一般要读取基本数据（这个是所有设备必须读取的，每个设备都有的包含计步，睡眠、心率、血压的数据）、如果有运动数据读取运动数据，如果有血氧数据读取血氧数据，三者读取的时候不能同步进行，要一个读取完毕在读取其他的
        let hud: MBProgressHUD = AppDelegate.showHUDNoHide(message: "", hudModel: MBProgressHUDModeText, showView: view)
//        return


        //验证密码成功后开始读取手环的自动测量的数据（睡眠、计步、心率、血压、血氧值等基本数据）
        VPBleCentralManage.sharedBleManager().peripheralManage.veepooSdkStartReadDeviceAllData {[weak self] (readDeviceBaseDataState, totalDay, currentReadDayNumber, readCurrentDayProgress) in
            switch readDeviceBaseDataState {
            case .start: //开始读取数据
                hud.show(true)
                hud.labelText = "开始读取"
            case .reading://正在读取数据
                let progressString: String = String(currentReadDayNumber) + "/" + String(totalDay) + "  " + String(readCurrentDayProgress) + "%"
                hud.labelText = progressString
            case .complete://读取数据完成
                hud.labelText = "读取完成"
                hud.hide(true, afterDelay: 1.0)
                self?.readOxygenData()
            default:
                break
            }
        }

        VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_readSleepData(withDayNumber: 1) { (sleepArray) in
            guard  let sleepArray = sleepArray  else {
                return
            }
            print(sleepArray)
        }

        VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_readBasicData(withDayNumber: 1, maxPackage: 1) { (oneDayBasicArray, totalPackage, currentPackage) in
            print("totalPackage:\(totalPackage) currentPackage:\(currentPackage)")
            guard  let oneDayBasicArray = oneDayBasicArray  else {
                return
            }
            print(oneDayBasicArray)
        }

        VPBleCentralManage.sharedBleManager().peripheralManage.veepooSDK_readDeviceRunningData(withBlockNumber: 0) { (deviceRunningDict, totalPackage, currentPackage) in
            if currentPackage >= totalPackage {
                print(deviceRunningDict ?? "没有运动数据")
            }else {
                print("totalPackage:\(totalPackage) currentPackage:\(currentPackage)")
            }
        }
    }

    /// 确认设备已经断开连接后的操作
    func deviceDidDisConnect() {//设备已经断开连接
        DestroyStepTimer()
        vpDisconnectDeviceButton.isEnabled = false
        vpDeviceNameLabel.text = "设备名称:"
        vpDeviceAddressLabel.text = "MAC地址:"
        vpDeviceVersionLabel.text = "固件版本:"
        vpDeviceBatteryLevelLabel.text = "电池电压:"
        vpDeviceCurrentStepLabel.text = "实时步数:"

        if VPBleCentralManage.sharedBleManager().vpBleDFUConnectStateChangeBlock == nil {//如果没有固件升级断开连接返回到主界面
            _ = AppDelegate.showHUD(message: "断开连接", hudModel: MBProgressHUDModeText, showView: UIApplication.shared.keyWindow!)
            _ = navigationController?.popToRootViewController(animated: true)
        }
    }

    /// 获取手环当前的计步数据，与设备的显示的计步数据同步
    @objc func startRealTimeStep() {
        if veepooBleManager.isConnected == false {
            return
        }
        if stepTimer == nil {
            stepTimer = Timer.scheduledTimer(timeInterval: 5.0, target: self, selector: #selector(self.startRealTimeStep), userInfo: nil, repeats: true)
        }
        unowned let weakSelf = self
        VPDataBaseOperation .veepooSDKGetStepData(withDate: 0.getOneDayDateString(), andTableID: veepooBleManager.peripheralModel.deviceAddress, changeUserStature: veepooBleManager.peripheralModel.deviceStature) { (stepDict) in

            guard  let deviceStepDict = stepDict  else {
                return
            }
            if deviceStepDict["Step"] != nil && deviceStepDict["Dis"] != nil && deviceStepDict["Cal"] != nil {
                weakSelf.vpDeviceCurrentStepLabel.text = "实时步数:" + (deviceStepDict["Step"] as! String) + "  " + (deviceStepDict["Dis"] as! String) + "km  " + (deviceStepDict["Cal"] as! String) + "kcal  "
            }
        }
    }


    /// 进入扫面界面
    ///
    /// - Parameter sender: ——
    @objc func enterScanDeviceController(_ sender: UIButton) {
        if veepooBleManager.isConnected == true {
            _ = AppDelegate.showHUD(message: "请先断开设备", hudModel: MBProgressHUDModeText, showView: view)
            return
        }

        let scanController = VPScanDeviceViewController()
        self.navigationController?.pushViewController(scanController, animated: true)
    }

    @objc func enterSelfScanDeviceController(_ sender: UIButton) {
//        testVeepooSDKSettingTime()
        if veepooBleManager.isConnected == true {
            _ = AppDelegate.showHUD(message: "请先断开设备", hudModel: MBProgressHUDModeText, showView: view)
            return
        }
        let scanController = VPScanDeviceV2ViewController()
        self.navigationController?.pushViewController(scanController, animated: true)
    }

    /// 断开设备连接
    ///
    /// - Parameter sender: ——
    @objc func disconnectDeviceAction(_ sender: UIButton) {
        veepooBleManager.veepooSDKDisconnectDevice()
    }


    /// 进去各项功能界面
    ///
    /// - Parameter sender: 通过sender的tag去判断应该进入哪个控制器
    @objc func enterDetailedFunctionViewControllerAction(_ sender: UIButton) {
//        let testController = VPOxygenDetailController.init()
//        testController.showType = 9;
//        self
//            .navigationController?.pushViewController(testController, animated: true)
        if veepooBleManager.isConnected == false {
            _ = AppDelegate.showHUD(message: "设备没有连接", hudModel: MBProgressHUDModeText, showView: view)
            return
        }

//        veepooBleManager.peripheralManage.veepooSDKSettingDeviceName(with: "ccbbaa") { [self] state in
//            print("修改设备名称:\(state)")
//            vpDeviceNameLabel.text = "设备名称:" + veepooBleManager.peripheralModel.deviceName
//        }

        let controllerName = controllers[sender.tag - 1]

        let controllerClass: AnyClass? = NSClassFromString(nameSpace + "." + controllerName)

        let controller = controllerClass as! UIViewController.Type
        self.navigationController?.pushViewController(controller.init(), animated: true)
    }

    // 赛米加G15定制项目 广播包测试
    @objc func enterG15AdvertisementTestController(_ sender: UIButton) {
        let vc = VPG15AdvertisementDataViewController.init()
        self.navigationController?.pushViewController(vc, animated: true)
    }

    // 进入血糖界面
    @objc func enterBloodGlucoseTestController(_ sender: UIButton) {
        if veepooBleManager.isConnected == false {
            _ = AppDelegate.showHUD(message: "设备没有连接", hudModel: MBProgressHUDModeText, showView: view)
            return
        }
        let vc = VPBloodGlucoseViewController.init()
        self.navigationController?.pushViewController(vc, animated: true)
    }

    /// 进入设备运动调试控制器
    @objc func enterDeviceSportController(_ sender: UIButton) {
        if veepooBleManager.isConnected == false {
            _ = AppDelegate.showHUD(message: "设备没有连接", hudModel: MBProgressHUDModeText, showView: view)
            return
        }
        let vc = VPTestDeviceSportViewController.init()
        navigationController?.pushViewController(vc, animated: true)
    }

    /// 进入多导心电调试控制器
    @objc func enterECGMultiLeadController(_ sender: UIButton) {
        if veepooBleManager.isConnected == false {
            _ = AppDelegate.showHUD(message: "设备没有连接", hudModel: MBProgressHUDModeText, showView: view)
            return
        }
        if veepooBleManager.peripheralManage.peripheralModel.ecgType != 7 {
            _ = AppDelegate.showHUD(message: "设备不支持该功能", hudModel: MBProgressHUDModeText, showView: view)
            return
        }
        let vc = VPECGMultiLeadViewController.init()
        navigationController?.pushViewController(vc, animated: true)
    }


    @objc func enterAutoMonitSwitchVC(_ sender: UIButton) {
        guard veepooBleManager.isConnected else {
            AppDelegate.showHUD(message: "设备没有连接", hudModel: MBProgressHUDModeText, showView: view)
            return
        }
        if veepooBleManager.peripheralManage.peripheralModel.autoMonitSwitchType == 0 {
            AppDelegate.showHUD(message: "设备不支持该功能", hudModel: MBProgressHUDModeText, showView: view)
            return
        }
        let vc: VPAutoMonitSwitchVC = .init()
        navigationController?.pushViewController(vc, animated: true)
    }

    @objc func enterManualTestVC(_ sender: UIButton) {
        guard veepooBleManager.isConnected else {
            AppDelegate.showHUD(message: "设备没有连接", hudModel: MBProgressHUDModeText, showView: view)
            return
        }

        // 需根据不同功能类型去判断


        let vc: VPManualTestDataVC = .init()
        navigationController?.pushViewController(vc, animated: true)
    }
    @objc func exportLogsAction(_ sender: Any) {
        let path = VPLogManager.sharedInstance().currentLogFilePath()
        let url = URL(fileURLWithPath: path)


        // 创建分享控制器
        let activityVC = UIActivityViewController(
            activityItems: [url],
            applicationActivities: nil
        )

        // iPad 适配
        if let popover = activityVC.popoverPresentationController {
            popover.sourceView = self.view
            popover.sourceRect = CGRect(x: self.view.bounds.midX, y: self.view.bounds.midY, width: 0, height: 0)
            popover.permittedArrowDirections = []
        }

        // 分享完成后的回调
        activityVC.completionWithItemsHandler = { _, completed, _, error in
            if completed {
                print("✅ 崩溃报告 ZIP 分享完成")

            } else if let error = error {
                print("❌ 分享失败: \(error)")

            }
        }

        self.present(activityVC, animated: true)

    }

    /// 销毁定时器操作
    func DestroyStepTimer() {
        guard let stepTimer1 = stepTimer else {
            return
        }
        stepTimer1.invalidate()
        stepTimer = nil
    }

    func readOxygenData() {
       let hud: MBProgressHUD = AppDelegate.showHUDNoHide(message: "", hudModel: MBProgressHUDModeText, showView: view)
        VPBleCentralManage.sharedBleManager().peripheralManage.veepooSdkStartReadDeviceOxygenData {[weak self] (readDeviceBaseDataState, totalDay, currentReadDayNumber, readCurrentDayProgress) in
            switch readDeviceBaseDataState {
            case .start: //开始读取数据
                hud.show(true)
                hud.labelText = "开始读取血氧"
            case .reading://正在读取数据
                let progressString: String = String(currentReadDayNumber) + "/" + String(totalDay) + "  " + String(readCurrentDayProgress) + "%"
                hud.labelText = progressString
            case .complete://读取数据完成
                hud.labelText = "读取完成"
//                hud.hide(true, afterDelay: 1.0)
                self?.readHrvData()
            default:
                break
                }
            }
        }
    func readHrvData() {
        let hud: MBProgressHUD = AppDelegate.showHUDNoHide(message: "", hudModel: MBProgressHUDModeText, showView: view)
        VPBleCentralManage.sharedBleManager().peripheralManage.veepooSdkStartReadDeviceHrvData { (readDeviceBaseDataState, totalDay, currentReadDayNumber, readCurrentDayProgress) in
            switch readDeviceBaseDataState {
            case .start: //开始读取数据
                hud.show(true)
                hud.labelText = "开始读取HRV"
            case .reading://正在读取数据
                let progressString: String = String(currentReadDayNumber) + "/" + String(totalDay) + "  " + String(readCurrentDayProgress) + "%"
                hud.labelText = progressString
            case .complete://读取数据完成
                hud.labelText = "读取完成"
                hud.hide(true, afterDelay: 1.0)
            default:
                break
                }
            }
        }
    @objc func checkHRVDBData(_ sender: Any) {
        guard veepooBleManager.isConnected else {
            AppDelegate.showHUD(message: "设备没有连接", hudModel: MBProgressHUDModeText, showView: view)
            return
        }

        // 需根据不同功能类型去判断


        let vc: VPTestHRVController = .init()
        navigationController?.pushViewController(vc, animated: true)
    }
}

extension VPRootViewController {
    /// 测试同步时间到手环
    func testVeepooSDKSettingTime() -> Void {
//        veepooBleManager.peripheralManage.veepooSDKSettingTime(withYear: 2023, month: 08, day: 15, hour: 18, minute: 00, second: 00, timeSystem: 0) { success in
//            print(success)
//        }
        veepooBleManager.peripheralManage.veepooSDKSettingTime { success in
            print(success)
        }
    }
}
