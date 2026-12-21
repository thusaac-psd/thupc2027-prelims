#include <bits/stdc++.h>
using namespace std;
long long n,m=1;
string s;
int main() {
fflush(stdout);
cout.flush();
cin>>n;
cout<<n<<endl;
	for(int i=1;i<=n;i++){
	cout<<i<<" "<<i<<endl;
	}
	cin>>s;
	s=s;
	for(int i=0;i<n;i++){
	if(s[i]=='1'){
	cout<<i+1;
	break;
	}
	}
	return 0;
}