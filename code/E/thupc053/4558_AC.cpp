#include <bits/stdc++.h>
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
using namespace std;
typedef long long ll;
pair<int,int>jjj(pair<int,int>x,pair<int,int>y){
    return {max(x.first,y.first),min(x.second,y.second)};
}
int cf[100005];
void add(int l,int r){
    if(l>r){
        return;
    }
    cf[l]++;
    cf[r+1]--;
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
            add(1,i-1);
            add(i+n/2,n);
        }else{
            add(i,i+n/2-1);
        }
    }
    rep(i,1,n){
        cf[i]+=cf[i-1];
        if(!cf[i]){
            cout<<i<<"\n";
            return 0;
        }
    }
    return 0;
}