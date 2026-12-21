#include<bits/stdc++.h>
using namespace std;
int n,m;
vector<pair<int,int>>pr;
inline void fl(){
    cout.flush();
}
string ans;
int main(){
    ios::sync_with_stdio(false);
    cin>>n;
    int _n=n;
    while(_n){
        m++;
        _n/=2;
    }
    m=max(m,(n+1)/2);
    for(int i=1;i<=m;++i){
        pr.push_back({i,min(m+i-1,n)});
    }
    cout<<m<<endl;
    for(auto i:pr){
        cout<<i.first<<" "<<i.second<<endl;
    }
    fl();
    cin>>ans;
    if(ans[0]=='0'){
        for(auto i=0;i<=m-1;++i){
            if(ans[i]=='1'){
                cout<<min(m+i,n)<<endl;
                fl();
                return 0;
            }
        }
    }
    else{
        for(auto i=0;i<=m-1;++i){
            if(ans[i]=='0'){
                cout<<i<<endl;
                fl();
                return 0;
            }
        }
    }
    cout<<m<<endl;
    fl();
    return 0;
}
//000010000
//000001000
//100000000
//000000001
//001
//010
//100