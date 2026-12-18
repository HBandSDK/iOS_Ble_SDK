//
//  VPV3ECGWaveView.swift
//  VeepooBleSDKDemo
//  V3 离线ECG波形视图：UIScrollView 承载整段波形，横向滑动浏览
//
//  结构参照 多导心电/VPECGMultiLeadChartReportView 的三段方案（容器 + 滚动 + draw(_:) 折线），
//  但不定标为 250Hz/mV 假设：signals 按 min/max 归一化铺满高度，x 步长按实际频率换算
//  （默认 250Hz，每秒 6pt，约等于心电纸 25mm/s 的观感）。
//

import UIKit

class VPV3ECGWaveView: UIView {

    private let scrollView = UIScrollView()
    private let lineView = VPV3ECGWaveLineView()

    private var signals: [Double] = []
    private var ptPerSample: CGFloat = 6.0 / 250.0

    override init(frame: CGRect) {
        super.init(frame: frame)
        // 黑底绿线的 ECG 观感
        backgroundColor = UIColor(red: 0.08, green: 0.10, blue: 0.08, alpha: 1)
        scrollView.showsHorizontalScrollIndicator = true
        scrollView.alwaysBounceHorizontal = true
        addSubview(scrollView)
        lineView.backgroundColor = .clear
        scrollView.addSubview(lineView)
    }

    required init?(coder: NSCoder) {
        fatalError("init(coder:) has not been implemented")
    }

    /// 配置波形数据；frequency 为采样/上传频率(Hz)，0 或异常值按 250 处理
    func configure(signals: [NSNumber]?, frequency: CGFloat) {
        self.signals = (signals ?? []).map { $0.doubleValue }
        let freq = frequency > 0 ? frequency : 250
        ptPerSample = 6.0 / freq
        setNeedsLayout()
    }

    override func layoutSubviews() {
        super.layoutSubviews()
        scrollView.frame = bounds
        relayoutContent()
    }

    private func relayoutContent() {
        guard bounds.height > 0 else { return }
        let width = max(CGFloat(signals.count) * ptPerSample, bounds.width)
        lineView.frame = CGRect(x: 0, y: 0, width: width, height: bounds.height)
        lineView.signals = signals
        lineView.ptPerSample = ptPerSample
        scrollView.contentSize = CGSize(width: width, height: bounds.height)
    }
}

/// 单条折线绘制视图（draw(_:) 全量绘制，供滚动容器承载）
class VPV3ECGWaveLineView: UIView {

    var signals: [Double] = [] { didSet { setNeedsDisplay() } }
    var ptPerSample: CGFloat = 6.0 / 250.0

    override func draw(_ rect: CGRect) {
        guard signals.count > 1, bounds.width > 1 else { return }
        guard let context = UIGraphicsGetCurrentContext() else { return }

        // 参考基线（中线）
        context.setStrokeColor(UIColor.white.withAlphaComponent(0.25).cgColor)
        context.setLineWidth(0.5)
        context.move(to: CGPoint(x: 0, y: bounds.midY))
        context.addLine(to: CGPoint(x: bounds.width, y: bounds.midY))
        context.strokePath()

        // min/max 归一化铺满高度（上下留 8% 边距）
        var minValue = signals[0]
        var maxValue = signals[0]
        for v in signals {
            if v < minValue { minValue = v }
            if v > maxValue { maxValue = v }
        }
        let range = maxValue - minValue
        let topInset = bounds.height * 0.08
        let drawable = bounds.height - topInset * 2

        let path = UIBezierPath()
        path.lineWidth = 1.0
        path.lineJoinStyle = .round
        path.lineCapStyle = .round
        UIColor(red: 0.2, green: 0.9, blue: 0.45, alpha: 1).setStroke()
        for (i, v) in signals.enumerated() {
            let x = CGFloat(i) * ptPerSample
            let ratio = range > 0 ? CGFloat((v - minValue) / range) : 0.5
            let y = topInset + (1 - ratio) * drawable
            if i == 0 {
                path.move(to: CGPoint(x: x, y: y))
            } else {
                path.addLine(to: CGPoint(x: x, y: y))
            }
        }
        path.stroke()
    }
}
