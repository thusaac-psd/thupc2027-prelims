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
    L[++stp]=1,R[stp]=1+n>>1;
    solve(1,n);
    cout<<stp<<'\n';
    for(int i=1;i<=stp;i++) cout<<L[i]<<' '<<R[i]<<'\n';
    // return 0;
    cout.flush();
    l=1,r=n;
    cin>>s;
    s=' '+s;
    for(int i=1;i<=stp;i++){
        if(s[i]=='1'){
            l=max(l,L[i]),r=min(r,R[i]);
        }
        else{
            if(R[i]>=r) r=min(r,L[i]-1);
            if(L[i]<=l) l=max(l,R[i]+1);
        }
    }
    cout<<l<<'\n';
    cout.flush();
    return 0;
}