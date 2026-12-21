#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=1e6+1000;
int T;
string A,B;
int n,m;
int cnta[N],cntb[N];
int a[N],b[N];
int sum[N],to[N];
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>T;
	while(T--){
		cin>>A>>B;
		n=A.size();m=B.size();
		for(int i=0;i<n;i++) cnta[a[i+1]=A[i]-'a'+1]++;
		for(int i=0;i<m;i++) cntb[b[i+1]=B[i]-'a'+1]++;
		int flag=0;
		for(int i=1;i<=26;i++){
			if(cnta[i]%2!=cntb[i]%2) flag=1;
			cnta[i]=cntb[i]=0;
		}
		
		if(flag==1) cout<<0;
		else cout<<1;
	}
	
	return 0;
}
/*
10
a
aaa
ab
ba
abc
ac
aa
bb
a
b
abc
bca
abac
cbbb
aabb
ccdd
ac
df
aaaa
a

*/