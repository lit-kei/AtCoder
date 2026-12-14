#ifndef ONLINE_JUDGE
#define _GLIBCXX_DEBUG
#endif
#include <bits/stdc++.h>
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
#define YES cout<<"Yes\n"
#define NO cout<<"No\n"

void solve() {
    ll N, P, Q, R;
    cin >> N >> P >> Q >> R;
    vl A(N), rui(N+1, 0);
    cin >> A;
    rep(i, N) {
        rui[i+1] = rui[i] + A[i];
    }
    // ruiの要素は一致しないことを利用してO(N log N)にする
    rep(i, N) {
        ll t1 = rui[i] + P, t2 = rui[i] + P + Q, t3 = rui[i] + P + Q + R;
        auto it1 = lower_bound(nall(rui), t1), it2 = lower_bound(nall(rui), t2), it3 = lower_bound(nall(rui), t3);
        if (*it1 == t1 && *it2 == t2 && *it3 == t3) {
            YES;
            return;
        }
    }
    NO;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}
