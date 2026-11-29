# A - 正三角形 (Equilateral Triangle)

[問題](https://atcoder.jp/contests/joi2027-yo2/tasks/joi2027_yo2_a)

## 結果
本番100点。

## 解法
同じ長さの棒を map で数え、3本そろうたびに正三角形を1個作る。長さごとに独立なので、頻度を3で割った商の総和が最大個数となる。

## 計算量
時間 O(N log N)、空間 O(N)。

## 振り返り
本番で自力AC。頻度管理と貪欲なグループ化で解決した。
