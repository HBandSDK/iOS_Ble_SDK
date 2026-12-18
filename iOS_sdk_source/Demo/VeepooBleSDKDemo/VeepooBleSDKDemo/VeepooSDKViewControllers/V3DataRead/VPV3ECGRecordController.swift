//
//  VPV3ECGRecordController.swift
//  VeepooBleSDKDemo
//  V3 离线ECG记录展示：记录列表，点击进入详情页（指标 + 波形）
//

import UIKit
import SnapKit

class VPV3ECGRecordController: UIViewController, VPV3DataStoreConsumer {

    var store: VPV3ReadDataStore?

    private let tableView = UITableView(frame: .zero, style: .insetGrouped)
    private let emptyLabel = UILabel()

    override func viewDidLoad() {
        super.viewDidLoad()
        title = "离线ECG记录"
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

        emptyLabel.isHidden = !(store?.ecgs.isEmpty ?? true)
    }
}

extension VPV3ECGRecordController: UITableViewDataSource, UITableViewDelegate {

    func tableView(_ tableView: UITableView, numberOfRowsInSection section: Int) -> Int {
        return store?.ecgs.count ?? 0
    }

    func tableView(_ tableView: UITableView, cellForRowAt indexPath: IndexPath) -> UITableViewCell {
        let cell = tableView.dequeueReusableCell(withIdentifier: "Cell", for: indexPath)
        guard let m = store?.ecgs[indexPath.row] else { return cell }
        cell.textLabel?.text = "\(m.date) \(m.testTime)"
        cell.detailTextLabel?.text = "时长:\(m.duration)s 平均心率:\(m.aveHeart) 来源:\(m.src)"
        cell.detailTextLabel?.textColor = .gray
        cell.detailTextLabel?.adjustsFontSizeToFitWidth = true
        cell.accessoryType = .disclosureIndicator
        return cell
    }

    func tableView(_ tableView: UITableView, didSelectRowAt indexPath: IndexPath) {
        tableView.deselectRow(at: indexPath, animated: true)
        let detail = VPV3ECGDetailController()
        detail.model = store?.ecgs[indexPath.row]
        navigationController?.pushViewController(detail, animated: true)
    }
}
