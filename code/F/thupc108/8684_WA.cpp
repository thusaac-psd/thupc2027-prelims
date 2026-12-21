#include<bits/stdc++.h>
using namespace std;
#define MAXN 200500
#define MAXV 120
#define int long long
int n,a[MAXN],b[50][80],up[50][80],rt[50][80];
priority_queue<int,vector<int> ,greater<int> > pq[50][80];
void solve(){
    cin.tie(0),cout.tie(0),ios::sync_with_stdio(0);
    cin >> n;
    for(int i = 1;i <= n;i ++)cin >> a[i];
    memset(b,0,sizeof b);
    memset(up,0,sizeof b);
    memset(rt,0,sizeof b);
    for(int i = 0;i < 50;i ++)for(int j = 0;j < 80;j ++)while(pq[i][j].size())pq[i][j].pop();
    int g = 1;
    while(a[1] % 2 == 0)g *= 2,a[1] /= 2;
    while(a[1] % 3 == 0)g *= 3,a[1] /= 3;
    for(int i = 2;i <= n;i ++){
        if(a[i] % a[1] != 0){
            cout << "NO\n";
            return;
        }else a[i] /= a[1];
    }
    a[1] = g;
    int tot = 0;
    for(int i = 1;i <= n;i ++){
        int x0 = 0,y0=0;
        tot += a[i];
        while(a[i] % 2 == 0)x0++,a[i] /= 2;
        while(a[i] % 3 == 0)y0++,a[i] /= 3;
        if(a[i] > 1){
            cout << "NO\n";
            return;
        }
        b[x0][y0] ++;
        pq[x0][y0].push(i);
    }
    int tx =0,ty = 0;
    while(tot % 2 == 0)tx++,tot /= 2;
    while(tot % 3 == 0)ty++,tot /= 3;
    if(tot > 1){
        cout << "NO\n";
        return;
    }
    b[tx][ty+1] = 1;
    for(int j = ty;j >= 0;j --){
        for(int i = 0;i <= tx;i ++){
            if(b[i][j]>=b[i][j+1])b[i][j] -= b[i][j+1],b[i][j+1] = 0;
            else b[i][j+1] -= b[i][j],b[i][j] = 0;
            up[i][j] = b[i][j] / 2;
            b[i+1][j] += b[i][j] / 2;
            b[i][j] %= 2;
        }
        int lst = 0;
        for(int i = 0;i <= tx;i ++){
            if(!b[i][j+1])continue;
            bool flg = 0;
            for(int k = lst;k < i;k ++){
                int val = 0;
                if(!flg && b[k][j])val = 1;
                else if(flg && !b[k][j])val = 1;
                else val = 0;
                if(b[k][j]){
                    flg = 1;
                }
                if(flg)up[k][j]++;
                // cout << k << ' ' << j << ' ' << val << '\n';
                b[k][j] = val*3;
            }
            lst = i + 1;
            b[i][j+1] -= flg;
            b[i][j] += 3 * b[i][j+1];
        }
        for(int i = 0;i <= tx;i ++){
            if(j)rt[i][j-1] = b[i][j]/3;
        }
    }
    for(int i = 0;i <= tx;i ++){
        if(b[i][0]){
            cout << "NO\n";
            return;
        }
    }
    cout << "YES\n";

    // for(int i = 0;i <= tx;i ++){
    //     for(int j = 0;j <= ty;j ++){
    //         cout << up[i][j] << ' ';
    //     }
    //     cout << '\n';
    // }
    // for(int i = 0;i <= tx;i ++){
    //     for(int j = 0;j <= ty;j ++){
    //         cout << rt[i][j] << ' ';
    //     }
    //     cout << '\n';
    // }
    int tot1 = 0;
    for(int i = 0;i <= tx;i ++)for(int j = 0;j <= ty;j ++)tot1 += up[i][j] + rt[i][j];
    cout << tot1 << '\n';
    for(int i = 0;i <= tx;i ++){
        for(int j = 0;j <= ty;j ++){
            while(rt[i][j]--){
                cout << "3 ";
                int m = pq[i][j].top();
                pq[i][j+1].push(m);
                cout << pq[i][j].top() << " ";
                pq[i][j].pop();
                cout << pq[i][j].top() << " ";
                pq[i][j].pop();
                cout << pq[i][j].top() << " ";
                pq[i][j].pop();
                cout << '\n';
            }
            while(up[i][j]--){
                cout << "2 ";
                int m = pq[i][j].top();
                pq[i+1][j].push(m);
                cout << pq[i][j].top() << " ";
                pq[i][j].pop();
                cout << pq[i][j].top() << " ";
                pq[i][j].pop();
                cout << '\n';
            }
        }
    }
}

signed main(){
    int T=1;
    cin >> T;
    while(T --)solve();
}
/*

*/