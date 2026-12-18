//
//  VPV3SportRecordController.swift
//  VeepooBleSDKDemo
//  V3 离线运动记录展示：普通记录 + GPS 记录平铺列表，点击弹全字段详情
//

import UIKit
import SnapKit

class VPV3SportRecordController: UIViewController, VPV3DataStoreConsumer {

    var store: VPV3ReadDataStore?

    private let tableView = UITableView(frame: .zero, style: .insetGrouped)
    private let emptyLabel = UILabel()

    /// 行数据源：0..<sports.count 为普通记录，其余为 GPS 记录
    private var sportCount: Int { store?.sports.count ?? 0 }
    private var gpsCount: Int { store?.gpsSports.count ?? 0 }

    private let gpsDateFormatter: DateFormatter = {
        let f = DateFormatter()
        f.dateFormat = "yyyy-MM-dd HH:mm:ss"
        return f
    }()

    override func viewDidLoad() {
        super.viewDidLoad()
        title = "离线运动记录"
        view.backgroundColor = .systemBackground
        setupUI()
    }

    private func setupUI() {
        emptyLabel.text = "暂无数据，请先在上一页读取"
        emptyLabel.textColor = .lightGray
        emptyLabel.textAlignment = .center
        emptyLabel.font = .systemFont(ofSize: 14)
        view.addSubview(emptyLabel)
        emptyLabel.snp.makeConstraints { $0.center.equalToSuperview() }

        tableView.rowHeight = 50
        tableView.register(VPV3Value1Cell.self, forCellReuseIdentifier: "Cell")
        tableView.dataSource = self
        tableView.delegate = self
        view.addSubview(tableView)
        tableView.snp.makeConstraints { $0.edges.equalToSuperview() }

        emptyLabel.isHidden = (sportCount + gpsCount) > 0
    }
}

extension VPV3SportRecordController: UITableViewDataSource, UITableViewDelegate {

    func tableView(_ tableView: UITableView, numberOfRowsInSection section: Int) -> Int {
        return sportCount + gpsCount
    }

    func tableView(_ tableView: UITableView, cellForRowAt indexPath: IndexPath) -> UITableViewCell {
        let cell = tableView.dequeueReusableCell(withIdentifier: "Cell", for: indexPath)
        cell.accessoryType = .none
        if indexPath.row < sportCount, let m = store?.sports[indexPath.row] {
            cell.textLabel?.text = "🏃 \(m.beginTime)"
            cell.detailTextLabel?.text = "步数:\(m.totalStep) 路程:\(m.totalDis)m 卡路里:\(m.totalCal)kcal"
        } else if let m = store?.gpsSports[indexPath.row - sportCount] {
            let start = gpsDateFormatter.string(from: Date(timeIntervalSince1970: TimeInterval(m.startTimestamp)))
            cell.textLabel?.text = "📍GPS \(start)"
            cell.detailTextLabel?.text = "步数:\(m.step) 路程:\(m.dis)m 卡路里:\(m.cal)"
        }
        cell.detailTextLabel?.textColor = .gray
        cell.detailTextLabel?.adjustsFontSizeToFitWidth = true
        return cell
    }

    func tableView(_ tableView: UITableView, didSelectRowAt indexPath: IndexPath) {
        tableView.deselectRow(at: indexPath, animated: true)
        if indexPath.row < sportCount, let m = store?.sports[indexPath.row] {
            let message = """
            运动类型: \(m.type) 协议: \(m.dsProtocol) CRC: \(m.crc)
            开始时间: \(m.beginTime)
            结束时间: \(m.endTime)
            总步数: \(m.totalStep) 总运动量: \(m.totalSport)
            总路程: \(m.totalDis)m 总卡路里: \(m.totalCal)kcal
            运动时长: \(m.totalTime)s 有氧时长: \(m.aerobTime)s
            暂停: \(m.pauseCount)次 / \(m.pauseTotalTime)s
            平均配速: \(m.averPace) 平均心率: \(m.averHeart)
            分钟数据条数: \(m.recordCount)
            """
            let alert = UIAlertController(title: "运动记录", message: message, preferredStyle: .alert)
            alert.addAction(UIAlertAction(title: "知道了", style: .default))
            present(alert, animated: true)
        } else if let m = store?.gpsSports[indexPath.row - sportCount] {
            let start = gpsDateFormatter.string(from: Date(timeIntervalSince1970: TimeInterval(m.startTimestamp)))
            let stop = gpsDateFormatter.string(from: Date(timeIntervalSince1970: TimeInterval(m.stopTimestamp)))
            let message = """
            开始时间: \(start)
            结束时间: \(stop)
            时长: \(m.duration)s 步数: \(m.step) 路程: \(m.dis)m
            卡路里: \(m.cal)kcal 运动量: \(m.sport)
            心率 最大:\(m.maxHeart) 平均:\(m.aveHeart) 最小:\(m.minHeart)
            配速 最大:\(m.maxPace) 平均:\(m.avePace)
            """
            let alert = UIAlertController(title: "GPS运动记录", message: message, preferredStyle: .alert)
            alert.addAction(UIAlertAction(title: "知道了", style: .default))
            present(alert, animated: true)
        }
    }
}
