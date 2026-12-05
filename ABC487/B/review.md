# ABC487 B — パンの満足度

- [問題文](https://atcoder.jp/contests/abc487/tasks/abc487_b)
- **結果：AC / 200点 / 3:10**
- [AC提出](https://atcoder.jp/contests/abc487/submissions/81272893)
- [main.cpp](main.cpp)：本人提供の最終ACコード

## 解法

満足度は初項 A、公比 1/2 の等比数列。有限和は常に 2A 未満なので B >= 2A なら -1。そうでなければ満足度を加算しながら半減させ、初めて B 以上になった枚数を出力する。

## 計算量

必要枚数を k として時間 O(k)、空間 O(1)。制約下では k は高々8。
