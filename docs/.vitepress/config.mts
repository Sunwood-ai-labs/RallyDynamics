import { defineConfig } from 'vitepress'

export default defineConfig({
  base: '/RallyDynamics/',
  title: 'RallyDynamics',
  description: '6-DOF vehicle dynamics, two-layer tyre thermal/wear, aero slipstream, and LiDAR racing AI plugin for Unreal Engine.',
  lastUpdated: true,
  cleanUrls: true,
  head: [
    ['link', { rel: 'icon', type: 'image/svg+xml', href: '/RallyDynamics/logo.svg' }],
    ['meta', { property: 'og:image', content: 'https://sunwood-ai-labs.github.io/RallyDynamics/header.png' }],
    ['meta', { name: 'twitter:card', content: 'summary_large_image' }],
    ['meta', { name: 'twitter:image', content: 'https://sunwood-ai-labs.github.io/RallyDynamics/header.png' }],
  ],
  themeConfig: {
    logo: '/logo.svg',
    socialLinks: [
      { icon: 'github', link: 'https://github.com/Sunwood-ai-labs/RallyDynamics' },
    ],
    search: {
      provider: 'local',
    },
  },
  locales: {
    root: {
      label: 'English',
      lang: 'en-US',
      themeConfig: {
        nav: [
          { text: 'Getting Started', link: '/guide/getting-started' },
          { text: 'Architecture', link: '/guide/architecture' },
          { text: 'API Reference', link: '/guide/api' },
          { text: 'Data Formats', link: '/guide/data-formats' },
          { text: 'Showcase', link: '/guide/showcase' },
        ],
        sidebar: [
          {
            text: 'Guide',
            items: [
              { text: 'Roadmap', link: '/guide/roadmap' },
              { text: 'Track a check by ID', link: '/guide/tracking' },
              { text: 'Physics checks', link: '/guide/physics-checks' },
              { text: 'Feature and API checks', link: '/guide/feature-checks' },
              { text: 'Getting Started', link: '/guide/getting-started' },
              { text: 'Architecture & Physics', link: '/guide/architecture' },
              { text: 'Blueprint & C++ API', link: '/guide/api' },
              { text: 'Data Formats (cars.txt / track.bin)', link: '/guide/data-formats' },
              { text: 'UE 5.9 Showcase', link: '/guide/showcase' },
            ],
          },
          {
            text: 'Releases & Articles',
            items: [
              { text: 'v1.7.0 Stopping and reversing on slopes', link: '/guide/releases/v1.7.0' },
              { text: 'Measuring slip at rest and movement after brake release', link: '/guide/articles/v1.7.0-braking-to-rest' },
              { text: 'v1.6.0 Cornering and braking tests', link: '/guide/releases/v1.6.0' },
              { text: 'Measure lateral force under braking', link: '/guide/articles/v1.6.0-combined-grip' },
              { text: 'v1.5.0 Wheel forces and slip', link: '/guide/releases/v1.5.0' },
              { text: 'Read individual tyre forces under braking and steering', link: '/guide/articles/v1.5.0-wheel-forces' },
              { text: 'v1.4.0 Wind and wake drift', link: '/guide/releases/v1.4.0' },
              { text: 'Measure where the wake moves in a crosswind', link: '/guide/articles/v1.4.0-wind-and-wake' },
              { text: 'v1.3.0 Brake heat and fade', link: '/guide/releases/v1.3.0' },
              { text: 'Test brake heating and cooling independently', link: '/guide/articles/v1.3.0-brake-heat' },
              { text: 'v1.2.0 Tyre pressure', link: '/guide/releases/v1.2.0' },
              { text: 'Separate temperature effects from pressure effects', link: '/guide/articles/v1.2.0-tyre-pressure' },
              { text: 'v1.1.0 Split-grip braking', link: '/guide/releases/v1.1.0' },
              { text: 'Measure braking on a half-wet straight', link: '/guide/articles/v1.1.0-split-grip' },
              { text: 'v1.0.0 Release Notes', link: '/guide/releases/v1.0.0' },
              { text: 'Introducing RallyDynamics v1.0.0', link: '/guide/articles/v1.0.0-rally-dynamics' },
            ],
          },
        ],
        footer: {
          message: 'Released under the MIT License.',
          copyright: 'Copyright © 2026 Sunwood-ai-labs',
        },
      },
    },
    ja: {
      label: '日本語',
      lang: 'ja-JP',
      title: 'RallyDynamics',
      description: 'Unreal Engine 向け 6自由度車両物理・2層タイヤ熱摩耗・空力スリップストリーム・LiDAR レーシング AI プラグイン。',
      themeConfig: {
        nav: [
          { text: '導入ガイド', link: '/ja/guide/getting-started' },
          { text: 'アーキテクチャ', link: '/ja/guide/architecture' },
          { text: 'APIリファレンス', link: '/ja/guide/api' },
          { text: 'データ形式', link: '/ja/guide/data-formats' },
          { text: 'ショーケース', link: '/ja/guide/showcase' },
        ],
        sidebar: [
          {
            text: 'ガイド',
            items: [
              { text: 'ロードマップ', link: '/ja/guide/roadmap' },
              { text: 'IDから試験状況を見る', link: '/ja/guide/tracking' },
              { text: '物理モデルの試験条件', link: '/ja/guide/physics-checks' },
              { text: '機能・APIの試験条件', link: '/ja/guide/feature-checks' },
              { text: '導入ガイド', link: '/ja/guide/getting-started' },
              { text: 'アーキテクチャ＆物理モデル', link: '/ja/guide/architecture' },
              { text: 'Blueprint / C++ API', link: '/ja/guide/api' },
              { text: 'データ形式 (cars.txt / track.bin)', link: '/ja/guide/data-formats' },
              { text: 'UE 5.9 ショーケース', link: '/ja/guide/showcase' },
            ],
          },
          {
            text: 'リリース・解説記事',
            items: [
              { text: 'v1.7.0 坂道での停止保持と後退', link: '/ja/guide/releases/v1.7.0' },
              { text: '停止中の滑りとブレーキ解除後の動きを分けて測る', link: '/ja/guide/articles/v1.7.0-braking-to-rest' },
              { text: 'v1.6.0 旋回と制動の回帰試験', link: '/ja/guide/releases/v1.6.0' },
              { text: '旋回中の制動でタイヤの横力を測る', link: '/ja/guide/articles/v1.6.0-combined-grip' },
              { text: 'v1.5.0 四輪の力と滑り', link: '/ja/guide/releases/v1.5.0' },
              { text: '制動と旋回で四輪の力を読み分ける', link: '/ja/guide/articles/v1.5.0-wheel-forces' },
              { text: 'v1.4.0 風向と後流の移動', link: '/ja/guide/releases/v1.4.0' },
              { text: '横風で後流の中心がどこに移るかを測る', link: '/ja/guide/articles/v1.4.0-wind-and-wake' },
              { text: 'v1.3.0 制動熱とブレーキフェード', link: '/ja/guide/releases/v1.3.0' },
              { text: 'ブレーキの発熱と冷却を切り分ける', link: '/ja/guide/articles/v1.3.0-brake-heat' },
              { text: 'v1.2.0 タイヤ内圧とグリップ', link: '/ja/guide/releases/v1.2.0' },
              { text: '温度と空気圧の影響を分けて調べる', link: '/ja/guide/articles/v1.2.0-tyre-pressure' },
              { text: 'v1.1.0 左右で異なる路面グリップ', link: '/ja/guide/releases/v1.1.0' },
              { text: '片側だけ濡れた路面で制動距離を比較する', link: '/ja/guide/articles/v1.1.0-split-grip' },
              { text: 'v1.0.0 リリースノート', link: '/ja/guide/releases/v1.0.0' },
              { text: 'RallyDynamics v1.0.0 紹介記事', link: '/ja/guide/articles/v1.0.0-rally-dynamics' },
            ],
          },
        ],
        outlineTitle: '目次',
        docFooter: {
          prev: '前のページ',
          next: '次のページ',
        },
        footer: {
          message: 'MIT License のもとで公開されています。',
          copyright: 'Copyright © 2026 Sunwood-ai-labs',
        },
      },
    },
  },
})
