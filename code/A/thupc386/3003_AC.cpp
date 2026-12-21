#include<bits/stdc++.h>
using namespace std;
const int MAXN=26+5;
int t;
string a,b;
int cnt[MAXN];
int main(){
	cin>>t;
	while(t--){
		cin>>a>>b;
		memset(cnt,0,sizeof(cnt));
		for(int i=0;i<a.length();i++){
			cnt[a[i]-'a']^=1;
		}
		for(int i=0;i<b.length();i++){
			cnt[b[i]-'a']^=1;
		}
		bool flag=true;
		for(int i=0;i<26;i++){
			flag&=(!cnt[i]);
		}
		if(flag){
			printf("1");
		}
		else{
			printf("0");
		}
	}
} 