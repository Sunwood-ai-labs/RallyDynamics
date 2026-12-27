# RallyDynamics ロードマップ

毎回、変更する挙動を一つに絞り、前の公開版と同じ条件で走らせます。実装と検証の両方に合格した版から配布します。

[現在の進捗 #15](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/15) · [Milestones](https://github.com/Sunwood-ai-labs/RallyDynamics/milestones) · [検証待ち](https://github.com/Sunwood-ai-labs/RallyDynamics/issues?q=is%3Aissue+is%3Aopen+label%3Avalidation) · [公開版とZIP](https://github.com/Sunwood-ai-labs/RallyDynamics/releases) · [IDから試験状況を見る](/ja/guide/tracking)

## 試験の数値を見る

[CIの実行一覧](https://github.com/Sunwood-ai-labs/RallyDynamics/actions/workflows/ci.yml) からコミットを選ぶと、Summary に制動距離、内圧、ディスク温度、空気抵抗の数値と棒グラフが残ります。棒の長さは各試験の最大値を基準にしています。横ずれと後流の移動量は符号付きです。

この集計はC++17のシミュレーションを対象にしています。UEでの実行と配布ZIPの照合は、各版の検証Issueで確認できます。

## 公開前に動画と数値を照合する

v1.5.0以降は変更ごとに、同じ条件で走らせた前版と候補版のグラフと動画を残します。動画には版、単位、時刻または走行距離を表示します。冒頭、変化の出る場面、末尾を再生して元の数値と照合します。前版では計測できない値と、未確認の条件を記録します。

[四輪の力と滑りを読み出す手順](https://sunwood-ai-labs.github.io/RallyDynamics/ja/guide/articles/v1.5.0-wheel-forces) · [v1.5.0 の試験結果](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/8)

- **v1.5.0**　直進・制動・一定舵角で四輪の力と滑りを重ね、操舵反転と非接地の時点を確認します。
- **v1.6.0**　左右の定常円と5段階の複合滑りで、縦力・横力の合力と摩擦上限を比べます。
- **v1.7.0**　平坦路・上り・下りで停止から後退に切り替え、速度と力の符号を確認します。
- **v1.8.0**　10 m/sと20 m/sで横力が定常値の63%に達する距離を比べます。
- **v1.9.0**　四輪の合力をピーク時、滑走中、滑りを解消して再負荷した後で比べます。

[検証Issueのひな形](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/new?template=validation.md) に実装先、比較条件、CI、測定値と動画の該当秒数を残します。動画は検証用に保管し、GitHubにはプラグインの再現手順と結果を載せます。v1.1.0〜v1.4.0の機能はv1.4.0の配布ZIPから再計測し、[管理Issue #15](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/15) に動画の対応箇所を記録しました。

## 版ごとの判定

[v1.0.0](https://github.com/Sunwood-ai-labs/RallyDynamics/releases/tag/v1.0.0) が比較の出発点です。v1.1.0とv1.2.0には試験の記録を付け、v1.3.0からは実装と受け入れ試験を別々に追跡します。版番号は開発順を表します。公開の有無はリリース一覧、合格状況は各Issueで確認できます。

| 版 | 対象 | 実装 | 検証 | 次へ進む条件 |
|---|---|---|---|---|
| [v1.1.0](https://github.com/Sunwood-ai-labs/RallyDynamics/milestone/1) | 左右で異なる濡れ路面 | [配布版](https://github.com/Sunwood-ai-labs/RallyDynamics/releases/tag/v1.1.0) | [#1](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/1) | 片濡れを左右反転すると横ずれが反転し、制動距離の差は1 mm未満。 |
| [v1.2.0](https://github.com/Sunwood-ai-labs/RallyDynamics/milestone/2) | タイヤ内圧と摩擦補正 | [配布版](https://github.com/Sunwood-ai-labs/RallyDynamics/releases/tag/v1.2.0) | [#2](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/2) | 冷間・高温の圧力を照合し、補正オフで前版と一致。 |
| [v1.3.0](https://github.com/Sunwood-ai-labs/RallyDynamics/milestone/3) | 制動熱とブレーキフェード | [#3](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/3) | [#4](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/4) | 停車と走行で冷え方を比較。フェードの両端と無効時800ステップを照合。 |
| [v1.4.0](https://github.com/Sunwood-ai-labs/RallyDynamics/milestone/4) | 風向と後流の移動 | [#5](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/5) | [#6](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/6) | 風向を反転し、後流の移動方向を照合。無風1,000ステップで前版と比較。 |
| [v1.5.0](https://github.com/Sunwood-ai-labs/RallyDynamics/milestone/5) | 四輪の力と滑りを計測 | [#7](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/7) | [#8](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/8) | 物理側とUEで四輪の値が一致し、読み取りで軌跡が変わらない。 |
| [v1.6.0](https://github.com/Sunwood-ai-labs/RallyDynamics/milestone/6) | 複合スリップの基準試験 | [#9](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/9) | [#10](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/10) | 半径50 mの左右旋回差1%以内。制動5段階で合力上限を守る。 |
| [v1.7.0](https://github.com/Sunwood-ai-labs/RallyDynamics/milestone/7) | 停止と後退のつながり | [#11](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/11) | [#12](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/12) | 平坦・上り下り5%で停止保持と後退を試し、発散や意図しない反転がない。 |
| [v1.8.0](https://github.com/Sunwood-ai-labs/RallyDynamics/milestone/8) | 過渡的なタイヤ応答 | [#13](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/13) | [#14](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/14) | 車速を倍にして横力が定常値の63%に達する距離の差が5%以内。 |
| [v1.9.0](https://github.com/Sunwood-ai-labs/RallyDynamics/milestone/10) | 四輪の摩擦限界 | [#24](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/24) | [#25](https://github.com/Sunwood-ai-labs/RallyDynamics/issues/25) | 128条件すべてで限界後に15〜17%低下し、再負荷時の力がピークの0.1%以内に戻る。 |

## 一つの版を閉じるまで

1. 前のタグと同じ入力、乱数種、時間刻みを固定し、変えてよい値と維持する値を決めます。
2. 単体試験と前版までの回帰試験を実行し、条件と数値を実装Issueに残します。
3. 配布候補ZIPからUE 5.9でビルドし、公開APIの読み値とAI完走を確認します。機器が必要な項目は実機結果と分けます。
4. CI、日英の解説、公開ページを確認してからタグとZIPを公開します。公開先から再取得し、コミットとSHA-256が一致したら検証Issue、続いてMilestoneを閉じます。

不合格なら次の変更の統合を止めます。前のZIPで条件を再現して原因を絞り、修正と同じ入力の試験を残します。公開済みタグは動かさず、必要な修正はパッチ版として配布します。

## 次の候補を選ぶための試験表

[物理の64観点](/ja/guide/physics-checks) と [プラグインの機能・API 42項目](/ja/guide/feature-checks) を比較の材料にします。重なる項目があり、件数は新機能数や達成率を表しません。テストの数値は合格条件案です。実測結果は版ごとの試験記録に分けています。

| 分野 | 物理 | 機能・API | 検証を分ける順序 |
|---|---:|---:|---|
| 四輪計測と摩擦の基準 | [8](/ja/guide/physics-checks#group-1) | [4](/ja/guide/feature-checks#group-1) | 四輪の力 → 荷重依存 → 低速 → 応答距離 |
| 接地面とタイヤ構造 | [6](/ja/guide/physics-checks#group-2) | [3](/ja/guide/feature-checks#group-2) | 接地長 → 骨格の変形 → 縁石 → 路面別の内圧特性 |
| 熱・摩耗・損傷 | [12](/ja/guide/physics-checks#group-3) | [2](/ja/guide/feature-checks#group-3) | 熱収支 → 温度履歴 → 局所摩耗 → 漏気 |
| 路面の水分と走行履歴 | [12](/ja/guide/physics-checks#group-4) | [4](/ja/guide/feature-checks#group-4) | 路温 → 水量 → 排水 → 走行後の路面 |
| サスペンション・操舵・制動 | [7](/ja/guide/physics-checks#group-5) | [4](/ja/guide/feature-checks#group-5) | 舵角 → 反力 → 制動配分 → 熱移動 |
| 動力伝達・空力・故障 | [13](/ja/guide/physics-checks#group-6) | [6](/ja/guide/feature-checks#group-6) | 差動 → 変速 → 空力 → 故障の伝播 |
| AI・再現試験・センサー | — | [18](/ja/guide/feature-checks#group-7) | 入力再現 → ドライバー特性 → 測距 → 回避 |
| 不整地と地盤変形 | [6](/ja/guide/physics-checks#group-8) | [1](/ja/guide/feature-checks#group-8) | 材質 → 沈下 → 轍 → 粒子収支 |

各分野は候補のまとまりです。次のMilestoneには、再現条件と観測値を決めた試験だけを移します。映像制作、コースや車両の配布、ゲーム固有の画面はこのプラグインの対象外です。
