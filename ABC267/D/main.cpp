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
constexpr ll INF = 2'000'000'000'000'000'000LL;

void solve() {
    ll N, M;
    cin >> N >> M;
    vl A(N);
    cin >> A;
    vl dp(M, -INF);
    rep(i, N) {
        ll e = A[i];
        if (i == 0) {
            dp[0] = e; //負でも良い
            continue;
        }
        vl next(M, -INF);
        next[0] = max(e, dp[0]);
        rep(j, M-1) {
            if (dp[j] == -INF) continue;
            next[j+1] = dp[j] + e * (j+2);
            if (dp[j+1] != -INF) chmax(next[j+1], dp[j+1]);
        }
        dp.swap(next);
    }
    cout << dp[M-1];
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}
