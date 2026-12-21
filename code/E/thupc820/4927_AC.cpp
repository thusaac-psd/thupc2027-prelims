#include<bits/stdc++.h>
using namespace std;
namespace T5{
	int n;
	string s; 
	void solve(istream &cin=std::cin,ostream &cout=std::cout){
		cin >> n;
		int x=n/2,m=n-x;
		cout << m << '\n';
		for(int i=1;i<=m;i++) cout << i << ' ' << i+x-1 << '\n';
		cout.flush();
		cin >> s;
		s=" "+s;
		int l=1,r=n;
		bool b=0;
		for(int i=1;i<=m;i++){
			if(s[i]=='1'){
				b=1;
				l=max(l,i);
				r=min(r,i+x-1);
			}
			else{
				if(b) r=min(r,i-1);
				else l=max(l,i+x);
			}
		}
		cout << l << endl;
	}
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	T5::solve();
	return 0;
}