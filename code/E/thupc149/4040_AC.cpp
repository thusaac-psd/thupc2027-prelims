#include<bits/stdc++.h>
using namespace std;
signed main(){
    int n;
    cin>>n;

    cout<<(n+1)/2<<endl;
    for(int i=1;i<=(n+1)/2;++i){
        int ll=i,rr=min(n,i+(n+1)/2-1);
        cout<<ll<<' '<<rr<<endl;
    }
    string s;
    cin>>s;
    s=' '+s;
    int ll=-1,rr;
    for(int i=1;i<=(n+1)/2;++i){
        if(s[i]=='1'){
            if(ll==-1){
                ll=i;
            }
            rr=i;
        }
    }
    if(ll==-1){
        cout<<n<<endl;
    }
    else if(ll==1){
        cout<<rr<<endl;
    }
    else{
        cout<<(n+1)/2+(ll-1)<<endl;
    }
}