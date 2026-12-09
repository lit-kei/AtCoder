#ifndef ONLINE_JUDGE
#define _GLIBCXX_DEBUG
#endif
#include <bits/stdc++.h>
#include <atcoder/dsu>
using namespace atcoder;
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

/*
ufすぎる
*/

void solve() {
    ll N, K;
    cin >> N >> K;
    dsu d(N);
    set<ll> field;
    vl ans(N, -1);
    vl P(N);
    cin >> P;
    rep(i, N) {
        ll e = P[i];
        e--;
        auto it = field.upper_bound(e);
        if (it != field.end()) {
            ll p = *it;
            field.erase(it);
            d.merge(p, e);
        }
        if (d.size(e) >= K) { // K = 1を考慮
            ans[d.leader(e)] = i + 1;
        } else {
            field.insert(e);
        }
    }
    rep(i, N) {
        cout << ans[d.leader(i)] << "\n";
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}
