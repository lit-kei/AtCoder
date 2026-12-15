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
#define rep(i,n) for(ll i = 0; i < (n); i++)

void solve() {
    ll N;
    cin >> N;
    vl dp(5, -1);
    dp[0] = 0;
    ll last = 0;
    rep(i, N+1) {
        ll T, X, A;
        if (i == N) {
            T = last + 4;
            X = -1; A = 0;
        } else {
            cin >> T >> X >> A;
        }
        ll d = T - last;
        vl next(5, -1);
        rep(j, 5) {
            if (dp[j] == -1) continue;
            rep(k, 5) {
                if (abs(k - j) > d) continue;
                if (k == X) {
                    chmax(next[k], dp[j] + A);
                } else {
                    chmax(next[k], dp[j]);
                }
            }
        }
        dp.swap(next);
        last = T;
    }
    cout << dp[0];
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}
