#include<bits/stdc++.h>
#define For(i,j,k) for(int i=(j);i<=(k);i++)
#define foR(i,j,k) for(int i=(j);i>=(k);i--)
#define ull unsigned long long
#define double long double
#define i128 __int128
#define int long long
#define vi vector<int>
#define pb push_back
#define endl "\n"
using namespace std;
string a,b;
int cnta[30],cntb[30];
void solve(){
	cin>>a>>b;
    if((a.size()&1)!=(b.size()&1)){
        cout<<"0";
        return;
    }
    For(i,0,25)cnta[i]=cntb[i]=0;
    For(i,0,a.size()-1)cnta[a[i]-'a']++;
    For(i,0,b.size()-1)cntb[b[i]-'a']++;
    For(i,0,25){
        if((cnta[i]&1)!=(cntb[i]&1)){
            cout<<"0";
            return;
        }
    }
    cout<<"1";
	return;
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
//	freopen("yangli.in","r",stdin);
//	freopen("yangli.out","w",stdout);
	int T=1;
	cin>>T;
	while(T--)solve();
	return 0;
} 