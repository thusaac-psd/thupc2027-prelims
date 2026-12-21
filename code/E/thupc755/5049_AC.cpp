#include <bits/stdc++.h>
using namespace std;
string b;
void solve(){
    int n;
    if(!(cin>>n)) return ;
    if(n==1){
        cout<<1<<"\n1 1\n";
        cout.flush();
        char c;cin>>c;
        cout <<1<<"\n";
        cout.flush();
        return ;
    }
    int m=(n+1)/2;
    cout<<m<<"\n";
    for(int j=1;j<=m;j++) cout<<j+1<<" "<<min(n,m+j)<<"\n";
    fflush(stdout);
    cin>>b;
    int l=-1,r=-1;
    for (int i=1;i<=m;i++){
        if (b[i-1]=='1') {
            if(l==-1){
                l=i;
            }
            r=i;
        }
    }
    int p;
    if (l==-1)  p=1;
    else if (r<m) p=r+1;
    else p=l+m;
    cout<<p;
    fflush(stdout);
}
int main()
{   
    int T=1;
    while(T--) solve();
    return 0;
}