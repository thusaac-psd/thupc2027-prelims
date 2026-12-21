#include<bits/stdc++.h>
#include<cassert>
using namespace std;
const int N = 3e5 + 10;
int t, n, now, tot, a[N], p[N];
string s;
inline void ad(int x){
    a[x] ^= 1;
    return ;
}
inline void sol(int l, int r){
    if(l == 1){
        while(r != n && a[r + 1] == a[r]) r ++;
        if(a[l] == 1){
            int now = r;
            while(now != 4 && now != 2 && now != 0) p[++tot] = now - 1, ad(now - 2), ad(now - 1), ad(now), now -= 3;
            while(now) p[++tot] = now - 1, ad(now - 1), ad(now), now -= 2;
        }
    }else if(r == n){
        while(l != 1 && a[l - 1] == a[l]) l --;
        if(a[r] == 1){
            int now = l;
            while(now != n - 3 && now != n - 1 && now != n + 1) p[++tot] = now + 1, ad(now + 2), ad(now + 1), ad(now), now += 3;
            while(now != n + 1) p[++tot] = now + 1, ad(now + 1), ad(now), now += 2;
        }
    }else if(a[l] == 1){
        p[++tot] = l + 1;
        for(int i = l;i <= r;i = -~i) ad(i);
    }
    while(l != 1 && a[l - 1] == 0) l --;
    while(r != n && a[r + 1] == 0) r ++;
    while(l != 1 || r != n){
        if(l > 3 && a[l - 1] == 1 && a[l - 2] == 1 && a[l - 3] == 1) p[++tot] = l - 2, ad(l - 3), ad(l - 2), ad(l - 1);
        else if(r <= n - 3 && a[r + 1] == 1 && a[r + 2] == 1 && a[r + 3] == 1) p[++tot] = r + 2, ad(r + 1), ad(r + 2), ad(r + 3);
        else if(l == 3 && a[1] == 1 && a[2] == 1) p[++tot] = 1, ad(1), ad(2);
        else if(r == n - 2 && a[n - 1] == 1 && a[n] == 1) p[++tot] = n, ad(n - 1), ad(n);
        else{
            if(l == 1){
                if(r == n - 1 || a[r + 2] == 0 || r - l + 1 == 2) ad(r), ad(r - 1), p[++tot] = r - 1;
                else ad(l), ad(l + 1), ad(r), p[++tot] = l + 1;
            }else if(r == n){
                if(l == 2 || a[l - 2] == 0 || r - l + 1 == 2) ad(l), ad(l + 1), p[++tot] = l + 1;
                else ad(l), ad(r - 1), ad(r), p[++tot] = r - 1;
            }else{
                ad(l), ad(r);
                if((l == 2 && r != n - 1 && a[r + 2] == 0) || (l > 2 && a[l - 1] == 1 && a[l - 2] == 1)) p[++tot] = r - 1, ad(r - 1);
                else p[++tot] = l + 1, ad(l + 1);
            }
        } 
        while(l != 1 && a[l - 1] == 0) l --;
        while(r != n && a[r + 1] == 0) r ++;
        while(l <= r && (a[l] == 1 || a[r] == 1)){
            if(a[l] == 1) l ++;
            if(l <= r && a[r] == 1) r --;
        }
        if(l > r){
            while(l <= n && a[l] == 1) l ++;
            if(l == n + 1){
                l --;
                while(l >= 1 && a[l] == 1) l --;
                l ++;
            }
            r = l - 1;
        }
    }
    assert(tot < n);
    cout<<tot<<'\n';
    for(int i = tot;i >= 1;i = ~-i) cout<<p[i]<<' ';
    cout<<'\n';
    return ;
}
inline void solve(){
    cin>>n>>s, tot = 0;
    for(int i = 1;i <= n;i = -~i) a[i] = s[i - 1] - '0';
    if(a[1] == a[2]){
        sol(1, 2);
        return ;
    }
    if(a[n - 1] == a[n]){
        sol(n - 1, n);
        return ;
    }
    for(int i = 1;i + 2 <= n;i = -~i){
        if(a[i] == a[i + 1] && a[i + 1] == a[i + 2]){
            sol(i, i + 2);
            return ;
        }
    }
    cout<<-1<<'\n';
    return ;
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    cin>>t;
    while(t --) solve();
    return 0;
}