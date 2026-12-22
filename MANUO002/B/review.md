# 第2回 manuo杯 B - Collatz Conjecture: Verified.

## 結果
2026年12月21日開催。200点、AC 3:50。C++23 (GCC)。

## 解法
各入力値に対し、偶数なら n/2、奇数なら 3n+1 を適用する操作を最大M回シミュレートする。1に到達したら次の値へ進み、到達しない値があれば直ちにNo。全て成功すればYes。最悪時間 O(NM)、追加空間 O(1)。実行3ms、27/27ケースAC。

[問題](https://www.share-oj.net/contests/0V24J7gOdH2aNmMsmsnnfZ/B) / [AC提出](https://www.share-oj.net/contests/0V24J7gOdH2aNmMsmsnnfZ/submissions/6TZtGUTvGQpEmt8nj6jc5z?from=standings)
