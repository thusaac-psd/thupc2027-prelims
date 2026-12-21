#include<bits/stdc++.h>
using namespace std;
int t,cnta[155],cntb[155];
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>t;
	while(t--){
		memset(cnta,0,sizeof(cnta));
		memset(cntb,0,sizeof(cntb));
		string a,b;
		bool f=1;
		cin>>a>>b;
		if(a.size()%2!=b.size()%2){
			cout<<0;
			continue;
		}
		for(int i=0;i<a.size();i++){
			cnta[a[i]]++;
		}
		for(int i=0;i<b.size();i++){
			cntb[b[i]]++;
		}
		for(int i='a';i<='z';i++){
			if(abs(cnta[i]-cntb[i])%2==1){
				f=0;
				break;
			}
		}
		if(f){
			cout<<1;
		}
		else{
			cout<<0;
		}
	}
	cout<<"\n";
	return 0;
}