#include<bits/stdc++.h>
using namespace std;
const int N=2000005;
long long aa[30],bb[30],n,m;
char a[N],b[N];
int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int T;cin>>T;
	while(T--){
		for(int i=0;i<26;i++){
			aa[i]=0,bb[i]=0;
		}
		cin>>a>>b;
		n=strlen(a);m=strlen(b);
		for(int i=0;i<n;i++){
			aa[a[i]-'a']++;
		}for(int i=0;i<m;i++){
			bb[b[i]-'a']++;
		}
		int ans=1;
		for(int i=0;i<26&&ans;i++){
			if(aa[i]%2!=bb[i]%2)ans=0;
		}
		cout<<ans;
	}
	return 0;
}