#include<bits/stdc++.h>
using namespace std;
int n,m,shu=0;
string ppp;
int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin>>n;
	m=((n-1)/2)+1;
	cout<<m<<'\n';cout.flush();
	for(int i=1;i<=m;i++){
		cout<<i<<" "<<i+m-1<<'\n';
		cout.flush();
	}
	cin>>ppp;
	for(int i=0;i<m;i++){
		if(ppp[i]=='1'){
			shu++;
		}
	}
	if(ppp[0]=='1'){
		cout<<shu;cout.flush();
	}else{
		cout<<2*m-shu;
		cout.flush();
	}
	return 0;
}