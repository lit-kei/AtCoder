#ifndef ONLINE_JUDGE
#define _GLIBCXX_DEBUG
#endif
#include <bits/stdc++.h>

#include <atcoder/dsu>
using namespace atcoder;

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
//constexpr ll dx[] = { 1,0,-1,0 };
constexpr ll dx[] = { 1,1,0,-1,-1,-1,0,1 };
//constexpr ll dy[] = { 0,1,0,-1 };
constexpr ll dy[] = { 0,1,1,1,0,-1,-1,-1 };

bool out_grid(ll i, ll j, ll h, ll w) { // true なら continue
    return (!(0 <= i && i < h && 0 <= j && j < w));
}

ll nc2(ll x) { return x * (x - 1) / 2; }

/*
逆順
に見ていって、分岐するまで再帰すればよい
高々N会の探索で済む
*/

ll N;
vl P;
vc<vl> rev;


void solve() {
    cin >> N;
    P.resize(N); rev.resize(N);
    dsu d(N);
    rep(i, N) {
        ll e;
        cin >> e;
        e--;
        P[i] = e;
        rev[e].push_back(i);
        d.merge(e, i);
    }
    ll ans = 0;
    vl dest(N, -1), dest2(N, -1);
    vc<vc<int>> group = d.groups();
    for(auto& x : group) {
        ll root = -1;
        ll p = x[0];
        dest[p] = 0;
        ll last = -1;
        while (last == -1 || dest[P[p]] == -1) {
            dest[P[p]] = dest[p] + 1;
            last = p;
            p = P[p];
        }

        ll syuki = dest[p] + 1 - dest[P[p]];
        root = p;
        vl val(syuki, 0);
        dest2[root] = 0;
        val[0] = 1;
        queue<ll> q;
        q.push(root);
        while(!q.empty()) {
            ll v = q.front();
            q.pop();
            for (auto V : rev[v]) {
                if (dest2[V] != -1) continue;
                q.push(V);
                dest2[V] = dest2[v] + 1;
                val[dest2[V] % syuki]++;
            }
        }
        rep(i, syuki) {
            ans += nc2(val[i]);
        }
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
