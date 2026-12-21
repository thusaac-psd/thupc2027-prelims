#include<bits/stdc++.h>
using namespace std;
using i64=long long;
constexpr int N=1000010;
int n;
void solve(){
    cin>>n;
    cout<<(n+1)/2<<"\n";
    for(int i=1;i<=(n+1)/2;i++)cout<<i<<" "<<i+(n+1)/2-1<<"\n";
    cout.flush();
    string res;cin>>res;
    res=" "+res;
    int l=1,r=n;
    for(int i=1;i<=(n+1)/2;i++){
        if(res[i]=='1'){
            l=max(l,i);
            r=min(r,i+(n+1)/2-1);
        }
        else{
            int ll=1,rr=i-1;
            if(l>rr)ll=i+(n+1)/2,rr=n;
            l=max(l,ll);
            r=min(r,rr);
        }
    }
    assert(l==r);
    cout<<l<<"\n";
    cout.flush();
    return;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int Tc=1;
    // cin>>Tc;
    while(Tc--)solve();
    return 0;
}