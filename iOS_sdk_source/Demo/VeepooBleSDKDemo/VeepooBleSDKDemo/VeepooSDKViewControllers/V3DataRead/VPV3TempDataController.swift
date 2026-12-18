//
//  VPV3TempDataController.swift
//  VeepooBleSDKDemo
//  V3 体温数据展示：按天分组，5 分钟粒度体温块列表
//

import UIKit
import SnapKit

class VPV3TempDataController: UIViewController, VPV3DataStoreConsumer {

    var store: VPV3ReadDataStore?

    private let tableView = UITableView(frame: .zero, style: .insetGrouped)
    private let emptyLabel = UILabel()

    /// (section头, [(时间, 原始温度, 体温)])
    private var sections: [(header: String, rows: [(time: String, orig: Double, body: Double)])] = []

    override func viewDidLoad() {
        super.viewDidLoad()
        title = "体温数据"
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
        emptyLabel.snp.makeConstraints { $0.center.equalToSuperview() }

        tableView.rowHeight = 44
        tableView.register(VPV3Value1Cell.self, forCellReuseIdentifier: "Cell")
        tableView.dataSource = self
        view.addSubview(tableView)
        tableView.snp.makeConstraints { $0.edges.equalToSuperview() }
    }

    private func reload() {
        sections = []
        guard let store = store else { return }
        for day in store.temps.keys.sorted() {
            guard let tempModel = store.temps[day] else { continue }
            let dateStr: String = tempModel.date ?? ""
            let header = dateStr.isEmpty ? VPV3DayLabel(day) : "\(VPV3DayLabel(day)) (\(dateStr))"
            var rows: [(time: String, orig: Double, body: Double)] = []
            for block in tempModel.tempArray {
                let minutes = Int(block.time)
                let time = minutes == 0xFFFF ? "无效" : String(format: "%02d:%02d", minutes / 60, minutes % 60)
                rows.append((time: time, orig: block.origTemp, body: block.bodyTemp))
            }
            sections.append((header, rows))
        }
        emptyLabel.isHidden = !sections.isEmpty
        tableView.reloadData()
    }
}

extension VPV3TempDataController: UITableViewDataSource {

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
        cell.textLabel?.text = row.time
        cell.detailTextLabel?.text = String(format: "原始温度:%.1f℃ 体温:%.1f℃", row.orig, row.body)
        cell.detailTextLabel?.textColor = .gray
        cell.detailTextLabel?.adjustsFontSizeToFitWidth = true
        cell.selectionStyle = .none
        return cell
    }
}
