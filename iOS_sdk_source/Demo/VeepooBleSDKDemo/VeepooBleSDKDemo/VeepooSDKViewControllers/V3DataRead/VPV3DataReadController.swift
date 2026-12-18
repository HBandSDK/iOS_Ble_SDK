//
//  VPV3DataReadController.swift
//  VeepooBleSDKDemo
//  V3 协议数据读取演示（二代结构化数据通道：运动/睡眠/日常/体温）
//
//  「同步全部数据」按钮为 G Band 首页（GBandDev HFV2HomeVC）下拉刷新同步逻辑的 1:1 移植：
//  - 原刷新头（HFHomeDataSyncRefreshHeaderView）的状态展示映射为按钮状态机
//  - 读数编排对应 HFPeripheralM+HealthData.readAllData（宿主侧职责，SDK 不做持久化）
//  - RxSwift 定时器 → Timer；DB position 查询 → 页面内存字典；DB 落库 → 日志汇总
//

import UIKit
import SnapKit

/// 读取计划模型（1:1 对应 G Band VPReadDayPositionModel）
private struct VPReadDayPositionModel {
    var day: UInt8 = 0
    var position: UInt16 = 1
}

class VPV3DataReadController: UIViewController {

    let logTextView: UITextView = UITextView()

    /// 读取结果内存数据仓（各展示页通过属性传递共享；V3 链路无持久化）
    let store = VPV3ReadDataStore()

    /// 进入本页前的 peripheralManage，退出时还原
    private var previousManage: VPPeripheralBaseManage?
    /// 进入本页前的连接状态回调（SDK 单槽位，原由 VPRootViewController 持有），退出时还原
    private var previousConnectBlock: ((VPDeviceConnectState) -> Void)?

    // MARK: - 同步状态机（对应原刷新头 HFHomeDataSyncRefreshHeaderView 的状态与文案）
    /// idle 可点击 | syncing 同步中(百分比) | 结果态 1 秒后回 idle（对应原头 1s endRefreshing + 1.4s 恢复时序）
    private enum SyncState {
        case idle
        case syncing(progress: Double)
        case success
        case failure(faildString: String)
    }

    private var syncState: SyncState = .idle {
        didSet { renderSyncState() }
    }

    private var syncButton: UIButton = UIButton(type: .system)

    /// 查看已读数据入口（同步中禁用，避免离开页面打断读取链）
    private let dataButton: UIButton = UIButton(type: .system)

    /// 自动同步数据时间间隔，秒级别，默认10分钟600秒（G Band HFV2HomeVC 同款）
    private var countDown: Int = 600
    /// 定时器生命周期（对应 G Band countDownDispose）
    private var autoSyncTimer: Timer?

    /// 进入后台时间（回前台 ≥30 分钟自动同步判定）
    private var enterBackGoundTime = Date()

    /// 各天日常数据的已读 position（对应 G Band dailyRecordM.getDatePosition(of:) 的 DB 查询，demo 用内存代替 DB）
    private var readPositions: [Int: UInt16] = [:]

    override func viewDidLoad() {
        super.viewDidLoad()
        title = "V3 数据读取"
        view.backgroundColor = .white
        setupUI()

        // 记录进入后台时间（对应 G Band didEnterBackground 订阅）
        NotificationCenter.default.addObserver(self, selector: #selector(didEnterBackground),
                                               name: NSNotification.Name.UIApplicationDidEnterBackground, object: nil)
        // 回前台 ≥30 分钟自动同步（对应 G Band didBecomeActive 订阅）
        NotificationCenter.default.addObserver(self, selector: #selector(didBecomeActive),
                                               name: NSNotification.Name.UIApplicationDidBecomeActive, object: nil)
    }

    override func viewWillAppear(_ animated: Bool) {
        super.viewWillAppear(animated)
        setupV3ManageIfNeeded()
    }

    /// 切换到 V3 管理器并接管连接状态回调。
    /// V3 读取走独立的 VPPeripheralV3Manage；共享实例不带连接状态，换上后必须迁移
    /// 已连接的 peripheralModel 并把 CBPeripheral.delegate 指向它，否则读取链写入空外设而永无回调。
    /// viewWillDisappear 会把管理器与回调还原给上一级，因此从「查看已读数据」等子页返回时
    /// （viewWillAppear）必须再次接管，否则再次同步会因收不到外设回调而卡死。
    private func setupV3ManageIfNeeded() {
        guard let central = VPBleCentralManage.sharedBleManager() else { return }
        let v3 = VPPeripheralV3Manage.shareVPPeripheralManager()
        if central.peripheralManage !== v3 {
            previousManage = central.peripheralManage
            central.peripheralManage = v3
        }
        v3.peripheralModel = central.peripheralModel
        central.peripheralModel?.peripheral.delegate = v3

        // 连接状态回调链：vpBleConnectStateChangeBlock 是单槽位（原由 VPRootViewController 持有），
        // 进入本页接管并转发，离开时还原（与上方 peripheralManage 的迁移/还原模式一致）
        if previousConnectBlock == nil {
            previousConnectBlock = central.vpBleConnectStateChangeBlock
        }
        central.vpBleConnectStateChangeBlock = { [weak self] state in
            self?.previousConnectBlock?(state)
            self?.handleDeviceConnectState(state)
        }
    }

    override func viewWillDisappear(_ animated: Bool) {
        super.viewWillDisappear(animated)
        // 还原默认管理器并归还设备，保证主页等其他页面功能不受影响
        guard let central = VPBleCentralManage.sharedBleManager() else { return }
        guard let restore = previousManage ?? VPPeripheralManage.shareVPPeripheralManager() else { return }
        central.peripheralManage = restore
        restore.peripheralModel = central.peripheralModel
        central.peripheralModel?.peripheral.delegate = restore
        // 还原连接状态回调
        central.vpBleConnectStateChangeBlock = previousConnectBlock
        previousConnectBlock = nil
        // 停掉自动同步倒计时：设备已归还默认管理器，倒计时不应再触发本页同步
        autoSyncTimer?.invalidate()
        autoSyncTimer = nil
    }

    deinit {
        autoSyncTimer?.invalidate()
    }

    func setupUI() {
        // 同步全部数据按钮：G Band 首页下拉刷新头迁移而来的状态机载体
        syncButton.layer.cornerRadius = 4
        syncButton.setTitleColor(.white, for: .normal)
        syncButton.setTitleColor(UIColor.white.withAlphaComponent(0.5), for: .disabled)
        syncButton.addTarget(self, action: #selector(syncButtonAction), for: .touchUpInside)
        view.addSubview(syncButton)

        let safeArea = view.safeAreaLayoutGuide
        syncButton.snp.makeConstraints {
            $0.top.equalTo(safeArea).offset(16)
            $0.leading.trailing.equalToSuperview().inset(16)
            $0.height.equalTo(40)
        }

        let titles = ["读取运动", "读取睡眠", "读取日常(1个position)", "读取体温"]
        var leftButton: UIButton?
        var lastRowBottom: ConstraintItem?
        for (i, t) in titles.enumerated() {
            let btn = UIButton(type: .system)
            btn.setTitle(t, for: .normal)
            btn.tag = 100 + i
            btn.backgroundColor = UIColor(red: 0.2, green: 0.6, blue: 0.9, alpha: 1)
            btn.setTitleColor(.white, for: .normal)
            btn.layer.cornerRadius = 4
            btn.addTarget(self, action: #selector(readAction(_:)), for: .touchUpInside)
            view.addSubview(btn)
            if i % 2 == 0 {
                // 左列：首行贴同步按钮下方，行间距 12
                btn.snp.makeConstraints {
                    if let bottom = lastRowBottom {
                        $0.top.equalTo(bottom).offset(12)
                    } else {
                        $0.top.equalTo(syncButton.snp.bottom).offset(16)
                    }
                    $0.leading.equalToSuperview().offset(16)
                    $0.height.equalTo(40)
                }
                leftButton = btn
                lastRowBottom = btn.snp.bottom
            } else {
                // 右列：与左列等宽，列间距 12，右缘与左缘对称 16
                btn.snp.makeConstraints {
                    $0.leading.equalTo(leftButton!.snp.trailing).offset(12)
                    $0.trailing.equalToSuperview().offset(-16)
                    $0.width.equalTo(leftButton!)
                    $0.top.height.equalTo(leftButton!)
                }
            }
        }

        // 查看已读数据：读取完成后按业务类型查看（睡眠/日常/体温/记步/运动/ECG/身体成分）
        dataButton.setTitle("查看已读数据", for: .normal)
        dataButton.backgroundColor = UIColor(red: 0.2, green: 0.7, blue: 0.4, alpha: 1)
        dataButton.setTitleColor(.white, for: .normal)
        dataButton.layer.cornerRadius = 4
        dataButton.addTarget(self, action: #selector(showDataAction), for: .touchUpInside)
        view.addSubview(dataButton)
        dataButton.snp.makeConstraints {
            $0.top.equalTo(lastRowBottom!).offset(12)
            $0.leading.trailing.equalToSuperview().inset(16)
            $0.height.equalTo(40)
        }

        logTextView.layer.borderColor = UIColor.lightGray.cgColor
        logTextView.layer.borderWidth = 0.5
        logTextView.font = .systemFont(ofSize: 12)
        logTextView.isEditable = false
        view.addSubview(logTextView)
        logTextView.snp.makeConstraints {
            $0.leading.trailing.equalToSuperview().inset(16)
            $0.top.equalTo(dataButton.snp.bottom).offset(12)
            $0.bottom.equalTo(safeArea)
        }
        renderSyncState()
        appendLog("提示：本页走 VPPeripheralV3Manage 的二代结构化读取链，需 V3 协议设备支持；「同步全部数据」为 G Band 首页同款全量同步")
    }

    // MARK: - 同步状态机渲染（对应原刷新头 idle/pulling/refreshing/结果 文案）
    private func renderSyncState() {
        switch syncState {
        case .idle:
            syncButton.isEnabled = true
            dataButton.isEnabled = true
            syncButton.backgroundColor = UIColor(red: 0.2, green: 0.6, blue: 0.9, alpha: 1)
            syncButton.setTitle("同步全部数据", for: .normal)
        case .syncing(let progress):
            syncButton.isEnabled = false
            dataButton.isEnabled = false
            syncButton.setTitle(String(format: "正在同步 (%.0f%%)", progress), for: .normal)
        case .success:
            syncButton.isEnabled = false
            dataButton.isEnabled = false
            syncButton.backgroundColor = UIColor(red: 0.2, green: 0.7, blue: 0.4, alpha: 1)
            syncButton.setTitle("同步完成", for: .normal)
            resetToIdleLater()
        case .failure(let faildString):
            syncButton.isEnabled = false
            dataButton.isEnabled = false
            syncButton.backgroundColor = UIColor(red: 0.85, green: 0.3, blue: 0.3, alpha: 1)
            syncButton.setTitle(faildString, for: .normal)
            resetToIdleLater()
        }
    }

    /// 对应原刷新头结果态 1 秒后 endRefreshing 回 idle
    private func resetToIdleLater() {
        DispatchQueue.main.asyncAfter(deadline: .now() + .seconds(1)) { [weak self] in
            guard let self = self else { return }
            if case .idle = self.syncState { return }
            self.syncState = .idle
        }
    }

    private func setSyncProgress(_ progress: Double) {
        DispatchQueue.main.async { [weak self] in
            guard let self = self else { return }
            if case .syncing = self.syncState {
                self.syncState = .syncing(progress: progress)
            }
        }
    }

    /// 对应原头 setDeviceSyncRefreshResult(success:faildString:)；仅同步中可置结果，避免迟到的回调覆盖断开兜底
    private func setSyncResult(success: Bool, faildString: String = "同步失败") {
        DispatchQueue.main.async { [weak self] in
            guard let self = self else { return }
            guard case .syncing = self.syncState else { return }
            if success {
                self.syncState = .success
            } else {
                self.syncState = .failure(faildString: faildString)
            }
        }
    }

    // MARK: - 触发逻辑（1:1 对应 HFV2HomeVC.bindViewModel）
    /// 按钮点击：对应原刷新头 refreshingBlock 的连接判断兜底
    @objc private func syncButtonAction() {
        if VPBleCentralManage.sharedBleManager()?.isConnected == true {
            startSync()
        } else {
            syncState = .failure(faildString: "未连接设备")
        }
    }

    /// 统一同步入口（等价 G Band hf.beginRefreshing(status: .header)：idle 才生效，未连接立即失败兜底）
    private func startSync() {
        // 页面不在前台（如正停留在「查看已读数据」子页）时不触发同步：
        // viewWillDisappear 已归还管理器，此时发起读取会收不到外设回调而卡死
        guard view.window != nil else { return }
        guard case .idle = syncState else { return }
        if VPBleCentralManage.sharedBleManager()?.isConnected == true {
            // 原头 refreshing 态从 (0%) 开始
            syncState = .syncing(progress: 0)
            beginSyncDataWithConnectedDevice()
        } else {
            syncState = .failure(faildString: "未连接设备")
        }
    }

    /// 连接状态变化：断开兜底 + 验证密码成功自动同步
    private func handleDeviceConnectState(_ state: VPDeviceConnectState) {
        switch state {
        case .connectStateDisConnect:
            // 对应 G Band：刷新中断开 → 失败（未连接设备）
            DispatchQueue.main.async { [weak self] in
                guard let self = self else { return }
                if case .syncing = self.syncState {
                    self.syncState = .failure(faildString: "未连接设备")
                }
            }
        case .connectStateVerifyPasswordSuccess:
            // 对应 G Band V2 首页：验证密码成功延时 500ms 自动刷新全部数据
            DispatchQueue.main.asyncAfter(deadline: .now() + .milliseconds(500)) { [weak self] in
                guard let self = self, self.view.window != nil else { return }
                self.startSync()
            }
        default:
            break
        }
    }

    @objc private func didEnterBackground() {
        enterBackGoundTime = Date()
    }

    /// 重新进入APP触发：间隔 ≥30 分钟则刷新全部数据（对应 G Band didBecomeActive 订阅）
    @objc private func didBecomeActive() {
        guard VPBleCentralManage.sharedBleManager()?.isConnected == true else { return }
        let minutes = Date().timeIntervalSince(enterBackGoundTime) / 60.0
        if minutes >= 30 {
            startSync()
        }
    }

    /// 600 秒自动同步倒计时（对应 G Band Rx timer + countDownDispose：同步开始即重启，到点自动刷新一次）
    private func restartAutoSyncCountdown() {
        autoSyncTimer?.invalidate()
        var index = 0
        autoSyncTimer = Timer.scheduledTimer(withTimeInterval: 1.0, repeats: true) { [weak self] timer in
            guard let self = self else {
                timer.invalidate()
                return
            }
            index += 1
            if self.countDown - index <= 0 {
                timer.invalidate()
                DispatchQueue.main.async {
                    if VPBleCentralManage.sharedBleManager()?.isConnected == true,
                       VPBleCentralManage.sharedBleManager()?.isDFULangMode == false {
                        self.startSync()
                    }
                }
            }
        }
    }

    /// 读取设备所有的数据入口（对应 HFV2HomeVC.beginSyncDataWithConnectedDevice）
    private func beginSyncDataWithConnectedDevice() {
        // 进入即重启 600 秒自动同步倒计时
        restartAutoSyncCountdown()

        guard let central = VPBleCentralManage.sharedBleManager() else {
            setSyncResult(success: false)
            return
        }
        // 如果进入了DFU（DFULang 模式设备会屏蔽非OTA指令），则不处理同步数据
        if central.isDFULangMode {
            setSyncResult(success: false)
            return
        }

        readAllData { [weak self] pro in
            self?.setSyncProgress(pro)
        } result: { [weak self] state in
            guard let self = self else { return }
            if state == .complete {
                self.setSyncResult(success: true)
                DispatchQueue.main.async {
                    if let view = self.view {
                        _ = AppDelegate.showHUD(message: "同步完成", hudModel: MBProgressHUDModeText, showView: view)
                    }
                }
            } else if state == .invalid {
                self.setSyncResult(success: false)
            }
        }
    }

    // MARK: - readAllData（1:1 对应 HFPeripheralM+HealthData.readAllData，宿主侧编排）
    /// 读取顺序遵循 SDK V3 全量读取流程（G Band 同序）：
    /// [N天睡眠] -> [N天日常数据] -> 当天实时记步 -> [单独的N天体温数据] -> [运动数据] -> [设备离线ECG] -> [设备离线身体成分]
    private func readAllData(progressClosure: @escaping ((Double) -> Void),
                             result: @escaping ((VPReadDeviceBaseDataState) -> Void)) {
        guard let central = VPBleCentralManage.sharedBleManager() else {
            result(.invalid)
            return
        }
        let v3 = VPPeripheralV3Manage.shareVPPeripheralManager()
        let maxDay: UInt8 = central.peripheralModel?.saveDays ?? 0

        var needReadArr: [VPReadDayPositionModel] = []
        for readDay in 0..<Int(maxDay) {
            // 对应 dailyRecordM.getDatePosition(of:)，demo 用内存字典代替 DB 查询
            let position = readPositions[readDay] ?? 1
            // < 288 才需要读
            if position < 288 {
                needReadArr.append(VPReadDayPositionModel(day: UInt8(readDay), position: position))
            }
        }

        // 设备上报的天数异常，直接结束读取
        guard !needReadArr.isEmpty else {
            result(.complete)
            return
        }

        // 从0～MaxDay排序
        needReadArr.sort { $0.day < $1.day }

        // 读取结果写入 store（按天覆盖，展示页共享）；汇总日志由 store 统计
        let group = DispatchGroup()
        // 使用 DispatchQueue 来串行执行任务
        let serialQueue = DispatchQueue(label: "cn.veepoo.v3ReadDataSerialQueue")

        serialQueue.async { [weak self] in
            guard let self = self else { return }
            let tempType: UInt = central.peripheralModel?.temperatureType ?? 0

            // 睡眠
            self.readSleepData(in: group, days: needReadArr, manage: v3)
            // 日常数据
            self.readDailyData(in: group, days: needReadArr, manage: v3, progressClosure: progressClosure)
            // 实时记步
            self.readTodayRealStepInfo(in: group, manage: v3)
            // 单独体温
            self.readTempDataIfNeeded(in: group, days: needReadArr, manage: v3, temperatureType: tempType)
            // 运动数据
            self.readSportData(in: group, manage: v3)
            // ECG设备端存储
            self.readECGData(in: group, manage: v3)
            // 身体成分设备端存储
            self.readBodyComData(in: group, manage: v3)

            // 当所有任务完成时执行
            group.notify(queue: DispatchQueue.main) {
                // G Band 此处将各类数据划分落库；demo 无持久化，结果存于 store 供展示页查看
                let s = self.store
                self.appendLog(String(format: "同步汇总：睡眠 %d 天 %d 条，日常 %d 天，当天记步：%@，体温 %d 天，运动 %d 条，离线ECG %d 条，身体成分 %d 条",
                                      s.sleepDayCount,
                                      s.sleepRecordCount,
                                      s.dailyDayCount,
                                      s.todaySport != nil ? "已读取" : "无",
                                      s.tempDayCount,
                                      s.sports.count,
                                      s.ecgs.count,
                                      s.bodyComs.count))
                result(.complete)
            }
        }
    }

    /// 读取睡眠（对应 G Band readSleepData(in:days:)），结果按天写入 store
    private func readSleepData(in group: DispatchGroup, days needReadArr: [VPReadDayPositionModel],
                               manage v3: VPPeripheralV3Manage) {
        for model in needReadArr {
            group.enter()
            v3.readSleepData(model.day) { [weak self] state, models in
                if state == .success, let models = models {
                    self?.store.sleeps[Int(model.day)] = models
                }
                group.leave()
            }
            group.wait()
        }
    }

    /// 读取日常数据（对应 G Band readDailyData(in:days:progressClosure:)，进度驱动状态机百分比），结果按天写入 store
    private func readDailyData(in group: DispatchGroup, days needReadArr: [VPReadDayPositionModel],
                               manage v3: VPPeripheralV3Manage,
                               progressClosure: @escaping (Double) -> Void) {
        let percentPerDay = 99.9 / Double(needReadArr.count) // 每天进度占比
        for model in needReadArr {
            group.enter()
            // 非当天的读取，固定从1开始读
            let position = model.day == 0 ? model.position : 1
            v3.readDailyData(model.day, position: position, progress: { day, pro in
                let progress = min(99, percentPerDay * (Double(day) + pro))
                progressClosure(progress)
            }, result: { [weak self] state, daily in
                if state == .success, let daily = daily {
                    self?.store.dailys[Int(model.day)] = daily
                    // 回写已读 position（对应 G Band dailyRecordM.update 落库的 position）
                    DispatchQueue.main.async {
                        self?.readPositions[Int(model.day)] = daily.position
                    }
                }
                group.leave()
            })
            group.wait()
        }
    }

    /// 读取今日的实时步数（对应 G Band readTodayRealStepInfo(in:)），结果写入 store
    private func readTodayRealStepInfo(in group: DispatchGroup, manage v3: VPPeripheralV3Manage) {
        group.enter()
        // 创建一个标志位，避免定时器和回调同时触发 group.leave()
        var hasResponded = false
        // 设置 2 秒的超时定时器
        DispatchQueue.global().asyncAfter(deadline: .now() + 2.0) {
            if !hasResponded {
                hasResponded = true
                group.leave()
            }
        }
        // 发起读取操作，readSportData的block可能会被别的触发条件抢占
        v3.readSportData(0) { [weak self] day, sport in
            if !hasResponded {
                hasResponded = true
                self?.store.todaySport = sport
                group.leave()
            }
        }
        group.wait()
    }

    /// 单独的体温数据读取（对应 G Band readTempDataIfNeeded(in:days:)，2/4 才需要单独读取），结果按天写入 store
    private func readTempDataIfNeeded(in group: DispatchGroup, days needReadArr: [VPReadDayPositionModel],
                                      manage v3: VPPeripheralV3Manage, temperatureType: UInt) {
        guard [2, 4].contains(temperatureType) else {
            return
        }
        for model in needReadArr {
            group.enter()
            // 非当天的读取，固定从1开始读
            let position = model.day == 0 ? model.position : 1
            v3.readTempData(model.day, position: position, result: { [weak self] state, temp in
                if state == .success, let temp = temp {
                    self?.store.temps[Int(model.day)] = temp
                }
                group.leave()
            })
            group.wait()
        }
    }

    /// 手环运动模式数据读取（对应 G Band readSportData(in:)），结果写入 store
    private func readSportData(in group: DispatchGroup, manage v3: VPPeripheralV3Manage) {
        group.enter()
        v3.readDeviceSportCRCArr { [weak self] success, crcArr in
            guard success, let crcArr = crcArr, !crcArr.isEmpty else {
                group.leave()
                return
            }
            // G Band 此处按 DB 已存 CRC 过滤增量；demo 无 CRC 去重库，全量读取
            v3.readDeviceSport(withCRC: crcArr, result: { sports, gpsSports in
                self?.store.sports = sports ?? []
                self?.store.gpsSports = gpsSports ?? []
                group.leave()
            })
        }
        group.wait()
    }

    /// 手环端测量的ECG存储数据读取（对应 G Band readECGData(in:)），结果写入 store
    private func readECGData(in group: DispatchGroup, manage v3: VPPeripheralV3Manage) {
        group.enter()
        v3.readDeviceStoreECGCRCArr { [weak self] success, crcArr in
            guard success, let crcArr = crcArr, !crcArr.isEmpty else {
                group.leave()
                return
            }
            v3.readDeviceStoreECG(withCRCArr: crcArr, result: { ecgArr in
                self?.store.ecgs = ecgArr ?? []
                group.leave()
            })
        }
        group.wait()
    }

    /// 手环端测量的身体成分存储数据读取（对应 G Band readBodyComData(in:)），结果写入 store
    private func readBodyComData(in group: DispatchGroup, manage v3: VPPeripheralV3Manage) {
        group.enter()
        v3.readDeviceStoreBodyComCRCArr { [weak self] success, crcArr in
            guard success, let crcArr = crcArr, !crcArr.isEmpty else {
                group.leave()
                return
            }
            v3.readDeviceStoreBodyCom(withCRCArr: crcArr, result: { dataArr in
                self?.store.bodyComs = dataArr ?? []
                group.leave()
            })
        }
        group.wait()
    }

    // MARK: - 单项手动读取（原有演示入口）
    @objc func showDataAction() {
        // 同步中禁止进入，避免 viewWillDisappear 归还管理器打断读取链
        guard case .idle = syncState else { return }
        let hub = VPV3DataHubController()
        hub.store = store
        navigationController?.pushViewController(hub, animated: true)
    }

    @objc func readAction(_ sender: UIButton) {
        let v3 = VPPeripheralV3Manage.shareVPPeripheralManager()
        appendLog(">> 开始读取...")
        switch sender.tag - 100 {
        case 0:
            v3.readSportData(0) { day, sportModel in
                self.appendLog("运动数据 day:\(day)  模型:\(String(describing: sportModel))")
                self.store.todaySport = sportModel
            }
        case 1:
            v3.readSleepData(0) { state, sleeps in
                self.appendLog("睡眠数据 state:\(state.rawValue)  条数:\(sleeps?.count ?? 0)")
                if let sleeps = sleeps {
                    self.store.sleeps[0] = sleeps
                }
            }
        case 2:
            v3.readDailyData(0, position: 1, progress: { day, p in
                // position 粒度进度
            }) { state, dailyModel in
                self.appendLog("日常数据 state:\(state.rawValue)  模型:\(String(describing: dailyModel))")
                if let dailyModel = dailyModel {
                    self.store.dailys[0] = dailyModel
                }
            }
        case 3:
            v3.readTempData(0, position: 1) { state, tempModel in
                self.appendLog("体温数据 state:\(state.rawValue)  模型:\(String(describing: tempModel))")
                if let tempModel = tempModel {
                    self.store.temps[0] = tempModel
                }
            }
        default: break
        }
    }

    func appendLog(_ text: String) {
        if Thread.isMainThread {
            logTextView.text = logTextView.text + "\n" + text
        } else {
            DispatchQueue.main.async { self.logTextView.text = self.logTextView.text + "\n" + text }
        }
    }
}
