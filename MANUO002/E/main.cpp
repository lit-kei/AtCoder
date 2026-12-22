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
//constexpr ll dx[] = { 1,0,-1,0 };
constexpr ll dx[] = { 1,1,0,-1,-1,-1,0,1 };
//constexpr ll dy[] = { 0,1,0,-1 };
constexpr ll dy[] = { 0,1,1,1,0,-1,-1,-1 };

bool out_grid(ll i, ll j, ll h, ll w) { // true なら continue
    return (!(0 <= i && i < h && 0 <= j && j < w));
}

ll nc2(ll x) { return x * (x - 1) / 2; }

/*

*/

void solve() {
    ll N, S;
    cin >> N >> S;
    vl X(N), A(N);
    cin >> X >> A;
    ll neg = -1, pos = -1;
    vl negE, posE;
    rep(i, N) {
        ll e = X[i];
        if (e > 0) {
            pos++;
            chmax(pos, 1LL);
            posE.push_back(i);
        } else {
            neg++;
            chmax(neg, 1LL);
        }
    }
    ll ans = 0;
    if (neg == -1) {
        rep(i, N) {
            ll e = X[i];
            ll b = A[i];
            if (b > S) {
                dame;
                return;
            } else {
                S += (b+1)/2;
                ans += e - (i == 0 ? 0 : X[i-1]);
            }
        }
        cout << ans << "\n";
        return;
    } else if (pos == -1) {
        drep(i, N) {
            ll e = X[i];
            ll b = A[i];
            if (b > S) {
                dame;
                return;
            } else {
                S += (b+1)/2;
                ans += (i == N-1 ? 0 : X[i+1]) - e;
            }
        }
        cout << ans << "\n";
        return;
    }
    drep(i, neg) {
        negE.push_back(i);
    }
    vl ruiN(neg+1, 0), ruiP(pos+1, 0);//サイズの累計
    rep(i, pos) {
        ruiP[i+1] = ruiP[i] + (A[posE[i]]+1)/2;
    }
    rep(i, neg) {
        ruiN[i+1] = ruiN[i] + (A[negE[i]]+1)/2;
    }
    
    vc<vc<pll>> dp(pos+1, vc<pll>(neg+1, {INF, INF}));
    dp[0][0] = {0, 0};
    rep(k, neg + pos) {
        ll i = 0, j = k;
        while (j >= 0) {
            if (out_grid(i, j, pos+1, neg+1)) {
                i++;
                j--;
                continue;
            }
            if (dp[i][j].first != INF) {
                if (i != pos) {
                    if (S + ruiP[i] + ruiN[j] >= A[posE[i]]) {
                        chmin(dp[i+1][j].second, dp[i][j].first + abs(X[posE[i]] - (j == 0 ? 0 : X[negE[j-1]])));
                    }
                }
                if (j != neg) {
                    if (S + ruiP[i] + ruiN[j] >= A[negE[j]]) {
                        chmin(dp[i][j+1].first, dp[i][j].first + abs(X[negE[j]] - (j == 0 ? 0 : X[negE[j-1]])));
                    }
                }
            }
            if (dp[i][j].second != INF) {
                if (i != pos) {
                    if (S + ruiP[i] + ruiN[j] >= A[posE[i]]) {
                        chmin(dp[i+1][j].second, dp[i][j].second + abs(X[posE[i]] - (i == 0 ? 0 : X[posE[i-1]])));
                    }
                }
                if (j != neg) {
                    if (S + ruiP[i] + ruiN[j] >= A[negE[j]]) {
                        chmin(dp[i][j+1].first, dp[i][j].second + abs(X[negE[j]] - (i == 0 ? 0 : X[posE[i-1]])));
                    }
                }
            }
            i++;
            j--;
        }
    }

    if (min(dp[pos][neg].first, dp[pos][neg].second) == INF) {
        dame;
    } else {
        cout << min(dp[pos][neg].first, dp[pos][neg].second) << "\n";
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll T;
    cin >> T;
    rep(i, T) { 
        solve(); 
        
    }

    return 0;
}

