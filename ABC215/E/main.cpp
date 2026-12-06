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
using pll = pair<ll, ll>;
#define rep(i,n) for(ll i = 0; i < (n); i++)

void solve() {
    ll N;
    cin >> N;
    vc<vc<mint>> dp(1024, vc<mint>(10, 0));
    map<pll, mint> add;
    rep(i, N) {
        char e;
        cin >> e;
        ll index = (e - 'A');
        if (i == 0) {
            dp[(1 << index)][index]++;
        } else {
            add[{1 << index, index}]++;
            rep(j, 1024) {
                if ((j >> index) % 2 == 1) {
                    add[{j, index}] += dp[j][index];
                } else {
                    mint tmp = 0;
                    rep(k, 10) {
                        tmp += dp[j][k];
                    }
                    add[{(j | (1 << index)), index}] += tmp;
                }
            }
            while (!add.empty()) {
                auto it = add.begin();
                auto [key, value] = *it;
                dp[key.first][key.second] += value;
                add.erase(it);
            }
        }
    }
    mint ans = 0;
    rep(i, 1024) {
        rep(j, 10) {
            ans += dp[i][j];
        }
    }
    cout << ans.val();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
