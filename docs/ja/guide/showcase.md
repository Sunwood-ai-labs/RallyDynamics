# Unreal Engine 5.9 ショーケース

以下のスクリーンショットは、**「熱海ゴースト 6台AIラリーレース（Unreal Engine 5.9 / 全長 13.44 km）」** で `RallyDynamics` プラグインを動作させた実機画面です。

掲載画面の道路は [© OpenStreetMap contributors](https://www.openstreetmap.org/copyright?locale=ja)（ODbL）、地形と遠景は[国土地理院の標高データ・航空写真](https://maps.gsi.go.jp/development/ichiran.html)、建物と一部の道路幅は[3D都市モデル「熱海市・2023年度」（熱海市、国土交通省 Project PLATEAU）](https://www.geospatial.jp/ckan/dataset/plateau-22205-atami-shi-2023)を加工して作成しました。[PLATEAUの利用条件](https://www.mlit.go.jp/plateau/site-policy/)をご覧ください。プラグインの配布ZIPにはゲーム本体や地理データを含みません。

## 6台AIバトル＆リアルタイムテレメトリ HUD

![Unreal Engine 5.9 での6台AIバトルとリアルタイムテレメトリHUD](/screenshots/showcase-chase-hud.jpg)

`FRallyCar` と `FRallyWheel` から直接描画したリアルタイム HUD。車速（146 km/h）・回転数/ギア（G4 / 6458 rpm）・G サークル（0.55G）・4輪表面温度・タイヤ摩耗バー・後流ドラッグを表示しています。

## ウェット区間＆2層タイヤ発熱・摩耗

![お宮噴出ポイントのウェット区間と0.99Gコーナリング時のタイヤ熱・摩耗テレメトリ](/screenshots/showcase-wet-thermal.jpg)

`SetWetness(FromM, ToM, Amount)` による動的ウェット区間と高荷重コーナリング（0.99G）の組み合わせ。タイヤ温度の上昇（73〜83 °C）と摩耗（50〜72%）がリアルタイムに変化します。

## 高速市街地区間＆サスペンション接地

![166 km/h の高速市街地区間と6台順位表](/screenshots/showcase-duob-course.jpg)

166 km/h で駆け抜ける市街地高速区間。`track.bin` の標高・縁石段差クエリとフレーム間補間済みの4輪姿勢（`WheelPose`）で安定した接地と挙動を維持します。

## 全周 13.44 km 6台レース完走リザルト

![全周13.44kmの6台AIレース完走リザルトと後流空気抵抗-9%表示](/screenshots/showcase-race-result.jpg)

全周 13.44 km を6台が台本なしで走り切った完走リザルト。フィニッシュ時点でのスリップストリーム後流（空気抵抗 `-9%`）も記録されています。
