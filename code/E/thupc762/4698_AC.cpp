#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 1000000
int n,l[N],r[N];
void solve(){
    cin>>n;
    int len=(n+1)/2;
    cout<<len<<endl;
    for(int i=1;i<=len;++i){
        cout<<i<<" "<<i+len-1<<endl;
        //l[i]=i;r[i]=i+len-1;
    }
    cout.flush();
    string s;
    cin>>s;int m=s.length();
    s='!'+s;
    int id=0;
    for(int i=1;i<=m;++i)
        if(s[i]=='1'&&id==0)id=i;
        else if(s[i]=='0'&&id){
            cout<<i-1<<endl;
            return;
        }
    if(id==0)cout<<n<<endl;
    else cout<<len*2-(len-id+1)<<endl;
}
signed main(){
    ios::sync_with_stdio(false);cin.tie(nullptr);
    int T=1;
    //cin>>T;
    while(T--)solve();
    return 0;
}