#ifndef ONLINE_JUDGE
#define _GLIBCXX_DEBUG
#endif
#include <bits/stdc++.h>
#include <atcoder/fenwicktree>
using namespace atcoder;
using namespace std;
template<class T> using vc = vector<T>;
using ll = long long;
using vl = vc<ll>;
#define rep(i,n) for(ll i = 0; i < (n); i++)

void solve() {
    ll N;
    cin >> N;
    vl A(N);
    fenwick_tree<ll> fw(N);
    ll ans = 0;
    rep(i, N) {
        ll e;
        cin >> e;
        e--;
        A[i] = e;
    }
    rep(i, N) {
        ll e = A[i];
        if (i == e) {
            ans += fw.sum(0, e);
            fw.add(e, 1);
        } else {
            ll v = A[e];
            if (min(e, v) == i && max(e, v) == e) {
                ans++;
            }
        }
    }
    cout << ans;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}
