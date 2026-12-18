//
//  VPV3RealtimeSportController.swift
//  VeepooBleSDKDemo
//  V3 当天实时记步展示（readSportData 读取的当天运动汇总）
//

import UIKit
import SnapKit

class VPV3RealtimeSportController: UIViewController, VPV3DataStoreConsumer {

    var store: VPV3ReadDataStore?

    private let tableView = UITableView(frame: .zero, style: .insetGrouped)
    private let emptyLabel = UILabel()

    override func viewDidLoad() {
        super.viewDidLoad()
        title = "当天实时记步"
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

        tableView.rowHeight = 44
        tableView.register(VPV3Value1Cell.self, forCellReuseIdentifier: "Cell")
        tableView.dataSource = self
        view.addSubview(tableView)
        tableView.snp.makeConstraints { $0.edges.equalToSuperview() }

        emptyLabel.isHidden = store?.todaySport != nil
    }
}

extension VPV3RealtimeSportController: UITableViewDataSource {

    func tableView(_ tableView: UITableView, numberOfRowsInSection section: Int) -> Int {
        return store?.todaySport != nil ? 3 : 0
    }

    func tableView(_ tableView: UITableView, cellForRowAt indexPath: IndexPath) -> UITableViewCell {
        let cell = tableView.dequeueReusableCell(withIdentifier: "Cell", for: indexPath)
        let sport = store?.todaySport
        switch indexPath.row {
        case 0:
            cell.textLabel?.text = "步数"
            cell.detailTextLabel?.text = "\(sport?.step ?? 0)"
        case 1:
            cell.textLabel?.text = "距离"
            cell.detailTextLabel?.text = String(format: "%.2f km", sport?.dis ?? 0)
        default:
            cell.textLabel?.text = "卡路里"
            cell.detailTextLabel?.text = String(format: "%.2f kcal", sport?.cal ?? 0)
        }
        cell.detailTextLabel?.textColor = .gray
        cell.selectionStyle = .none
        return cell
    }
}
