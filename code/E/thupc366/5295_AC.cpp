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
#define i128 __int128
using namespace std;
const int N=2e5+3,mod=1e9+7;
const ll inf=1e18;
int _,Uid;
int n;
string str;
void MAIN_solve(){
    cin>>n;
    int mid=(n+1)/2;
    cout<<mid<<endl;
    For(i,1,mid) cout<<i<<" "<<i+mid-1<<endl;
    cin>>str;
    int pos=0;
    For(i,1,mid-1)
        if(str[i]!=str[i-1]){
            pos=i;
            break;
        }
    if(!pos){
        if(str[0]=='1') cout<<mid<<endl;
        else cout<<n<<endl;
    }else{
        if(str[0]=='1') cout<<pos<<endl;
        else cout<<pos+mid<<endl;
    }cout.flush();
}
signed main(){
    // ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    _=1;
    // cin>>_;
    for(Uid=1;Uid<=_;Uid++) MAIN_solve();
    return 0;
}
