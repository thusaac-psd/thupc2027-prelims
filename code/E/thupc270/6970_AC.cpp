#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int n,k,l,r,stp;
int L[N],R[N];
string s;
void solve(int l,int r){
    if(l+1>=r) return;
    int mid=l+r>>1,lmid=l+mid>>1,rmid=r+mid+1>>1;
    L[++stp]=lmid+1,R[stp]=rmid;
    // if(r-l+1!=3) stp--;
    solve(l,mid),solve(mid+1,r);
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    cout<<(n+1)/2<<'\n';
    cout<<1<<' '<<(n+1)/2<<'\n';
    for(int i=1;i<=(n-1)/2;i++){
        cout<<i+1<<' '<<n-i<<'\n';
    }
    cout.flush();
    cin>>s;
    s='0'+s;
    if(n==2){
        cout<<(s[1]=='1'?1:2)<<'\n';
        return 0;
    }
    for(int i=2;i<s.size();i++){
        // cerr<<i<<' ';
        if(s[i]=='0'){
            cout<<(s[1]=='1'?i-1:n-i+2)<<'\n';
            cout.flush();
            return 0;
        }
    }
    if(n%2) cout<<(n+1>>1)<<'\n';
    else cout<<(s[1]=='1'?n/2:n/2+1)<<'\n';
    cout.flush();
    return 0;
}