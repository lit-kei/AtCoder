# 第2回 manuo杯 C - XOR Popcount Mod K (EASY)

## 結果
2026年12月21日開催。A〜E 5完、1575点、24位。
本問 350点、AC 13:43（経過時間）、39 ms / 1.81 MB、44/44ケース正解。C++23 (GCC)。

## 思考過程（本人の振り返り）
popcount(x XOR y) ≡ popcount(x)+popcount(y) (mod 2) が成り立つことに気づいた（本人の記憶による）。そこで各候補を偶奇の2種類に分類し、それぞれ最大値だけを保持すれば十分と判断した。

## 解法
EASY 版では popcount の偶奇に注目する。p(x)=popcount(x) mod 2 とすると、ビットごとの XOR の定義から p(a XOR b)=p(a) XOR p(b)。
各操作で直前の答え b を用いて a=x XOR b を復元し、偶奇別の最大値 mx0, mx1 を更新する。要求される XOR の popcount の偶奇 r に対し、必要な相手の偶奇は r XOR p(a) なので、該当する最大値を取り出す。それを出力し次の b とする。
 
## 計算量
固定幅の64bit整数のpopcountを定数時間とすれば時間 O(N)、追加空間 O(1)。候補をすべて保持せず、偶奇別の最大値に圧縮するのが要点。

## 補足・一般化
popcount(x XOR y)=popcount(x)+popcount(y)-2 popcount(x AND y) なので、mod 2 では共通の1ビットの情報が消える。必要な偶奇は一意に決まり、その分類内の最大値以外は今後の最大値クエリに不要である。
一般の K>2 については補正項が常に0 mod K とは限らないため、同じ2分類の方法をそのまま使うことはできない。HARD版の解法には踏み込まない。

[問題](https://www.share-oj.net/contests/0V24J7gOdH2aNmMsmsnnfZ/C) / [AC提出](https://www.share-oj.net/contests/0V24J7gOdH2aNmMsmsnnfZ/submissions/58Xcm77iubBepM9PmRFlUt?from=standings)
