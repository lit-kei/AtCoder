#ifndef ONLINE_JUDGE
#define _GLIBCXX_DEBUG
#endif
#include <bits/stdc++.h>
using namespace std;
template<class T> using vc = vector<T>;
using ll = long long;
using vl = vc<ll>;
template<class T>
bool chmax(T& a, const T& b) {
    if (a < b) {
        a = b;
        return true;
    }
    return false;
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

/*
ワーシャルフロイド法をしたい
*/
void solve() {
    ll N;
    cin >> N;
    vc<vl> d(N, vl(N));
    vc<tuple<ll, ll, ll>> jumps(N);
    rep(i, N) {
        ll x, y, p;
        cin >> x >> y >> p;
        jumps[i] = {x, y, p};
    }
    rep(i, N) {
        auto [x1, y1, p1] = jumps[i];
        rep(j, N) {
            auto [x2, y2, p2] = jumps[j];
            d[i][j] = (abs(x2-x1) + abs(y2-y1) + p1 - 1) / p1;
        }
    }

    rep(k, N) {
        rep(i, N) {
            rep(j, N) {
                chmin(d[i][j], max(d[i][k], d[k][j]));
            }
        }
    }
    ll ans = INF; //始点から見て、最大値が最小となるときの値が答え
    rep(i, N) {
        ll tmp = 0;
        rep(j, N) {
            chmax(tmp, d[i][j]);
        }
        chmin(ans, tmp);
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
