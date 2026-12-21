#include<bits/stdc++.h>
#define rep(x,y,z) for(int x=(y);x<=(z);++x)
#define per(x,y,z) for(int x=(y);x>=(z);--x)
#define fi first
#define se second
#define int long long
#define pii pair<int,int>
#define _(x,y) (x+=y)%=mod
#define cmax(a,b) a=max(a,b)
#define cmin(a,b) a=min(a,b)
#define pb emplace_back
#define eb emplace_back
#define vi vector<int>
#define vvi vector<vi>
#define vpii vector<pii>
#define all(x) x.begin(),x.end()
#define mkp make_pair
using namespace std;
const int inf=1e18;
int n;
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
    cin>>n;
    int m=(n+1)/2;
    cout<<m<<'\n';
    rep(j,1,m){
        int l=m+2-j;
        int r=min(2*m+1-j,n);
        cout<<l<<" "<<r<<'\n';
    }
    cout.flush();
    string s; cin>>s;
    int k=0;
    for(char c:s) if(c=='1') k++;
    bool flag=true;
    rep(i,0,m-1){
        char c=(i>=m-k)?'1':'0';
        if(s[i]!=c){
        	flag=false;
        	break;
		}
    }
    int p;
    if(flag) p=k+1;
    else p=2*m+1-k;
    cout<<p<<"\n";
    cout.flush();
    return 0;
}













