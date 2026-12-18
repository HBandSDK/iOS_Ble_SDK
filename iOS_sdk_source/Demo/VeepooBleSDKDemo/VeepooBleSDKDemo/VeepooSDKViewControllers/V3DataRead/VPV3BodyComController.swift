//
//  VPV3BodyComController.swift
//  VeepooBleSDKDemo
//  V3 身体成分记录展示：记录列表，点击弹全字段详情
//

import UIKit
import SnapKit

class VPV3BodyComController: UIViewController, VPV3DataStoreConsumer {

    var store: VPV3ReadDataStore?

    private let tableView = UITableView(frame: .zero, style: .insetGrouped)
    private let emptyLabel = UILabel()

    override func viewDidLoad() {
        super.viewDidLoad()
        title = "身体成分记录"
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

        emptyLabel.isHidden = !(store?.bodyComs.isEmpty ?? true)
    }
}

extension VPV3BodyComController: UITableViewDataSource, UITableViewDelegate {

    func tableView(_ tableView: UITableView, numberOfRowsInSection section: Int) -> Int {
        return store?.bodyComs.count ?? 0
    }

    func tableView(_ tableView: UITableView, cellForRowAt indexPath: IndexPath) -> UITableViewCell {
        let cell = tableView.dequeueReusableCell(withIdentifier: "Cell", for: indexPath)
        guard let m = store?.bodyComs[indexPath.row] else { return cell }
        cell.textLabel?.text = "\(m.date) \(m.testTime)"
        cell.detailTextLabel?.text = String(format: "体重:%dkg BMI:%.1f 体脂率:%.1f%%", m.weight, m.bmi, m.bodyFatPercentage)
        cell.detailTextLabel?.textColor = .gray
        cell.detailTextLabel?.adjustsFontSizeToFitWidth = true
        cell.accessoryType = .disclosureIndicator
        return cell
    }

    func tableView(_ tableView: UITableView, didSelectRowAt indexPath: IndexPath) {
        tableView.deselectRow(at: indexPath, animated: true)
        guard let m = store?.bodyComs[indexPath.row] else { return }
        let gender = m.gender != 0 ? "男" : "女"
        let src = m.src != 0 ? "设备端测量" : "APP测量"
        let message = """
        测量日期: \(m.date) \(m.testTime)
        来源: \(src) CRC: \(m.crc) 类型标志: \(m.type)
        体重: \(m.weight)kg 身高: \(m.height)cm 性别: \(gender)
        BMI: \(m.bmi)
        体脂率: \(m.bodyFatPercentage)% 脂肪量: \(m.fatMass)kg
        去脂体重: \(m.leanBodyMass)kg
        肌肉率: \(m.muscleRate)% 肌肉量: \(m.muscleMass)kg
        皮下脂肪: \(m.subcutaneousFat)%
        体内水分: \(m.bodyMoisture)% 含水量: \(m.waterContent)kg
        骨骼肌率: \(m.skeletalMuscleRate)% 骨量: \(m.boneMass)kg
        蛋白质: \(m.proportionOfProtein)% / \(m.proteinAmount)kg
        基础代谢率: \(m.basalMetabolicRate)kcal
        """
        let alert = UIAlertController(title: "身体成分记录", message: message, preferredStyle: .alert)
        alert.addAction(UIAlertAction(title: "知道了", style: .default))
        present(alert, animated: true)
    }
}
