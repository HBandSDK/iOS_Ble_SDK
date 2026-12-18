//
//  VPV3ECGDetailController.swift
//  VeepooBleSDKDemo
//  V3 离线ECG详情：上方关键指标文本，下方 VPV3ECGWaveView 波形（横向滑动浏览整段）
//

import UIKit
import SnapKit

class VPV3ECGDetailController: UIViewController {

    /// 由 VPV3ECGRecordController push 前注入
    var model: VPDeviceECGModel?

    private let infoLabel = UILabel()
    private let waveView = VPV3ECGWaveView()

    override func viewDidLoad() {
        super.viewDidLoad()
        title = "ECG详情"
        view.backgroundColor = .white
        setupUI()
        fillInfo()
    }

    private func setupUI() {
        infoLabel.numberOfLines = 0
        infoLabel.font = .systemFont(ofSize: 13)
        infoLabel.textColor = .darkGray
        view.addSubview(infoLabel)
        infoLabel.snp.makeConstraints {
            $0.top.equalTo(view.safeAreaLayoutGuide).offset(8)
            $0.leading.trailing.equalToSuperview().inset(16)
            $0.bottom.lessThanOrEqualTo(waveView.snp.top).offset(-12)
        }

        view.addSubview(waveView)
        waveView.snp.makeConstraints {
            $0.top.equalTo(view.snp.centerY).offset(24)
            $0.leading.trailing.equalToSuperview()
            $0.bottom.equalTo(view.safeAreaLayoutGuide)
        }
        // 波形黑色背景占满下半区；数据为空时 infoLabel 会给出提示
    }

    private func fillInfo() {
        guard let m = model else {
            infoLabel.text = "无数据"
            return
        }
        let freq = m.uploadFrequency > 0 ? m.uploadFrequency : m.frequency
        var lines: [String] = [
            "测量时间: \(m.date) \(m.testTime)",
            "数据来源(src): \(m.src) 设备: \(m.name) v\(m.version)",
            "持续秒数: \(m.duration)s 频率: \(freq)Hz 上传频率: \(m.uploadFrequency)Hz",
            "平均心率: \(m.aveHeart)  平均HRV: \(m.aveHrv)  平均呼吸率: \(m.aveResRate)",
            "平均QT: \(m.aveQT)  导联信号: \(m.lead)  过滤秒数: \(m.filterCount)",
            "波形点数: \(m.signals.count)",
        ]
        if !m.rrs.isEmpty {
            lines.append("RR间期: \(m.rrs.count) 个")
        }
        // 多诊断字段（存在时展示）
        if !m.riskParamArr.isEmpty {
            lines.append("—— ECG多诊断 ——")
            lines.append("疾病风险(心律失常): \(m.diseaseRisk)  压力指数: \(m.pressureIndex)  疲劳指数: \(m.fatigueIndex)")
            lines.append("心肌炎风险: \(m.myocarditisRisk)  冠心病风险: \(m.chdRisk)  血管硬化风险: \(m.angiosclerosisRisk)")
            lines.append(String(format: "QRS: %dms/%.2fmv  avePWV: %.2fm/s  ST段振幅: %.2fmv", m.qrsTime, m.qrsAmp, m.avePWV, m.stMeanAmp))
            lines.append("SDNN: \(m.diseaseSdnn)ms  RMSSD: \(m.diseaseRmssd)ms")
        }
        // 诊断结果1-8（0 视为未输出，避免一屏全是 0）
        let results = [m.result1, m.result2, m.result3, m.result4, m.result5, m.result6, m.result7, m.result8]
        let resultText = results.enumerated()
            .filter { $0.element != 0 }
            .map { "诊断\($0.offset + 1): \($0.element)" }
            .joined(separator: "  ")
        if !resultText.isEmpty {
            lines.append(resultText)
        }
        infoLabel.text = lines.joined(separator: "\n")

        let freqValue = CGFloat(freq > 0 ? freq : 250)
        waveView.configure(signals: m.signals, frequency: freqValue)
    }
}
