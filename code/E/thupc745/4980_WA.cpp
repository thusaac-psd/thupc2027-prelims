#include <bits/stdc++.h>
using namespace std;
long long n,m=1;
string s;
int main() {
fflush(stdout);
cout.flush();
cin>>n;
cout<<n;
	for(int i=1;i<=n;i++){
	cout<<i<<" "<<i;
	}
	cin>>s;
	s=' '+s;
	for(int i=1;i<=n;i++){
	if(s[i]=='1'){
	cout<<i;
	break;
	}
	}
	return 0;
}