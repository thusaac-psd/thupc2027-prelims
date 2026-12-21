#include<bits/stdc++.h>
using namespace std;
signed main(){
	int n;cin>>n;
	int m = (n+2-1)/2;
	cout<<m<<endl;
	fflush(stdout);
	int cnt = 1,end=m; 
	while(m--){
		cout<<cnt<<" "<<end<<endl;
		cnt++,end++;
	}
	fflush(stdout);
	string s;cin>>s;
	m=(n+2-1)/2;
	int cn = s[0] =='1' ? 1:m;
	int i=1;
	for(;i<s.size();i++){
		if(s[i]=='1') break;
	}
	if(i==s.size()){
		if(cn==m+1) cout<<n<<endl;
		else cout<<1<<endl;
	} 
	else{
		cout<<cn+i<<endl;
	}
	fflush(stdout);
	return 0;
}