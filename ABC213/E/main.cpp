#ifndef ONLINE_JUDGE
#define _GLIBCXX_DEBUG
#endif
#include <bits/stdc++.h>
using namespace std;
template<class T> using vc = vector<T>;
using ll = long long;
using pll = pair<ll, ll>;
using vl = vc<ll>;
#define rep(i,n) for(ll i = 0; i < (n); i++)

constexpr ll dx[] = { 1,0,-1,0 };
constexpr ll dx2[] = { 1,1,0,-1,-1,-1,0,1 };
constexpr ll dy[] = { 0,1,0,-1 };
constexpr ll dy2[] = { 0,1,1,1,0,-1,-1,-1 };

bool out_grid(ll i, ll j, ll h, ll w) {
    return (!(0 <= i && i < h && 0 <= j && j < w));
}

/*
HとWが小さい。
移動のパターンは1000C500で、300桁ではなく、最短経路じゃなくてもいいのでもっとある
DP？それともBFS？
0,1DFSみたいなやつにみえてきたからdequeつかう
3 4
..##
##.#
###.
*/

void solve() {
    ll H, W;
    cin >> H >> W;
    vc<string> S(H);
    for (auto& s : S) cin >> s;
    vc<vl> dest(H, vl(W, -1));
    deque<tuple<pll, ll>> q; // （探索するi,j,パンチ数）
    q.push_front({{0,0},0});
    while (!q.empty()) {
        auto [p, d] = q.front();
        auto [y, x] = p;
        q.pop_front();
        if (dest[y][x] == -1) {
            dest[y][x] = d;
        } else {
            continue;
        }
        rep(i, 4) {
            ll newX = x + dx[i], newY = y + dy[i];
            if (out_grid(newY, newX, H, W)) continue;
            if (S[newY][newX] == '.') {
                q.push_front({{newY, newX}, d});
            } else {
                rep(j, 8) {
                    ll nextY = newY + dy2[j], nextX = newX + dx2[j];
                    if (out_grid(nextY, nextX, H, W)) continue;
                    q.push_back({{nextY, nextX}, d+1});
                }
                q.push_back({{newY, newX}, d+1});
            }
        }
    }
    cout << dest[H-1][W-1];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
