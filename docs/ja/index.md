---
layout: home

hero:
  name: RallyDynamics
  text: Unreal Engine 向け 6自由度車両物理 & AIレースプラグイン
  tagline: 2層タイヤ温度・摩耗、空力スリップストリーム、路面摩擦マップ、LiDAR レーシング AI を UE 非依存の C++17 コアで実装し、Unreal Engine 向けにラップしたデータ駆動プラグイン。
  image:
    src: /logo.svg
    alt: RallyDynamics Logo
  actions:
    - theme: brand
      text: 導入ガイド
      link: /ja/guide/getting-started
    - theme: alt
      text: UE 5.9 ショーケース
      link: /ja/guide/showcase
    - theme: alt
      text: GitHub
      link: https://github.com/Sunwood-ai-labs/RallyDynamics

features:
  - icon: 🏎️
    title: 6自由度剛体 & 4輪サスペンション
    details: ばね下質量・ばね/ダンパー・ロール剛性（ARB）・バンプ/ドループストッパー・キャンバー変化・動的荷重移動を実装。
  - icon: 🔥
    title: 2層タイヤ温度 & 摩耗モデル
    details: 複合スリップ摩擦円と荷重感度に加え、表面温度・内部温度の2層熱モデルと倍率調整可能なタイヤ摩耗を備えます。
  - icon: 💨
    title: 空力 & スリップストリーム後流
    details: 前後ダウンフォースに加え、先行車後流による空気抵抗低減とフロントダウンフォース変化を再現します。
  - icon: 🤖
    title: 台本なし LiDAR レーシング AI
    details: 走行ライン計画・LiDAR 周辺認識・性格パラメータ（Persona）に基づく追い越し/ブロック状態遷移で自律走行します。
---

<div style="margin: 2rem auto 0; max-width: 1152px;">
  <img src="/header.png" alt="RallyDynamics — Unreal Engine 5.9 向け 6自由度車両物理 & レーシング AI プラグイン" style="width: 100%; border-radius: 14px; box-shadow: 0 12px 32px rgba(0, 0, 0, 0.25);" />
</div>

