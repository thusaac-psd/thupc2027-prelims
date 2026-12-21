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
	if(n==2){
		if(s[0]=='1') cout<<1<<endl;
		else cout<<2<<endl;
		fflush(stdout);
		return 0;
	}
	m=(n+2-1)/2;
	int cn = s[0] =='1' ? 1:m;
	int i=1;
	int idx = -1;
	int idx2 = -1;
	for(;i<s.size();i++){
		if(s[i]=='1'){
			if(idx == -1) idx2=i;
			idx = i;
		}
	}
	if(idx == -1){
		if(cn==m) cout<<n<<endl;
		else cout<<1<<endl;
	}
	else{
		if(cn ==1)
		cout<<cn+idx<<endl;
		else{
			cout<<cn+idx2<<endl;
		}
	}
	fflush(stdout);
	return 0;
}