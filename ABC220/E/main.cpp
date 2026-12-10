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
#define rep(i,n) for(ll i = 0; i < (n); i++)

/*
木は対称性のある二分木
頂点1を根とすると、深さはN
深さがiだと幅は2^i
*/

void solve() {
    ll N, D;
    cin >> N >> D;
    mint ans = 0;
    vc<mint> rui(max(N, D) + 1, 1);
    rep(i, max(N, D)) {
        rui[i+1] = 2 * rui[i];
    }

    rep(i, N) {
        mint tmp = 0;
        ll up = min(i, D);
        ll kmn = max(0LL, (D - N + i + 2) / 2);
        if (kmn > up) continue;
        if (kmn == 0) {
            tmp += rui[D] + rui[D - kmn - 1];
        } else {
            tmp += rui[D - kmn];
        }
        if (up != D) tmp -= rui[D - up - 1];
        tmp *= rui[i];
        ans += tmp;
    }
    cout << ans.val();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
