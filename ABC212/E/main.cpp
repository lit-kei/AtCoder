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
#define rep(i,n) for(ll i = 0; i < (n); i++)

void solve() {
    ll N, M, K;
    cin >> N >> M >> K;
    vc<vl> noway(N);
    rep(i, M) {
        ll u, v;
        cin >> u >> v;
        u--; v--;
        noway[u].push_back(v);
        noway[v].push_back(u);
    }

    vc<mint> dp(N, 0);
    dp[0] = 1;
    mint sum = 1;
    rep(i, K) {
        vc<mint> next(N, 0);
        mint nextSum = 0;
        rep(v, N) {
            next[v] = sum - dp[v];
            for(auto i : noway[v]) {
                next[v] -= dp[i];
            }
            nextSum += next[v];
        }
        sum = nextSum;
        rep(v, N) {
            dp[v] = next[v];
        }
    }
    cout << dp[0].val();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
