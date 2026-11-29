#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pll = pair<ll,ll>;
template<class T> using vc = vector<T>;
template<class T> using pq_g = priority_queue<T, vc<T>, greater<T>>;
using vl = vc<ll>;
#define rep(i,n) for(ll i=0;i<(n);i++)
#define nall(a) (a).begin(),(a).end()
#define YES cout<<"Yes\n"
#define NO cout<<"No\n"
void solve() {
    ll N;
    cin >> N;
    map<ll, ll> M;
    ll ans = 0;
    rep(i, N) {
        ll e;
        cin >> e;
        M[e]++;
        if (M[e] >= 3) {
            M[e] -= 3;
            ans++;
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
