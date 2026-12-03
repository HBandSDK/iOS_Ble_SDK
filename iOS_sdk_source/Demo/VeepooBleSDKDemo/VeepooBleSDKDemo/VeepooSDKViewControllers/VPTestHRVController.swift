//
//  VPTestHRVController.swift
//  VeepooBleSDKDemo
//
//  Created by fengye on 2026/12/3.
//  Copyright © 2026 veepoo. All rights reserved.
//

import UIKit

class VPTestHRVController: UIViewController, UITableViewDelegate, UITableViewDataSource {

    private var dayIndex = 0
    private var hrvArray = [[String: String]]()

    private lazy var dateLabel: UILabel = {
        let label = UILabel()
        label.textAlignment = .center
        label.font = .systemFont(ofSize: 15)
        return label
    }()

    private lazy var tableView: UITableView = {
        let tableView = UITableView(frame: .zero, style: .plain)
        tableView.dataSource = self
        tableView.delegate = self
        return tableView
    }()

    override func viewDidLoad() {
        super.viewDidLoad()
        title = "HRV"
        view.backgroundColor = .white
        setupUI()
        obtainOneDayHrvData()
    }

    private func setupUI() {
        let lastButton = UIButton(type: .system)
        lastButton.setTitle("上一天", for: .normal)
        lastButton.addTarget(self, action: #selector(selectLastDateAction), for: .touchUpInside)

        let nextButton = UIButton(type: .system)
        nextButton.setTitle("下一天", for: .normal)
        nextButton.addTarget(self, action: #selector(selectNextDateAction), for: .touchUpInside)

        let tipLabel = UILabel()
        tipLabel.text = "当前日期每分钟的HRV值"
        tipLabel.font = .systemFont(ofSize: 15)

        [lastButton, dateLabel, nextButton, tipLabel, tableView].forEach {
            view.addSubview($0)
            $0.translatesAutoresizingMaskIntoConstraints = false
        }

        NSLayoutConstraint.activate([
            dateLabel.topAnchor.constraint(equalTo: view.safeAreaLayoutGuide.topAnchor, constant: 20),
            dateLabel.centerXAnchor.constraint(equalTo: view.centerXAnchor),
            dateLabel.widthAnchor.constraint(equalToConstant: 100),
            dateLabel.heightAnchor.constraint(equalToConstant: 30),

            lastButton.centerYAnchor.constraint(equalTo: dateLabel.centerYAnchor),
            lastButton.trailingAnchor.constraint(equalTo: dateLabel.leadingAnchor, constant: -15),
            lastButton.widthAnchor.constraint(equalToConstant: 60),

            nextButton.centerYAnchor.constraint(equalTo: dateLabel.centerYAnchor),
            nextButton.leadingAnchor.constraint(equalTo: dateLabel.trailingAnchor, constant: 15),
            nextButton.widthAnchor.constraint(equalToConstant: 60),

            tipLabel.topAnchor.constraint(equalTo: dateLabel.bottomAnchor, constant: 20),
            tipLabel.leadingAnchor.constraint(equalTo: view.leadingAnchor, constant: 16),
            tipLabel.trailingAnchor.constraint(equalTo: view.trailingAnchor, constant: -16),

            tableView.topAnchor.constraint(equalTo: tipLabel.bottomAnchor, constant: 10),
            tableView.leadingAnchor.constraint(equalTo: view.leadingAnchor),
            tableView.trailingAnchor.constraint(equalTo: view.trailingAnchor),
            tableView.bottomAnchor.constraint(equalTo: view.bottomAnchor)
        ])
    }

    @objc private func selectLastDateAction() {
        dayIndex -= 1
        obtainOneDayHrvData()
    }

    @objc private func selectNextDateAction() {
        dayIndex += 1
        obtainOneDayHrvData()
    }

    private func obtainOneDayHrvData() {
        let date = dayIndex.getOneDayDateString()
        dateLabel.text = date
        let tableID = VPBleCentralManage.sharedBleManager().peripheralModel.deviceAddress
        guard let list = VPDataBaseOperation.veepooSDKGetDeviceHrvData(withDate: date, andTableID: tableID) else {
            hrvArray = []
            tableView.reloadData()
            return
        }
        let dicts = list as? [[String: Any]] ?? [] // HRV如果是255属于无效值
        hrvArray = dicts.compactMap { dict in
            guard let time = dict["time"] as? String, let value = dict["hrvValue"] as? String else {
                return nil
            }
            return ["time": time, "hrvValue": value]
        }.sorted { $0["time"] ?? "" > $1["time"] ?? "" }
        tableView.reloadData()
    }

    // MARK: - tableView 代理

    func tableView(_ tableView: UITableView, numberOfRowsInSection section: Int) -> Int {
        return hrvArray.count
    }

    func tableView(_ tableView: UITableView, cellForRowAt indexPath: IndexPath) -> UITableViewCell {
        var cell = tableView.dequeueReusableCell(withIdentifier: "Cell")
        if cell == nil {
            cell = UITableViewCell(style: .value1, reuseIdentifier: "Cell")
        }
        let dict = hrvArray[indexPath.row]
        cell?.textLabel?.text = dict["time"]
        cell?.detailTextLabel?.text = dict["hrvValue"]
        return cell!
    }
}
