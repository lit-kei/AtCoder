# AtCoder Beginner Contest 487 — 振り返り

- 開催日：2026-12-05
- [コンテスト](https://atcoder.jp/contests/abc487)
- [順位表（LitKei）](https://atcoder.jp/contests/abc487/standings?watching=LitKei)
- 本番結果：**3完（A〜C）、600点、3044位、32:31**
- パフォーマンス：1069
- レート：1065 → 1064（-1）
- 未AC：D（誤答1回）、E（誤答4回）
- 復習：D・Eともに復習AC（復習込み5完）。

| 問題 | 配点 | 本番AC時刻 | 記録 |
|---|---:|---:|---|
| A | 100 | 1:03 | [解法](A/review.md) |
| B | 200 | 3:10 | [解法](B/review.md) |
| C | 300 | 32:31 | [解法](C/review.md) |
| D | 400 | 未AC | [復習AC](D/review.md) |
| E | 450 | 未AC | [復習AC](E/review.md) |

## 振り返り

Cはグリッドの偶奇による状態の簡略化とBFSでAC。Dは復習で最大点にも着目し、平行移動候補の全探索を解消してAC。Eは整数論による解法がほぼ完成していたが、周期境界の実装ミスで本番ACを逃した。周期の切れ目を重点的に検証する。
