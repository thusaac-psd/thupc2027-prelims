#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N = 1e5+5;
int n,m,a[N];
string s;
signed main(){
	cin>>n;
	if(n&1){
		int l = 1, r = n/2+1;
		cout<<n/2+1<<endl;
		while(r<=n) cout<<l<<" "<<r<<endl, l++, r++;
		cin>>s;
		int cnt1 = 0;
		for(auto v : s) cnt1 += (v=='1');
		if(cnt1==n/2+1) cout<<n/2+1<<endl;
		else{
			if(s[0]=='0'){
				int cnt = 0;
				for(int i = 0; i<s.size(); i++){
					if(s[i]=='0') cnt++;
					else break;
				}
				cout<<n/2+1+cnt<<endl;
			} else{
				int cnt = 0;
				for(int i = 0; i<s.size(); i++){
					if(s[i]=='1') cnt++;
					else break;
				}
				cout<<cnt<<endl;
			}
		}
	} else{
		int l = 1, r = n/2;
		cout<<n/2<<endl;
		while(r<n) cout<<l<<" "<<r<<endl, l++, r++;
		cin>>s;
		int cnt1 = 0;
		for(auto v : s) cnt1 += (v=='1');
		if(cnt1==n/2) cout<<n/2<<endl;
		else if(cnt1==0) cout<<n<<endl;
		else{
			if(s[0]=='0'){
				int cnt = 0;
				for(int i = 0; i<s.size(); i++){
					if(s[i]=='0') cnt++;
					else break;
				}
				cout<<n/2+cnt<<endl;
			} else{
				int cnt = 0;
				for(int i = 0; i<s.size(); i++){
					if(s[i]=='1') cnt++;
					else break;
				}
				cout<<cnt<<endl;
			}
		}
	}
	return 0;
}