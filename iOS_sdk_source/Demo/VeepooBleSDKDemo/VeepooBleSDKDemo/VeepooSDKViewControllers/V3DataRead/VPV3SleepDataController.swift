//
//  VPV3SleepDataController.swift
//  VeepooBleSDKDemo
//  V3 睡眠数据展示：按天分组，每条睡眠记录一个 section
//
//  模型字段完整定义参见 SDK 文档「获取某一天的精准睡眠数据」章节的 VPAccurateSleepModel。
//

import UIKit
import SnapKit

class VPV3SleepDataController: UIViewController, VPV3DataStoreConsumer {

    var store: VPV3ReadDataStore?

    private let tableView = UITableView(frame: .zero, style: .insetGrouped)
    private let emptyLabel = UILabel()

    /// (section头, [(键, 值)])
    private var sections: [(header: String, rows: [(key: String, value: String)])] = []

    override func viewDidLoad() {
        super.viewDidLoad()
        title = "睡眠数据"
        view.backgroundColor = .systemBackground
        setupUI()
        reload()
    }

    private func setupUI() {
        emptyLabel.text = "暂无数据，请先在上一页读取"
        emptyLabel.textColor = .lightGray
        emptyLabel.textAlignment = .center
        emptyLabel.font = .systemFont(ofSize: 14)
        view.addSubview(emptyLabel)
        emptyLabel.snp.makeConstraints {
            $0.center.equalToSuperview()
        }

        tableView.rowHeight = 44
        tableView.register(VPV3Value1Cell.self, forCellReuseIdentifier: "Cell")
        tableView.dataSource = self
        tableView.delegate = self
        view.addSubview(tableView)
        tableView.snp.makeConstraints { $0.edges.equalToSuperview() }
    }

    private func reload() {
        sections = []
        guard let store = store else { return }
        for day in store.sleeps.keys.sorted() {
            let models = store.sleeps[day] ?? []
            for (i, m) in models.enumerated() {
                let header = models.count > 1 ? "\(VPV3DayLabel(day)) · 记录\(i + 1)" : VPV3DayLabel(day)
                sections.append((header, [
                    (key: "入睡时间", value: "\(m.sleepTime)"),
                    (key: "醒来时间", value: "\(m.wakeTime)"),
                    (key: "睡眠时长", value: "\(m.sleepDuration)"),
                    (key: "深睡时长", value: "\(m.deepDuration)"),
                    (key: "浅睡时长", value: "\(m.lightDuration)"),
                    (key: "苏醒次数", value: "\(m.getUpTimes)"),
                    (key: "睡眠质量", value: "\(m.sleepQuality)"),
                ]))
            }
        }
        emptyLabel.isHidden = !sections.isEmpty
        tableView.reloadData()
    }
}

extension VPV3SleepDataController: UITableViewDataSource, UITableViewDelegate {

    func numberOfSections(in tableView: UITableView) -> Int {
        return sections.count
    }

    func tableView(_ tableView: UITableView, numberOfRowsInSection section: Int) -> Int {
        return sections[section].rows.count
    }

    func tableView(_ tableView: UITableView, titleForHeaderInSection section: Int) -> String? {
        return sections[section].header
    }

    func tableView(_ tableView: UITableView, cellForRowAt indexPath: IndexPath) -> UITableViewCell {
        let cell = tableView.dequeueReusableCell(withIdentifier: "Cell", for: indexPath)
        let row = sections[indexPath.section].rows[indexPath.row]
        cell.textLabel?.text = row.key
        cell.detailTextLabel?.text = row.value
        cell.detailTextLabel?.textColor = .gray
        cell.detailTextLabel?.adjustsFontSizeToFitWidth = true
        cell.selectionStyle = .none
        return cell
    }

    func tableView(_ tableView: UITableView, didSelectRowAt indexPath: IndexPath) {
        // 展示该记录的全部字段（含各种评分与失眠信息）
        let day = Array(store?.sleeps.keys.sorted() ?? [])[indexPath.section]
        let models = store?.sleeps[day] ?? []
        let m = models[indexPath.row]
        let message = """
        睡眠类型: \(m.sleepType)
        入睡时间: \(m.sleepTime)
        醒来时间: \(m.wakeTime)
        睡眠时长: \(m.sleepDuration) 深睡: \(m.deepDuration) 浅睡: \(m.lightDuration)
        起床评分: \(m.getUpScore) 深睡评分: \(m.deepScore)
        睡眠效率: \(m.sleepEfficiencyScore) 入睡评分: \(m.fallAsleepScore)
        睡眠时长评分: \(m.sleepTimeScore) 睡眠质量: \(m.sleepQuality)
        起床次数: \(m.getUpTimes) 失眠次数: \(m.insomniaTimes) 失眠时长: \(m.insomniaDuration)
        """
        let alert = UIAlertController(title: sections[indexPath.section].header, message: message, preferredStyle: .alert)
        alert.addAction(UIAlertAction(title: "知道了", style: .default))
        present(alert, animated: true)
    }
}
