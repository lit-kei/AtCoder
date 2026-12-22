#ifndef ONLINE_JUDGE
#define _GLIBCXX_DEBUG
#endif
#include <bits/stdc++.h>

//#include <atcoder/modint>
//using namespace atcoder;

//using mint = modint998244353;
//using mint = modint1000000007;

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
// 入力
template<class T, class U>
istream& operator>>(istream& is, pair<T, U>& p) {
    is >> p.first >> p.second;
    return is;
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
#define drep(i,n) for(ll i = (n)-1; i >= 0; i--) // decrease
#define rrep(i,n) for(ll i = 1; i <= (n); i++)

#define nfor(i,s,t) for(ll i = s; i < (t); i++)
#define dfor(i,s,t) for(ll i = (s)-1; i >= (t); i--)

#define nall(a) (a).begin(),(a).end() // normal all
#define rall(a) (a).rbegin(),(a).rend() // reverse all

#define YES cout<<"Yes\n"
#define NO cout<<"No\n"
#define YN { cout << "Yes\n"; } else { cout << "No\n"; }
#define dame cout<<-1<<"\n"

//#define vc_unique(v) v.erase( unique(v.begin(), v.end()), v.end() ) // ソートしてから
//#define vc_rotate(v) rotate(v.begin(), v.begin()+1, v.end()) // 空じゃないとき

#define vc_cout(v){ll n = sz(v);rep(i,n)cout<<v[i]<<"\n";} // 一次元配列
#define vv_cout(v) { rep(i, sz(v)) { rep(j, sz(v[i])) { cout << v[i][j] << ' '; } cout << '\n'; } } // 二次元配列

constexpr ll INF = 2'000'000'000'000'000'000LL;
constexpr ll dx[] = { 1,0,-1,0 };
//constexpr ll dx[] = { 1,1,0,-1,-1,-1,0,1 };
constexpr ll dy[] = { 0,1,0,-1 };
//constexpr ll dy[] = { 0,1,1,1,0,-1,-1,-1 };

bool out_grid(ll i, ll j, ll h, ll w) { // true なら continue
    return (!(0 <= i && i < h && 0 <= j && j < w));
}

ll nc2(ll x) { return x * (x - 1) / 2; }

/*

*/

void solve() {
    ll H, W;
    cin >> H >> W;
    vs board(H);
    cin >> board;
    pll start, stone;
    rep(i, H) {
        rep(j, W) {
            if (board[i][j] == 'S') {
                start = {i, j};
                board[i][j] = '.';
            } else if (board[i][j] == 'R') {
                stone = {i, j};
                board[i][j] = '.';
            }
        }
    }
    queue<tuple<pll,pll,ll>> q; //自分、石、深さ
    set<pair<pll,pll>> S;
    q.push({start, stone, 0});
    S.insert({start, stone});
    while (!q.empty()) {
        auto [now, isi, depth] = q.front();
        q.pop();
        if (board[isi.first][isi.second] == 'G') {
            cout << depth;
            return;
        }
        rep(k, 4) {
            ll newI = now.first + dy[k], newJ = now.second + dx[k];
            if (out_grid(newI, newJ, H, W)) continue;
            if (board[newI][newJ] == '#') continue;
            if (newI == isi.first && newJ == isi.second) {
                ll si = isi.first + dy[k], sj = isi.second + dx[k];
                if (out_grid(si, sj, H, W)) continue;
                if (board[si][sj] == '#') continue;
                if (!S.contains({{newI, newJ}, {si, sj}})) {
                    S.insert({{newI, newJ}, {si, sj}});
                    q.push({{newI, newJ}, {si, sj}, depth + 1});
                }
            } else {
                if (!S.contains({{newI, newJ}, isi})) {
                    S.insert({{newI, newJ}, isi});
                    q.push({{newI, newJ}, isi, depth + 1});
                }
            }
        }
    }
    dame;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}
