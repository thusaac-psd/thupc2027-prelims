#include <bits/stdc++.h>
#define ls rt<<1
#define rs rt<<1|1
#define pr pair<int,int> 
#define fi first
#define se second
#define mk make_pair
#define lb(x) (x&(-x))
#define For(i,l,r) for(int i=(l);i<=(r);i++)
#define Rep(i,r,l) for(int i=(r);i>=(l);i--)
#define ll long long
#define ull long long
using namespace std;
const int N=2e5+3,mod=1e9+7,inf=1e9;
const ll inff=1e18;
int _,Uid;
int n;
int a,b;
string s,t;
void MAIN_solve(){
    cin>>s>>t;
    a=b=0;
    for(char i:s) a^=(1<<(i-'a'));
    for(char i:t) b^=(1<<(i-'a'));
    cout<<(a==b);
}
signed main(){
    ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    _=1;
    cin>>_;
    for(Uid=1;Uid<=_;Uid++) MAIN_solve();
    return 0;
}
