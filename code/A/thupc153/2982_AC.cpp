#include<bits/stdc++.h>
using namespace std;
void ts(){cout<<"IAKIOI"<<endl;}
int T, A[26], B[26];
string a, b; 
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>T;
	string ans;
	while(T--){
		cin>>a>>b;
		memset(A,0,sizeof A);
		memset(B,0,sizeof B);
		for(auto c:a)A[c-'a']^=1;
		for(auto c:b)B[c-'a']^=1;
		int flg=1;
		for(int i=0; i<26; i++)flg&=(A[i]==B[i]);
		ans+=(char)(flg+'0');
	}
	cout<<ans<<'\n';
	return 0;
}
