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
template<class T>
bool chmin(T& a, const T& b) {
    if (a > b) {
        a = b;
        return true;
    }
    return false;
}
#define rep(i,n) for(ll i = 0; i < (n); i++)
#define drep(i,n) for(ll i = (n)-1; i >= 0; i--)
#define nfor(i,s,t) for(ll i = s; i < (t); i++)
constexpr ll INF = 2'000'000'000'000'000'000LL;

void solve() {
    ll N, L, R;
    cin >> N >> L >> R;
    vl A(N);
    cin >> A;
    ll sum = 0;
    rep(i, N) {
        sum += A[i];
    }
    vl left(N+1, 0), right(N+1, 0), leftMx(N+1,0), rightMx(N+1, 0);
    nfor(i, 1, N+1) {
        ll e = A[i-1];
        left[i] = left[i-1] + e - L;
        chmax(leftMx[i], max(leftMx[i-1], left[i]));
    }
    drep(i, N) {
        ll e = A[i];
        right[i] = right[i+1] + e - R;
        chmax(rightMx[i], max(rightMx[i+1], right[i]));
    }
    ll ans = INF;
    rep(i, N+1) {
        ll l = leftMx[i], r = rightMx[i];
        chmin(ans, sum - l - r);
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
