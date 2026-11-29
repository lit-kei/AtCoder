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
    ll N, Q;
    cin >> N >> Q;
    vc<tuple<ll,ll,ll>> miyage(Q);
    rep(i, Q) {
        ll l, r, x;
        cin >> l >> r >> x;
        l--; r--;
        miyage[i] = {l, r,x};
    }
    sort(nall(miyage));
    vl Y(N);
    cin >> Y;
    ll p = 0;
    pq_g<pll> q;
    rep(i, N) {
        ll e = Y[i];
        while (p < Q && get<0>(miyage[p]) == i) {
            q.push({get<1>(miyage[p]), get<2>(miyage[p])});
            p++;
        }
        while (!q.empty()) {
            auto [r, x] = q.top();
            if (r < i) {
                q.pop();
            } else {
                if (x <= Y[i]) {
                    Y[i] -= x;
                    q.pop();
                } else {
                    x -= Y[i];
                    q.pop();
                    q.push({r, x});
                    Y[i] = 0;
                    break;
                }
            }
        }
    }
    rep(i, N) {
        if (Y[i] != 0) {
            NO;
            return;
        }
    }
    YES;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
