#include<bits/stdc++.h>
#define int long long 
using namespace std;
const int N=30;
int t[N][2];
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int T;
	cin>>T;
	while(T--){
		string s,ss;
		cin>>s>>ss;
		bool fl=1;
		for(int i=0;i<=26;i++){
			t[i][0]=t[i][1]=0;
		} 
		for(int i=0;i<s.size();i++){
			t[s[i]-'a'][0]++;
		}
		for(int i=0;i<ss.size();i++){
			t[ss[i]-'a'][1]++;
		}
		for(int i=0;i<26;i++){
			int x=abs(t[i][0]-t[i][1]);
			if(x%2==1){
				cout<<"0";
				fl=0;
				break;
			}
		}
		if(fl){
			cout<<"1";
		}
	}
	return 0; 
} 