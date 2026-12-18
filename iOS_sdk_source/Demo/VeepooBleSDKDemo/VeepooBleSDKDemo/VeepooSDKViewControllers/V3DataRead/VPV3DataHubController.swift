//
//  VPV3DataHubController.swift
//  VeepooBleSDKDemo
//  V3 已读数据展示入口：按业务类型列出条数，点击进入对应展示页
//
//  数据来自 VPV3DataReadController 的内存数据仓（V3 链路无持久化），push 前以属性注入；
//  viewWillAppear 刷新计数，读取页完成新读取后返回本页即可看到最新条数。
//

import UIKit
import SnapKit

class VPV3DataHubController: UIViewController {

    /// 由 VPV3DataReadController push 前注入
    var store: VPV3ReadDataStore?

    private let tableView = UITableView(frame: .zero, style: .insetGrouped)

    /// (标题, 条数描述, 目标页构造器)
    private var rows: [(title: String, detail: String, make: () -> UIViewController)] = []

    override func viewDidLoad() {
        super.viewDidLoad()
        title = "已读数据"
        view.backgroundColor = .systemBackground
        tableView.rowHeight = 50
        tableView.register(VPV3Value1Cell.self, forCellReuseIdentifier: "Cell")
        tableView.dataSource = self
        tableView.delegate = self
        view.addSubview(tableView)
        tableView.snp.makeConstraints { $0.edges.equalToSuperview() }
        reloadRows()
    }

    override func viewWillAppear(_ animated: Bool) {
        super.viewWillAppear(animated)
        reloadRows()
        tableView.reloadData()
    }

    private func reloadRows() {
        guard let store = store else { return }
        rows = [
            (title: "睡眠数据",
             detail: "\(store.sleepDayCount) 天 / \(store.sleepRecordCount) 条",
             make: { [weak self] in self?.makeChild(VPV3SleepDataController.self) ?? UIViewController() }),
            (title: "日常数据（5分钟粒度）",
             detail: "\(store.dailyDayCount) 天",
             make: { [weak self] in self?.makeChild(VPV3DailyDataController.self) ?? UIViewController() }),
            (title: "体温数据",
             detail: "\(store.tempDayCount) 天",
             make: { [weak self] in self?.makeChild(VPV3TempDataController.self) ?? UIViewController() }),
            (title: "当天实时记步",
             detail: store.todaySport != nil ? "已读取" : "未读取",
             make: { [weak self] in self?.makeChild(VPV3RealtimeSportController.self) ?? UIViewController() }),
            (title: "离线运动记录",
             detail: "\(store.sports.count) 条 / GPS \(store.gpsSports.count) 条",
             make: { [weak self] in self?.makeChild(VPV3SportRecordController.self) ?? UIViewController() }),
            (title: "离线ECG记录",
             detail: "\(store.ecgs.count) 条",
             make: { [weak self] in self?.makeChild(VPV3ECGRecordController.self) ?? UIViewController() }),
            (title: "身体成分记录",
             detail: "\(store.bodyComs.count) 条",
             make: { [weak self] in self?.makeChild(VPV3BodyComController.self) ?? UIViewController() }),
        ]
        // 空数据提示 footer
        if store.isEmpty {
            let footer = UIView(frame: CGRect(x: 0, y: 0, width: Width, height: 60))
            let label = UILabel()
            label.text = "暂无数据，请先在上一页读取"
            label.textColor = .lightGray
            label.textAlignment = .center
            label.font = .systemFont(ofSize: 14)
            footer.addSubview(label)
            label.snp.makeConstraints { $0.edges.equalToSuperview() }
            tableView.tableFooterView = footer
        } else {
            tableView.tableFooterView = nil
        }
    }

    /// 统一构造子页面并注入 store
    private func makeChild<T: UIViewController>(_ type: T.Type) -> T {
        let vc = type.init()
        if let child = vc as? VPV3DataStoreConsumer {
            child.store = store
        }
        return vc
    }
}

/// 需要 store 注入的展示页统一实现此协议
protocol VPV3DataStoreConsumer: AnyObject {
    var store: VPV3ReadDataStore? { get set }
}

extension VPV3DataHubController: UITableViewDataSource, UITableViewDelegate {

    func tableView(_ tableView: UITableView, numberOfRowsInSection section: Int) -> Int {
        return rows.count
    }

    func tableView(_ tableView: UITableView, cellForRowAt indexPath: IndexPath) -> UITableViewCell {
        let cell = tableView.dequeueReusableCell(withIdentifier: "Cell", for: indexPath)
        let row = rows[indexPath.row]
        cell.textLabel?.text = row.title
        cell.detailTextLabel?.text = row.detail
        cell.detailTextLabel?.textColor = .gray
        cell.detailTextLabel?.adjustsFontSizeToFitWidth = true
        cell.accessoryType = .disclosureIndicator
        return cell
    }

    func tableView(_ tableView: UITableView, didSelectRowAt indexPath: IndexPath) {
        tableView.deselectRow(at: indexPath, animated: true)
        navigationController?.pushViewController(rows[indexPath.row].make(), animated: true)
    }
}
