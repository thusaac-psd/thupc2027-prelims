#include<bits/stdc++.h>
#define N 1000005
#define ll long long
using namespace std;
template<typename T> void read(T &x){
	x=0;int f=0;char c=getchar();
	for(;c<'0'||c>'9';c=getchar()) f=(c=='-');
	for(;c>='0'&&c<='9';c=getchar()) x=x*10+c-'0';
	if(f) x=-x;
}
char s1[N],s2[N];
int cnt1[26],cnt2[26];
int main(){
	int T;
	read(T);
	string ans;
	while(T--){
		scanf("%s",s1+1);
		scanf("%s",s2+1);
		int n1=strlen(s1+1),n2=strlen(s2+1);
		for(int i=1;i<=n1;i++) cnt1[s1[i]-'a']++;
		for(int i=1;i<=n2;i++) cnt2[s2[i]-'a']++;
		int flag=1;
		for(int i=0;i<26;i++) if(cnt1[i]%2!=cnt2[i]%2) flag=0;
		ans+=(char)(flag+'0');
		memset(cnt1,0,sizeof(cnt1));
		memset(cnt2,0,sizeof(cnt2));
	}
	cout<<ans<<"\n";
	return 0;
}

