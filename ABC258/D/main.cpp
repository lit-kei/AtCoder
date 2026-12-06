#ifndef ONLINE_JUDGE
#define _GLIBCXX_DEBUG
#endif
#include <bits/stdc++.h>
using namespace std;
template<class T> using vc = vector<T>;
using ll = long long;
using pll = pair<ll, ll>;

template<class T, class U>
istream& operator>>(istream& is, pair<T, U>& p) {
    is >> p.first >> p.second;
    return is;
}
template<class T>
istream& operator>>(istream& is, vector<T>& v) {
    for (auto& x : v) is >> x;
    return is;
}
template<class T>
bool chmin(T& a, const T& b) {
    if (a > b) {
        a = b;
        return true;
    }
    return false;
}
#define rep(i,n) for(ll i = 0; i < (n); i++)
constexpr ll INF = 2'000'000'000'000'000'000LL;

void solve() {
    ll N, X;
    cin >> N >> X;
    vc<pll> stage(N);
    cin >> stage;
    ll watch = 0;
    ll ans = INF;
    rep(i, N) {
        ll rest = X - i;
        if (rest <= 0) break;
        watch += stage[i].first;
        chmin(ans, watch + (rest * stage[i].second));
        watch += stage[i].second;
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
