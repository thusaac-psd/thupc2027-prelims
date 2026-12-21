#include<bits/stdc++.h>
using namespace std;
const int N=2e6+100;
int cnt[110];
char a[N],b[N];
void work() {
	for(int i=1;i<=26;i++) {
		cnt[i]=0;
	}
	scanf("%s",a+1);
	scanf("%s",b+1);
	int n=strlen(a+1);
	int m=strlen(b+1);
	for(int i=1;i<=n;i++) {
		cnt[a[i]-'a'+1]++;
	}
	for(int j=1;j<=m;j++) {
		cnt[b[j]-'a'+1]--;
	}
	bool flag=0;
	for(int i=1;i<=26;i++) {
		if(cnt[i]%2) {
			flag=1;
		}
	}
	if(flag) {
		cout<<'0';	
	}
	else cout<<'1';
}
inline int read() {int x;cin>>x;return x;}
signed main() {
	int t=read();
	while(t--) work();
}