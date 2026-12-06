#ifndef ONLINE_JUDGE
#define _GLIBCXX_DEBUG
#endif
#include <bits/stdc++.h>
using namespace std;
template<class T> using vc = vector<T>;
using ll = long long;
using pll = pair<ll, ll>;
using vl = vc<ll>;
template<class T, class U>
istream& operator>>(istream& is, pair<T, U>& p) {
    is >> p.first >> p.second;
    return is;
}
#define rep(i,n) for(ll i = 0; i < (n); i++)
#define YES cout<<"Yes\n"
#define NO cout<<"No\n"

void solve() {
    ll N;
    pll s, t;
    cin >> N >> s >> t;
    ll startIndex, endIndex;
    vc<tuple<ll, ll, ll>> circle(N);
    auto dist = [](pll p1, pll p2) {
        return ((p2.first - p1.first) * (p2.first - p1.first)) +
               ((p2.second - p1.second) * (p2.second - p1.second));
    };
    rep(i, N) {
        ll x, y, r;
        cin >> x >> y >> r;
        circle[i] = {x, y, r};
        if (dist(s, {x, y}) == r * r) {
            startIndex = i;
        }
        if (dist(t, {x, y}) == r * r) {
            endIndex = i;
        }
    }
    if (startIndex == endIndex) {
        YES;
        return;
    }
    vc<vl> graph(N);
    rep(i, N) {
        auto [x1, y1, r1] = circle[i];
        rep(j, N) {
            auto [x2, y2, r2] = circle[j];
            ll d = dist({x1, y1}, {x2, y2});
            if ((r1 - r2) * (r1 - r2) <= d && d <= (r1 + r2) * (r1 + r2)) {
                graph[i].push_back(j);
                graph[j].push_back(i);
            }
        }
    }
    vc<bool> visited(N, false);
    visited[startIndex] = true;
    stack<ll> st;
    st.push(startIndex);
    while(!st.empty()) {
        ll i = st.top();
        st.pop();
        if (i == endIndex) {
            YES;
            return;
        }
        for (auto j : graph[i]) {
            if (visited[j]) continue;
            visited[j] = true;
            st.push(j);
        }
    }
    NO;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}
