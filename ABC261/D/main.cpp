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
template<class T>
bool chmax(T& a, const T& b) {
    if (a < b) {
        a = b;
        return true;
    }
    return false;
}
#define rep(i,n) for(ll i = 0; i < (n); i++)

void solve() {
    ll N, M;
    cin >> N >> M;
    vl X(N), bonus(N+1, 0);
    cin >> X;
    rep(i, M) {
        ll c, y;
        cin >> c >> y;
        bonus[c] = y; //cは重複しない
    }
    vl dp(N+1, -1); // dp[j]はカウンタがjである条件下で最大のお金
    dp[0] = 0;
    rep(i, N) {
        vl next(N+1, -1);
        rep(j, N) { //二重ループでも間に合う。j=Nの場合は不要
            if (dp[j] == -1) break; //dp[k]=-1ならdp[k+1]=-1
            chmax(next[0], dp[j]);
            next[j+1] = dp[j] + X[i] + bonus[j+1];
        }
        rep(j, N+1) {
            dp[j] = next[j];
        }
    }
    ll ans = -1;
    rep(i, N+1) {
        chmax(ans, dp[i]);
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
