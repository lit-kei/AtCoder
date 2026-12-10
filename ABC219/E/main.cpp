#ifndef ONLINE_JUDGE
#define _GLIBCXX_DEBUG
#endif
#include <bits/stdc++.h>
#include <atcoder/dsu>
using namespace atcoder;
using namespace std;

template<class T> using vc = vector<T>;
using ll = long long;
using pll = pair<ll, ll>;
using vl = vc<ll>;
#define rep(i,n) for(ll i = 0; i < (n); i++)

constexpr ll dx[] = { 1,0,-1,0 };
constexpr ll dy[] = { 0,1,0,-1 };

bool out_grid(ll i, ll j, ll h, ll w) {
    return (!(0 <= i && i < h && 0 <= j && j < w));
}

/*
多角形の頂点ではなくマス目に着目したほうが良さそう
囲む囲まないは2^2^4=65536通りだから全探索できる？
連結かどうかを高速で判定する方法が必要
*/

pll indexToSq(ll n) { // 0 <= n <= 15
    return {n / 4, n % 4};
}
ll sqToIndex(pll p) {
    return (p.first*4) + p.second;
}

void solve() {
    vc<vl> A(4, vl(4));
    for(auto &v : A) for(auto &x : v) cin >> x;
    ll ans = 0;
    rep(i, (1LL << 16)) {
        bool ok = true;
        dsu d(36);
        rep(j, 36) {
            ll r = j / 6, q = j % 6;
            if (r == 0 || r == 5 || q == 0 || q == 5) {
                d.merge(0, j);
            }
        }
        rep(j, 16) {
            auto [y, x] = indexToSq(j);
            if ((i >> j) % 2 == 0 && A[y][x] == 1) {
                ok = false;
                break;
            }
            rep(k, 4) {
                ll newY = y + dy[k];
                ll newX = x + dx[k];

                ll now = (y + 1) * 6 + (x + 1);

                if (out_grid(newY, newX, 4, 4)) {
                    // 外側とつながっている空白マス
                    if (((i >> j) & 1) == 0) {
                        d.merge(now, 0);
                    }
                    continue;
                }

                ll index = sqToIndex({newY, newX});

                // 同じ状態のマス同士を結合
                if (((i >> j) & 1) == ((i >> index) & 1)) {
                    d.merge(
                        now,
                        (newY + 1) * 6 + (newX + 1)
                    );
                }
            }
        }
        if (ok == false) continue;
        //連結か？
        ll p = -1;
        rep(j, 16) {
            if ((i >> j) % 2 == 0) continue;
            auto [y, x] = indexToSq(j);
            if (p == -1) {
                p = d.leader((y+1)*6 + (x+1));
            } else {
                ll e = d.leader((y+1)*6 + (x+1));
                if (p != e) {
                    ok = false;
                    break;
                }
            }
        }
        if (ok == false) continue;
        //穴がないか？
        p = d.leader(0);
        rep(j, 16) {
            if ((i >> j) % 2 == 1) continue;
            auto [y, x] = indexToSq(j);
            ll e = d.leader((y+1)*6+(x+1));
            if (p != e) {
                ok = false;
                break;
            }
        }
        ans += ok;
    }
    cout << ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
