# include <bits/stdc++.h>

const int N=1000010,INF=0x3f3f3f3f;

inline int read(void){
	int res,f=1;
	char c;
	while((c=getchar())<'0'||c>'9')
		if(c=='-') f=-1;
	res=c-48;
	while((c=getchar())>='0'&&c<='9')
		res=res*10+c-48;
	return res*f;
}

char s[N],t[N];

int buc[30];

inline void solve(void){
	scanf("%s",s+1),scanf("%s",t+1);
	int n=strlen(s+1),m=strlen(t+1);
	
	memset(buc,0,sizeof(buc));
	
	for(int i=1;i<=n;++i) ++buc[s[i]-'a'];
	for(int i=1;i<=m;++i) ++buc[t[i]-'a'];
	
	for(int i=0;i<26;++i) if(buc[i]&1){
		putchar('0'); return;
	}
	putchar('1');
	
	return;
}

int main(void){
//	freopen("in.txt","r",stdin);
	
	int T=read();
	while(T--) solve();


	return 0;
}
