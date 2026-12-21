#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int n,m,st,ed;
char s[N];
int main(){
    cin>>n;
    m=((n-1)>>1)+1;
    cout<<m<<'\n';
    for(int i=1;i<=m;i++){
        if(m+i<=n)cout<<i+1<<' '<<m+i<<'\n';
        else cout<<i+1<<' '<<n<<'\n';
    }
    cout.flush();
    cin>>(s+1),st=0,ed=0;
    for(int i=1;i<=m;i++){
        if(s[i]=='1'&&!st)st=i;
        if(s[i]=='1')ed=i;
    }
    // cout<<st<<' '<<ed<<'\n';
    if(st<=1){
        cout<<ed+1<<'\n';
    }
    else{
        cout<<m+st<<'\n';
    }
    return 0;
}