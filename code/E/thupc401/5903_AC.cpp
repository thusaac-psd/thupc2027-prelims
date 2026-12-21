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
    if(n==1){
        cout<<0<<endl;
        fl();
        cout<<1<<endl;
        fl();
        return 0;
    }
    if(n==2){
        cout<<1<<endl;
        cout<<"1 1"<<endl;
        fl();
        int op;cin>>op;
        cout<<(op==1?1:2)<<endl;
        fl();
        return 0;
    }
    if(n==4){
        cout<<2<<endl;
        cout<<"1 2"<<endl;
        cout<<"2 3"<<endl;
        fl();
        string sd;cin>>sd;
        if(sd=="10") cout<<1<<endl;
        else if(sd=="11") cout<<2<<endl;
        else if(sd=="01") cout<<3<<endl;
        else cout<<4<<endl;
        fl();
        return 0;
    }
    m=(n+1)/2;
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
        cout<<n<<endl;
        fl();
        return 0;
    }
    else{
        for(auto i=0;i<=m-1;++i){
            if(ans[i]=='0'){
                cout<<i<<endl;
                fl();
                return 0;
            }
        }
        cout<<m<<endl;
        fl();
        return 0;
    }
}
//000010000
//000001000
//100000000
//000000001
//001
//010
//100