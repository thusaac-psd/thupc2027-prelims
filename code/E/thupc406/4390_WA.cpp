#include <iostream>
using namespace std;
const int N=2e5+10;
int n,m,s[N];
int main(){
    cin>>n;
    m=(n+1)/2;
    cout<<m<<'\n';
    cout.flush();
    for(int i=1;i<=m;i++){
        int l,r;
        if(i==1) l=1,r=2;
        else if(i==m) l=2*m-2,r=2*m-1;
        else l=2*i-2,r=2*i;
        l=max(l,1),r=min(r,n);
        cout<<l<<' '<<r<<'\n';
        cout.flush();
    }
    int f1=0,f2=0;
    string s;cin>>s;
    for(int i=1;i<=m;i++){
        if((s[i-1]-'0')==1){
            if(f1) f2=i;
            else f1=i;
        }
    }
    int ans=0;
    if(!f1) ans=n;
    else if(!f2){
        if(f1==1) ans=1;
        else ans=2*f1-1;
    }
    else ans=2*f1;
    cout<<ans;
    cout.flush();
    return 0;
}