#include <bits/stdc++.h>
using namespace std;
int n,m,cnt;
string s;
int main(){
    cin>>n;
    m=(n+1)/2;
    cout<<m<<'\n';
    cout.flush();
    for(int i=1;i<=m;i++){
        cout<<i<<' '<<i+m-1<<'\n';
        cout.flush();
    }
    cin>>s;
    for(char c:s)cnt+=(c=='1');
    cout<<(s[0]=='1'?cnt:2*m-cnt)<<endl;
    return 0;

}