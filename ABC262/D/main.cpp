#ifndef ONLINE_JUDGE
#define _GLIBCXX_DEBUG
#endif
#include <bits/stdc++.h>
#include <atcoder/modint>
using namespace atcoder;
using mint = modint998244353;
using namespace std;
template<class T> using vc = vector<T>;
using ll = long long;
using vl = vc<ll>;
template<class T>
istream& operator>>(istream& is, vector<T>& v) {
    for (auto& x : v) is >> x;
    return is;
}
#define rep(i,n) for(ll i = 0; i < (n); i++)
#define nfor(i,s,t) for(ll i = s; i < (t); i++)
/*
問題を分割する
ずばり、i個の要素を選んでiの倍数にできる組合せ数を足すだけ
iを決めてから全探索だと1つ当たりi^3時間が必要そうで、全体でN^4でアウト？
*/
void solve() {
    ll N;
    cin >> N;
    vl A(N);
    cin >> A;
    mint ans = 0;
    nfor(i, 1, N+1) {
        vc<vc<mint>> dp(i, vc<mint>(i, 0)); //dp[j][k]は(j+1)個の要素を選んだ時のあまりがk

        rep(j, N) {
            ll e = A[j];
            if (j == 0) {
                dp[0][e % i] = 1;
                continue;
            }
            vc<vc<mint>> add(i, vc<mint>(i, 0));
            add[0][e % i] = 1;
            rep(k, j) {
                if (k >= i-1) break;
                rep(l, i) {
                    add[k+1][(l+e)%i] = dp[k][l];
                }
            }
            rep(k, i) {
                rep(l, i) {
                    dp[k][l] += add[k][l];
                }
            }
        }
        ans += dp[i-1][0];
    }
    cout << ans.val();
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}
