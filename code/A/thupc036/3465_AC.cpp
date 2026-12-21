#include<bits/stdc++.h>
using namespace std;
int t,p[26];
bool f;
string a,b;
signed main(){
	cin.tie(nullptr)->sync_with_stdio(0);
	cin>>t;
	while(t--){
		cin>>a>>b;
		for(int i=0;i<=25;i++){
			p[i]=0;
		}
		for(char c:a){
			p[c-'a']++;
		}
		for(char c:b){
			p[c-'a']++;
		}
		f=1;
		for(int i=0;i<=25;i++){
			if(p[i]&1){
				f=0;
				break;
			}
		}
		cout<<f;
	}
	return 0;
}