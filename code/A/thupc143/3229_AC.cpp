#include<bits/stdc++.h>
using namespace std;
const int N=1e6+5;
int T,n,m;
char A[N],B[N];
string ans;
int cs[26];
void solve(){
	scanf("%s%s",A+1,B+1);
	n=strlen(A+1),m=strlen(B+1);
	for(int i=0;i<26;i++) cs[i]=0;
	for(int i=1;i<=n;i++) cs[A[i]-'a']^=1;
	for(int i=1;i<=m;i++) cs[B[i]-'a']^=1;
	bool flag=1;
	for(int i=0;i<26;i++) if(cs[i]) flag=0;
	if(flag) ans+="1";
	else ans+="0";
}
int main(){
	scanf("%d",&T);
	while(T--) solve();
	cout<<ans;
	return 0;
}
