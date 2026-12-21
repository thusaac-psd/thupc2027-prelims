#include<bits/stdc++.h>
#define ll long long
#define pi pair
#define fi first
#define se second
using namespace std;

const ll mod=998244353;
const ll N=1000005;

string a,b;
ll f[N],g[N];
void sol(){
    cin>>a>>b;
    for(int i=1;i<=26;i++)f[i]=g[i]=0;
    for(auto x:a)f[x-'a'+1]++;
    for(auto x:b)g[x-'a'+1]++;

    for(int i=1;i<=26;i++){
        if((f[i]+g[i])&1){
            cout<<0;
            return ;
        }
    }
    cout<<1;
}
int main(){
    int ttt=1;
    cin>>ttt;
    while(ttt--)sol();
    return 0;
}