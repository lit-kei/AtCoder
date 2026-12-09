#ifndef ONLINE_JUDGE
#define _GLIBCXX_DEBUG
#endif
#include <bits/stdc++.h>
using namespace std;
template<class T> using vc = vector<T>;
template<class T> using pq_g = priority_queue<T, vc<T>, greater<T>>;
using ll = long long;
#define rep(i,n) for(ll i = 0; i < (n); i++)

/*
遅延っぽい
*/

void solve() {
    ll Q;
    cin >> Q;
    pq_g<ll> mainQue;
    queue<ll> subQue;
    rep(i, Q) {
        ll type;
        cin >> type;
        if (type == 1) {
            ll x;
            cin >> x;
            subQue.push(x);
        } else if (type == 2) {
            if (!mainQue.empty()) {
                cout << mainQue.top() << "\n";
                mainQue.pop();
            } else {
                cout << subQue.front() << "\n";
                subQue.pop();
            }
        } else {
            while(!subQue.empty()) {
                mainQue.push(subQue.front());
                subQue.pop();
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
