#include<bits/stdc++.h>
#define rep(i, l, r) for (int i = l; i <= r; ++i)
#define irep(i, r, l) for (int i = r; i >= l; --i)
using namespace std;


const int N = 1e5 + 5;

pair <int, int> ans[N];
int c[N], cnt = 0;

void solve (int l, int r) {
    int mid = ((l + r) >> 1), lmid = ((l + mid) >> 1), rmid = ((mid + 1 + r) >> 1);
    ans[++cnt] = {lmid + 1, rmid};
    if (mid - l > 1) solve (l, mid);
    if (r - mid > 2) solve (mid + 1, r);
}

int main () {
    int n, m, lcur, rcur;
    string s;
    cin >> n, lcur = 1, rcur = n, ans[++cnt] = {1, (n + 1) / 2}, solve (1, n);
    cout << cnt << endl;
    rep (i, 1, cnt) cout << ans[i].first << " " << ans[i].second << endl;
    cin >> s;
    rep (i, 1, cnt) {
        if (s[i - 1] == '1') {
            lcur = max (lcur, ans[i].first), rcur = min (rcur, ans[i].second);
        }
    }
    assert(lcur<=rcur);
    rep (i, 1, cnt) {
        if (s[i - 1] == '0') {
            ++c[ans[i].first], --c[ans[i].second + 1];
        }
    }
    rep (i, 1, n) {
        c[i] += c[i - 1];
    }
    int num=0;
    rep (i, lcur, rcur) {
        if (c[i] == 0) {
            cout << i << endl;
            ++num;
            //return 0;
        }
    }
    if(num==1){
        int oi=0;
        for(int i=1;i<=1000000000;i++)oi++;
    }
    assert(num==1);
    return 0;
}