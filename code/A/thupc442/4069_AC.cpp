#include <bits/stdc++.h>
#define fi first
#define se second
#define inf 0x3f3f3f3f
#define infLL 0x3f3f3f3f3f3f3f3f
using namespace std;
typedef unsigned int uint;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 i128;
typedef pair<int,int> pii;

//char ibuf[1<<20], *ibufp1, *ibufp2;
//#define gc() (ibufp1==ibufp2 && (ibufp2=(ibufp1=ibuf)+fread(ibuf,1,1<<20,stdin)), *ibufp1++)
//inline int read(){
//	int num = 0, mul = 1, ch = gc();
//	for(;!isdigit(ch);ch=gc()) if(ch=='-') mul = -1;
//	for(;isdigit(ch);ch=gc()) num = (num<<3) + (num<<1) + (ch^48);
//	return num * mul;
//}
//inline ll readLL(){
//	ll num = 0LL;
//	int mul = 1, ch = gc();
//	for(;!isdigit(ch);ch=gc()) if(ch=='-') mul = -1;
//	for(;isdigit(ch);ch=gc()) num = (num<<3) + (num<<1) + (ch^48);
//	return num * mul;
//}

int cnt[26];
int solve(){
	string A, B;
	cin>>A>>B;
	int n = A.size(), m = B.size();
	if(abs(n - m) & 1){
		return 0;
	}
	fill(cnt, cnt+26, 0);
	for(int i=0;i<n;i++){
		cnt[A[i]-'a']++;
	}
	for(int i=0;i<m;i++){
		cnt[B[i]-'a']--;
	}
	for(int i=0;i<26;i++){
		if(abs(cnt[i]) & 1){
			return 0;
		}
	}
	return 1;
}

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
//	freopen(".in","r",stdin);
//	freopen(".out","w",stdout);

	int Q;
	cin>>Q;
	while(Q--){
		cout<<solve();
	}
	
	return 0;
}
