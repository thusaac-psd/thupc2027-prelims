#include<bits/stdc++.h>
using namespace std;

//#define int long long
#define ll long long
#define pii pair<int,int>
#define Int __int128
#define fi first
#define se second
#define pb push_back

const int N=2e5+10;

int n,l[N],r[N],res[N],idx=1,ls[N],rs[N];

int dfs(int L,int R){
    if(R-L<=1)return 0;
    int mid=(L+R)>>1;
    int p=++idx;
    l[idx]=(L+mid)/2+1,r[idx]=(mid+1+R)/2;
    ls[p]=dfs(L,mid),rs[p]=dfs(mid+1,R);
    return p;
}

int flag=0;
void solve(int p,int L,int R){
    if(L>R)return;
    if(L==R){
    	if(flag)return;
        if(res[1]){
            if(L>n/2)return;
        }else{
            if(L<=(n/2))return;
        } 
        cout<<L<<endl;
        flag=1;
        return;
    }
    if(!p)return;
    if(res[p]){
        solve(ls[p],max(L,l[p]),min(R,r[p]));
        solve(rs[p],max(L,l[p]),min(r[p],R));
    }else{
        solve(ls[p],L,min(R,l[p]-1));
        solve(rs[p],max(L,r[p]+1),R);
    }
}

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    cin>>n;
    l[1]=1,r[1]=n/2;
    dfs(1,n);
    cout<<idx<<endl;
    for(int i=1;i<=idx;i++){
        cout<<l[i]<<" "<<r[i]<<endl;
    }
    for(int i=1;i<=idx;i++){
    	char c;
		cin>>c;
		res[i]=(c=='1');
	}
//    int L,R;
    // if(res[1])L=1,R=n/2;
    // else L=n/2+1,R=n;
    solve(2,1,n);

    return 0;
}