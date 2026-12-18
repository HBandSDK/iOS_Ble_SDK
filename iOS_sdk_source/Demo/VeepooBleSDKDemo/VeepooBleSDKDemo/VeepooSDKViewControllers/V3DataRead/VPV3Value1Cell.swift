//
//  VPV3Value1Cell.swift
//  VeepooBleSDKDemo
//  V3 展示页共用键值行：register(UITableViewCell.self) 出队的 cell 固定为 .default
//  样式（detailTextLabel 为 nil，右侧数值静默丢失），需键值行的页面统一用本子类。
//

import UIKit

class VPV3Value1Cell: UITableViewCell {

    override init(style: UITableViewCell.CellStyle, reuseIdentifier: String?) {
        super.init(style: .value1, reuseIdentifier: reuseIdentifier)
        detailTextLabel?.textColor = .gray
        detailTextLabel?.adjustsFontSizeToFitWidth = true
    }

    required init?(coder: NSCoder) {
        fatalError("init(coder:) has not been implemented")
    }
}
