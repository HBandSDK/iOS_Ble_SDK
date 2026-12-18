//
//  VPV3ReadDataStore.swift
//  VeepooBleSDKDemo
//  V3 读取结果内存数据仓（SDK 无持久化，读取页与各展示页之间以属性传递共享）
//
//  写入约定：同步/单项读取均为按 key 覆盖（数组型整体覆盖为最新结果），不做累计。
//

import Foundation

/// V3 读取结果内存数据仓
class VPV3ReadDataStore {

    /// 睡眠数据：按天（key 0 表示今天、1 表示昨天…）
    var sleeps: [Int: [VPAccurateSleepModel]] = [:]
    /// 日常数据（5分钟粒度）：按天
    var dailys: [Int: VPDailyDataModel] = [:]
    /// 体温数据：按天
    var temps: [Int: VPDailyTempModel] = [:]
    /// 当天实时记步
    var todaySport: VPDailySportModel?
    /// 设备离线运动记录
    var sports: [VPDeviceSportModel] = []
    /// 设备离线运动记录（GPS）
    var gpsSports: [VPDeviceSportWithGPSModel] = []
    /// 设备离线ECG记录
    var ecgs: [VPDeviceECGModel] = []
    /// 设备离线身体成分记录
    var bodyComs: [VPBodyComModel] = []

    var sleepDayCount: Int { sleeps.count }
    var sleepRecordCount: Int { sleeps.values.reduce(0) { $0 + $1.count } }
    var dailyDayCount: Int { dailys.count }
    var tempDayCount: Int { temps.count }

    var isEmpty: Bool {
        return sleeps.isEmpty && dailys.isEmpty && temps.isEmpty && todaySport == nil
            && sports.isEmpty && gpsSports.isEmpty && ecgs.isEmpty && bodyComs.isEmpty
    }

    func clear() {
        sleeps.removeAll()
        dailys.removeAll()
        temps.removeAll()
        todaySport = nil
        sports.removeAll()
        gpsSports.removeAll()
        ecgs.removeAll()
        bodyComs.removeAll()
    }
}

/// 天序号转展示文案（key 0 表示今天、1 表示昨天…）
func VPV3DayLabel(_ day: Int) -> String {
    switch day {
    case 0: return "今天"
    case 1: return "昨天"
    default: return "前\(day)天"
    }
}
