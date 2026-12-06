#ifndef ONLINE_JUDGE
#define _GLIBCXX_DEBUG
#endif
#include <bits/stdc++.h>
using namespace std;
template<class T> using vc = vector<T>;
template<class T> using pq_g = priority_queue<T, vc<T>, greater<T>>;
using ll = long long;
using vl = vc<ll>;
#define rep(i,n) for(ll i = 0; i < (n); i++)
#define nall(a) (a).begin(),(a).end()
#define YES cout<<"Yes\n"
#define NO cout<<"No\n"

void solve() {
    ll N;
    cin >> N;
    vl range(N);
    vc<tuple<ll, ll, ll>> event(2*N);
    rep(i, N) {
        ll L, R;
        cin >> L >> R;
        R++;
        event[2*i] = {L, 1, i};
        event[2*i+1] = {R, -1, i};
        range[i] = R;
    }
    sort(nall(event));
    ll last = 0;
    pq_g<ll> q;
    rep(i, 2*N) {
        auto [t, type, index] = event[i];
        ll d = t - last;
        if (q.size() != 0 && last >= q.top()) {
            NO;
            return;
        }
        rep(j, d) { //高々d回qから取り出せる
            if (q.size() == 0) break;
            if (last < q.top()) {
                q.pop();
            }
        }
        if (type == 1) q.push(range[index]);
        last = t;
    }
    YES;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll T;
    cin >> T;
    rep(i, T) { solve(); };

    return 0;
}
