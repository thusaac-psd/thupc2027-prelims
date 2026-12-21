#include<bits/stdc++.h>
using namespace std;
int t,n,cnt[26];
string a,b;
bool flag;
int main(){
	cin>>t;
	while(t--){
		cin>>a>>b;
		memset(cnt,0,sizeof(cnt));
		for(char ch:a){
			cnt[ch-'a']++;
		}
		for(char ch:b){
			cnt[ch-'a']++;
		}
		flag=1;
		for(int i=0;i<26;i++){
			if(cnt[i]&1){
				flag=0;
			}
		}
		printf("%d",flag);
	}
	return 0;
}