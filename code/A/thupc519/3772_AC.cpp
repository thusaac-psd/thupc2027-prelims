#include<bits/stdc++.h>
using namespace std;
int cnt[26];
int main(){
	int t;
	cin>>t;
	while(t--){
		string a,b;
		cin>>a>>b;
		memset(cnt,0,sizeof(cnt));
		for(int i=0;i<a.size();i++)
			cnt[a[i]-'a']++;
		for(int i=0;i<b.size();i++)
			cnt[b[i]-'a']--;
		int flag=1;
		for(int i=0;i<26;i++){
			if(cnt[i]%2)
				flag=0;
		}
		cout<<flag;
	}
	return 0;
}