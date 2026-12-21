#include<bits/stdc++.h>
using namespace std;
using ll=long long;
int main(){
    ll T;cin>>T;
    while(T--){
        string a,b,ao,bo;cin>>a>>b;
        ll a0=0,a1=0,b0=0,b1=0;
        if((a.size()%2)!=(b.size()%2)){cout<<0;continue;}
        sort(a.begin(),a.end());
        sort(b.begin(),b.end());
        for(ll i=0,j=0;i<a.size()&&j<a.size();i=j){
            while(j<a.size()&&a[i]==a[j]) j++;
            if((j-i)&1) a1++,ao.push_back(a[i]);
            else a0++;
        }
        for(ll i=0,j=0;i<b.size()&&j<b.size();i=j){
            while(j<b.size()&&b[i]==b[j]) j++;
            if((j-i)&1) b1++,bo.push_back(b[i]);
            else b0++;
        }
        sort(ao.begin(),ao.end());
        ao.erase(unique(ao.begin(),ao.end()),ao.end());
        sort(bo.begin(),bo.end());
        bo.erase(unique(bo.begin(),bo.end()),bo.end());
        if(ao!=bo){cout<<0;continue;}
        if(!a1){
            if(!b0) cout<<0;
            else cout<<1;
        }
        else cout<<1;
    }
}