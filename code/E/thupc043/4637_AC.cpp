#include<bits/stdc++.h>
using namespace std;
#define rep(i,n) for(int i=0;i<(int)n;i++)
#define fr first
#define sc second
#define P pair<int,int>
#define m_p make_pair
#define pb push_back
#define lowbit(x) x&(-x)
#define int long long
typedef long long ll;
typedef long double ld;
int l[100005],r[100005];
vector<int> g[100005];
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    //freopen("a.in","r",stdin);
    //freopen("a.out","w",stdout);
    int n,m=1;cin>>n;
    l[0]=0;r[0]=1;
    for(int i=1;i<n;i+=2){
        if(i==n-1){
            r[m-1]--;
        }
        else if(i+1==n-1){
            l[m]=i;r[m]=i+1;
            m++;
        }
        else{
            l[m]=i;r[m]=min(i+2,n);m++;
        }
    }
    cout<<m<<endl;
    for(int i=0;i<m;i++){
        //cout<<"HI"<<endl;
        cout<<l[i]+1<<" "<<r[i]+1<<endl;
        for(int j=l[i];j<=r[i];j++) g[j].pb(i);
    }
    string s;cin>>s;
    vector<int> ans;
    for(int i=0;i<m;i++){
        if(s[i]=='1'){
            ans.pb(i);
        }
    }
    for(int i=0;i<n;i++) if(ans==g[i]){
        cout<<i+1<<endl;
    }
	return 0;
}