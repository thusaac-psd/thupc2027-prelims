#include<bits/stdc++.h>
using namespace std;
string a,b;
int x[30];
int main(){
	ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
	int T;
	cin>>T;
	while(T--){
		cin>>a>>b;
		bool f=1;
		int u=a.size(),v=b.size();
		memset(x,0,sizeof(x));
		for(int i=0;i<u;i++){
			x[a[i]-'a']++;
		}
		for(int i=0;i<v;i++){
			x[b[i]-'a']++;
		}
		for(int i=0;i<26;i++){
			if(x[i]%2==1){
				f = 0;
				break;
			}
		}
		if(f){
			cout<<'1';
		}else{
			cout<<'0';
		}
	}
	return 0;
}