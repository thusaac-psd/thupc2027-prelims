#include <bits/stdc++.h>
using namespace std;
int t;
string a,b;
int main() {
	cin>>t;
	while(t--){
		cin>>a>>b;
		int ma=0,mb=0;
		for(int i=0;i<a.size();i++) ma^=1<<(a[i]-'a');
		for(int i=0;i<b.size();i++) mb^=1<<(b[i]-'a');
		if(ma==mb) cout<<1;
		else cout<<0;
	}
    return 0;
}