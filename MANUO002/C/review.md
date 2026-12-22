# 第2回 manuo杯 C - XOR Popcount Mod K (EASY)

## 結果
2026年12月21日開催。A〜E 5完、1575点、24位。
本問 350点、AC 13:43（経過時間）、39 ms / 1.81 MB、44/44ケース正解。C++23 (GCC)。

## 解法
EASY 版では popcount の偶奇に注目する。p(x)=popcount(x) mod 2 とすると、ビットごとの XOR の定義から p(a XOR b)=p(a) XOR p(b)。
各操作で直前の答え b を用いて a=x XOR b を復元し、偶奇別の最大値 mx0, mx1 を更新する。要求される XOR の popcount の偶奇 r に対し、必要な相手の偶奇は r XOR p(a) なので、該当する最大値を取り出す。それを出力し次の b とする。
 
## 計算量
固定幅の64bit整数のpopcountを定数時間とすれば時間 O(N)、追加空間 O(1)。候補をすべて保持せず、偶奇別の最大値に圧縮するのが要点。

※ 解法の説明は提出コードから整理したもの（当時の本人の思考過程は未確認）。

[問題](https://www.share-oj.net/contests/0V24J7gOdH2aNmMsmsnnfZ/C) / [AC提出](https://www.share-oj.net/contests/0V24J7gOdH2aNmMsmsnnfZ/submissions/58Xcm77iubBepM9PmRFlUt?from=standings)
