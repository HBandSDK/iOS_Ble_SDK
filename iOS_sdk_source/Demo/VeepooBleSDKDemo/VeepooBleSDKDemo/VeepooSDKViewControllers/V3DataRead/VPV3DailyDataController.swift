//
//  VPV3DailyDataController.swift
//  VeepooBleSDKDemo
//  V3 日常数据展示：前一天/后一天翻页（沿用 demo 日期翻页惯例），
//  查看今天时把「当天实时记步」置顶，下面是 5 分钟粒度数据块列表
//
//  position 语义：5分钟一块，一天最大 288（读取时按需增量，见 VPV3DataReadController）。
//

import UIKit
import SnapKit

class VPV3DailyDataController: UIViewController, VPV3DataStoreConsumer {

    var store: VPV3ReadDataStore?

    private let prevButton = UIButton(type: .system)
    private let nextButton = UIButton(type: .system)
    private let dateLabel = UILabel()
    private let tableView = UITableView(frame: .zero, style: .plain)
    private let emptyLabel = UILabel()

    /// 已读到日常数据的天（升序）
    private var availableDays: [Int] = []
    /// 当前查看的天在 availableDays 中的下标
    private var dayIndex = 0

    override func viewDidLoad() {
        super.viewDidLoad()
        title = "日常数据"
        view.backgroundColor = .white
        availableDays = Array((store?.dailys ?? [:]).keys).sorted()
        setupUI()
        reload()
    }

    private var currentDay: Int? {
        return availableDays.indices.contains(dayIndex) ? availableDays[dayIndex] : nil
    }

    private func setupUI() {
        prevButton.setTitle("前一天", for: .normal)
        prevButton.addTarget(self, action: #selector(prevDayAction), for: .touchUpInside)
        nextButton.setTitle("后一天", for: .normal)
        nextButton.addTarget(self, action: #selector(nextDayAction), for: .touchUpInside)
        dateLabel.textAlignment = .center
        dateLabel.font = .systemFont(ofSize: 14)

        let header = UIView()
        header.backgroundColor = .white
        view.addSubview(header)
        header.snp.makeConstraints {
            $0.top.equalTo(view.safeAreaLayoutGuide)
            $0.leading.trailing.equalToSuperview()
            $0.height.equalTo(44)
        }
        header.addSubview(prevButton)
        header.addSubview(dateLabel)
        header.addSubview(nextButton)
        prevButton.snp.makeConstraints {
            $0.leading.equalToSuperview().offset(16)
            $0.centerY.equalToSuperview()
        }
        nextButton.snp.makeConstraints {
            $0.trailing.equalToSuperview().offset(-16)
            $0.centerY.equalToSuperview()
        }
        dateLabel.snp.makeConstraints {
            $0.center.equalToSuperview()
            $0.leading.greaterThanOrEqualTo(prevButton.snp.trailing).offset(8)
            $0.trailing.lessThanOrEqualTo(nextButton.snp.leading).offset(-8)
        }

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
        tableView.snp.makeConstraints {
            $0.top.equalTo(header.snp.bottom)
            $0.leading.trailing.bottom.equalToSuperview()
        }
    }

    // MARK: - 翻页与刷新

    @objc private func prevDayAction() {
        guard dayIndex > 0 else { return }
        dayIndex -= 1
        reload()
    }

    @objc private func nextDayAction() {
        guard dayIndex < availableDays.count - 1 else { return }
        dayIndex += 1
        reload()
    }

    private func reload() {
        guard let store = store, let day = currentDay, let daily = store.dailys[day] else {
            dateLabel.text = "--"
            emptyLabel.isHidden = false
            tableView.reloadData()
            return
        }
        let dateStr: String = daily.date ?? ""
        dateLabel.text = dateStr.isEmpty ? VPV3DayLabel(day) : "\(VPV3DayLabel(day)) (\(dateStr))"
        emptyLabel.isHidden = true
        tableView.reloadData()
    }

    /// 查看今天且已读取实时记步时，第一个 section 显示当天实时记步
    private var hasSportSection: Bool {
        guard let day = currentDay, day == 0, let store = store else { return false }
        return store.todaySport != nil
    }
}

extension VPV3DailyDataController: UITableViewDataSource {

    func numberOfSections(in tableView: UITableView) -> Int {
        return hasSportSection ? 2 : 1
    }

    func tableView(_ tableView: UITableView, numberOfRowsInSection section: Int) -> Int {
        if hasSportSection && section == 0 {
            return 3
        }
        return store?.dailys[currentDay ?? -1]?.fiveArray.count ?? 0
    }

    func tableView(_ tableView: UITableView, titleForHeaderInSection section: Int) -> String? {
        if hasSportSection && section == 0 {
            return "当天实时记步"
        }
        return "5分钟粒度数据"
    }

    func tableView(_ tableView: UITableView, cellForRowAt indexPath: IndexPath) -> UITableViewCell {
        let cell = tableView.dequeueReusableCell(withIdentifier: "Cell", for: indexPath)
        if hasSportSection && indexPath.section == 0 {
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
        } else {
            guard let block = store?.dailys[currentDay ?? -1]?.fiveArray[indexPath.row] else { return cell }
            let minutes = Int(block.time)
            if minutes == 0xFFFF {
                cell.textLabel?.text = "无效时间点"
                cell.detailTextLabel?.text = ""
            } else {
                cell.textLabel?.text = String(format: "%02d:%02d", minutes / 60, minutes % 60)
                cell.detailTextLabel?.text = String(format: "步数:%d 距离:%.2fkm 卡路里:%.1fkcal", block.step, block.dis, block.cal)
            }
            cell.detailTextLabel?.textColor = .gray
            cell.detailTextLabel?.adjustsFontSizeToFitWidth = true
        }
        cell.selectionStyle = .none
        return cell
    }
}
