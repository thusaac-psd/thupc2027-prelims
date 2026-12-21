#include <bits/stdc++.h>
using namespace std;
int t;
string a,b;
signed main(){
	cin>>t;
	while(t--){
		cin>>a>>b;
		int msk=0;
		for(int i=0;i<(int)a.size();++i){
			int c=a[i]-97;
			msk^=1<<c;
		}
		for(int i=0;i<(int)b.size();++i){
			int c=b[i]-97;
			msk^=1<<c;
		}
		if(msk==0) cout<<"1";
		else cout<<"0";
	}
	cout<<"\n";
	return 0;
}