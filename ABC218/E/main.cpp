#ifndef ONLINE_JUDGE
#define _GLIBCXX_DEBUG
#endif
#include <bits/stdc++.h>
#include <atcoder/dsu>
using namespace atcoder;
using namespace std;
template<class T> using vc = vector<T>;
using ll = long long;
#define rep(i,n) for(ll i = 0; i < (n); i++)
#define nall(a) (a).begin(),(a).end()

void solve() {
    ll N, M;
    cin >> N >> M;
    vc<tuple<ll, ll, ll>> E(M);
    ll sum = 0;
    rep(i, M) {
        ll a, b, c;
        cin >> a >> b >> c;
        a--; b--;
        if (a > b) swap(a, b);
        sum += c;
        E[i] = {c, a, b};
    }
    sort(nall(E));
    dsu d(N);
    rep(i, M) {
        auto [c, a, b] = E[i];
        if (d.size(0) == N && c >= 0) break;
        if (d.same(a, b) && c >= 0) continue;
        d.merge(a, b);
        sum -= c;
    }
    cout << sum;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
