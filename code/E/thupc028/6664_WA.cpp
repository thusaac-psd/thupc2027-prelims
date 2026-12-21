#include <bits/stdc++.h>
#define mem(a,v) memset(a,v,sizeof(a))
#define endl '\n'
#define FILE(x) freopen(x".in","r",stdin),freopen(x".out","w",stdout);
#define pii pair<int,int>
#define pll pair<long long,long long>
#define st first
#define nd second
#define pb push_back
using namespace std;
using ll=long long;
using lld=long double;
const int N=1e5+10;
int n,m;
pii qry[N];
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    // FILE("");
    cin>>n;
    if(n==2){
        cout<<"1\n1 1\n";
        cout.flush();
        int k;cin>>k;
        if(k==1)cout<<1;
        else cout<<0;
        return 0;
    }
    qry[++m]={1,2};
    // if(m!=(n+1)/2){
    //     cout<<"WTF\n",cout.flush();
    //     return 0;
    // }
    int l=2,r=4;
    for(;r<=n-(n%2==0);l+=2,r+=2)qry[++m]={l,r};
    qry[m+1]={qry[m].nd,qry[m].nd+1},m++;
    cout<<m<<endl;
    for(int i=1;i<=m;i++)cout<<qry[i].st<<' '<<qry[i].nd<<endl;
    cout.flush();
    bool flag=0;
    for(int i=1;i<=m;i++){
        char ch;cin>>ch;
        if(!flag&&ch=='1'){
            // cerr<<i<<endl;
            if(i==m)cout<<qry[i].nd;
            else{
                cin>>ch,m--;
                if(ch=='1')cout<<qry[i].nd;
                else cout<<qry[i].nd-1;
            }
            cout.flush(),flag=1;
        }
    }
    if(!flag)cout<<n;cout.flush();
    return 0;
}