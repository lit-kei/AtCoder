#ifndef ONLINE_JUDGE
#define _GLIBCXX_DEBUG
#endif
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define rep(i,n) for(ll i = 0; i < (n); i++)
#define nfor(i,s,t) for(ll i = s; i < (t); i++)

void solve() {
    string S, T = "atcoder";
    cin >> S;
    map<char, ll> index;
    rep(i, 7) {
        index[T[i]] = i;
    }
    ll ans = 0;
    rep(i, 6) {
        nfor(j, i+1, 7) {
            if (index[S[i]] > index[S[j]]) {
                ans++;
            }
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
