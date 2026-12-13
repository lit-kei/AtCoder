#ifndef ONLINE_JUDGE
#define _GLIBCXX_DEBUG
#endif
#include <bits/stdc++.h>
#include <atcoder/fenwicktree>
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
#define nall(a) (a).begin(),(a).end()

void solve() {
    ll N;
    cin >> N;
    vl A(N);
    cin >> A;
    vl X(nall(A));
    sort(nall(X));
    map<ll, ll> index;
    ll last = -1;
    ll cnt = 0;
    rep(i, N) {
        if (last != X[i]) {
            index[X[i]] = cnt;
            cnt++;
        }
        last = X[i];
    }
    fenwick_tree<mint> fw(cnt);
    mint ans = 0;
    rep(i, N) {
        ll e = A[i];
        ll k = index[e];
        if (i != 0 ) {
            mint sum = fw.sum(0, k+1);
            ans += sum * mint(2).pow(i-1);
        }
        fw.add(k, mint(2).pow(i).inv());
    }
    cout << ans.val();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
