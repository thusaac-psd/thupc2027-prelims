#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
using namespace std;
inline int read(){
	int x=0,y=1;
	char ch=getchar();
	while(ch<'0'||ch>'9'){
		if(ch=='-') y=-1;
		ch=getchar(); 
	}
	while(ch>='0'&&ch<='9'){
		x=x*10+(ch^48);
		ch=getchar();
	} 
	return x*y;
} 
int T,c[100];
char A[1000010],B[1000010]; 
void solve(){
	for(int i=0;i<26;i++) c[i]=0;
	scanf("%s",A+1);
	scanf("%s",B+1);
	int n=strlen(A+1),m=strlen(B+1);
	for(int i=1;i<=n;i++) c[A[i]-'a']++;
	for(int i=1;i<=m;i++) c[B[i]-'a']++;
	for(int i=0;i<26;i++){
		if(c[i]&1){
			putchar('0');
			return;
		}
	}
	putchar('1');
	return;
} 
signed main(){
	T=read();
	while(T--) solve();
	return 0;
}