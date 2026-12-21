#include<bits/stdc++.h>
using namespace std;
int t;
string a,b;
bool ans[100005];
bool a_cnt[30],b_cnt[30];
int main(){
	ios::sync_with_stdio(false);
	cin.tie(NULL);
	cin>>t;
	for(int y=1;y<=t;y++){
		cin>>a>>b;
		memset(a_cnt,0,sizeof(a_cnt));
		memset(b_cnt,0,sizeof(b_cnt));
		ans[y]=1;
		for(char z:a){
			a_cnt[z-'a']=!a_cnt[z-'a'];
		}
		for(char z:b){
			b_cnt[z-'a']=!b_cnt[z-'a'];
		}
		for(int z=0;z<26;z++){
			if(a_cnt[z]!=b_cnt[z]){
				ans[y]=0;
				break;
			}
		}
	}
	for(int z=1;z<=t;z++)cout<<ans[z];
	return 0;
}