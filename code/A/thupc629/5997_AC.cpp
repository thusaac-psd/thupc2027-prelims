#include<bits/stdc++.h>
using namespace std;
int cnt[110];
char a[1000010],b[1000010];
vector<int>ans;
int main(){
	int t;
	cin>>t;
	while(t--){
		cin>>a>>b;
		int n=strlen(a),m=strlen(b);
		for(int i=1;i<=26;i++)cnt[i]=0;
		for(int i=0;i<n;i++)cnt[a[i]-'a'+1]^=1;
		for(int i=0;i<m;i++)cnt[b[i]-'a'+1]^=1;
		int res=1;
		for(int i=1;i<=26;i++){
			if(cnt[i])res=0;
		}
		ans.push_back(res);
	}
	for(int j:ans)cout<<j;
	return 0;
}