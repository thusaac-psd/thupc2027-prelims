#include <bits/stdc++.h>
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
using namespace std;
typedef long long ll;
pair<int,int>jjj(pair<int,int>x,pair<int,int>y){
    return {max(x.first,y.first),min(x.second,y.second)};
}
int main(){
    int n;
    cin>>n;
    string s;
    int m=(n+1)/2;
    cout<<m<<endl;
    rep(i,1,m){
        cout<<i<<" "<<i+n/2-1<<endl;
    }
    cin>>s;
    s=" "+s;
    pair<int,int>jj={0,0};
    rep(i,1,m){
        if(s[i]=='1'){
            if(jj==make_pair(0,0)){
                jj={i,i+n/2-1};
            }else{
                jj=jjj(jj,{i,i+n/2-1});
            }
        }
    }
    if(jj==make_pair(0,0)){
        cout<<n<<endl;
    }else{
        cout<<jj.first<<endl;
    }
    return 0;
}