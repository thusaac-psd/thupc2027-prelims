#include<bits/stdc++.h>
using namespace std;
namespace T1{
	int T,c[26];
	string A,B;
	void solve(istream &cin=std::cin,ostream &cout=std::cout){
		cin >> T;
		while(T--){
			cin >> A >> B;
			for(int i=0;i<26;i++)c[i]=0;
			for(int i=0;i<(int)A.size();i++) c[(int)A[i]-'a']++;
			for(int i=0;i<(int)B.size();i++) c[(int)B[i]-'a']--;
			bool ans=1;
			for(int i=0;i<26;i++) if(abs(c[i])&1) ans=0;
			cout << ans;
		}
		cout << '\n';
	}
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	T1::solve();
	return 0;
}