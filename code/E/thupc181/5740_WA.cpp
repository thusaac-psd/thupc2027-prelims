#include<bits/stdc++.h>
using namespace std;
#define int long long
vector<pair<int,int>>ask;
void build(int l,int r){
    if(r-l+1<=2) return;
    int mid = l+r>>1;
    int lmid = (l+mid>>1)+1;
    int rmid = (mid+1+r>>1);
    ask.push_back({lmid,rmid});
    if(r-l+1<=4) return;
    build(l,mid);
    build(mid+1,r);
}
signed main(){
    int n;
    cin >> n;
    if(n==2){
        cout << 1 << endl;
        cout << 1 << ' ' << 1 << endl;
        bool f;
        cin >> f;
        if(f){
            cout << 1 << endl;
        }
        else{
            cout << 2 << endl;
        }
        return 0;
    }
    ask.push_back({1,(1+n)/2});
    build(1,n);
    cout << ask.size() << endl;
    for(auto [a,b]:ask){
        cout << a << ' ' << b << endl;
    }
    string f;
    cin >> f;
    int l = 1;
    int r = n;
    int cnt = 0;
    for(auto [a,b]:ask){
        if(a>r||b<l) {cnt++;continue;}
        
        a = max(l,a);
        b = min(r,b);
        if(f[cnt]=='1'){
            l = a;
            r = b;
        }
        else{
            if(b==r){
                r = a-1;
            }
            else{
                l = b+1;
            }
        }
        cnt++;
        // cout <<cnt << ' ' << l << ' ' <<r << endl;
    }
    cout << l << endl;
    return 0;
}