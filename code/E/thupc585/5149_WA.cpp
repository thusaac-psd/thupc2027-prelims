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
int n;
string s;
void solve(){
	cin>>n;
	cout<<n-2<<endl;
	For(i,1,n-2)cout<<i<<" "<<i+1<<endl;
	cin>>s;
	For(i,1,n-3){
		if(s[i-1]=='1'&&s[i]=='1'){
			cout<<i+1<<endl;
			return;
		}
	}
	if(s[0]=='1')cout<<"1"<<endl;
	else if(s[n-3]=='1')cout<<n-1<<endl;
	else cout<<n<<endl; 
	return;
}
signed main(){
//	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
//	freopen("yangli.in","r",stdin);
//	freopen("yangli.out","w",stdout);
	int T=1;
//	cin>>T;
	while(T--)solve();
	return 0;
} 