#ifndef ONLINE_JUDGE
#define _GLIBCXX_DEBUG
#endif
#include <bits/stdc++.h>

using namespace std;
template<class T> using vc = vector<T>;
template<class T> using pq = priority_queue<T, vc<T>>;
template<class T> using pq_g = priority_queue<T, vc<T>, greater<T>>;
using ll = long long;
using pll = pair<ll, ll>;
using vl = vc<ll>; using vs = vc<string>;
template<class T>
ll sz(const T& a) {
    return (ll)a.size();
}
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
#define rrep(i,n) for(ll i = 1; i <= (n); i++)
#define nfor(i,s,t) for(ll i = s; i < (t); i++)
#define dfor(i,s,t) for(ll i = (s)-1; i >= (t); i--)
#define nall(a) (a).begin(),(a).end()
#define rall(a) (a).rbegin(),(a).rend()

ll helper(ll a, ll n) {
    return n*(a + a -n+1)/2;
}

void solve() {
    ll N, K;
    cin >> N >> K;
    vl A(N);
    cin >> A;
    sort(rall(A));
    ll cnt = 0;
    ll ans = 0;
    while (K != 0 && A[0] != 0) {
        ll mx = A[0];
        ll num = upper_bound(nall(A), mx, greater<ll>()) - A.begin();
        ll next;
        if (num == N) next = 0;
        else next = A[num];
        ll d = K / num;
        if (d >= mx - next) {
            ll val = helper(mx, mx-next) * num;
            ans += val;
            K -= (mx - next) * num;
            rep(i, num) {
                A[i] = next;
            }
        } else {
            ll r = K % num;
            ll val = helper(mx, d) * num + r * (mx - d);
            ans += val;
            break;
        }
    }
    cout << ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
