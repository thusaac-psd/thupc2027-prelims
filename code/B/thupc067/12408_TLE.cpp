#include <bits/stdc++.h>
static char buf[1000000],*paa=buf,*pd=buf;
static char buf2[1000000],*pp=buf2;
#define getchar() paa==pd&&(pd=(paa=buf)+fread(buf,1,1000000,stdin),paa==pd)?EOF:*paa++
inline void pc(char ch){
	if(pp-buf2==1000000) fwrite(buf2,1,1000000,stdout),pp=buf2;
	*pp++=ch;
}
inline void pcc(){
	fwrite(buf2,1,pp-buf2,stdout);
	pp=buf2;
}
inline int read(void){
	int w=1;
	register int x(0);register char c(getchar());
	while(c<'0'||c>'9'){if(c=='-') w=-1;c=getchar();}
	while(c>='0'&&c<='9')x=(x<<1)+(x<<3)+(c^48),c=getchar();
	return w*x;
}
void write(int x){
	static int sta[20];
	int top=0;
	do{
		sta[top++]=x%10,x/=10;
	}while(x);
	while(top) pc(sta[--top]+48);
}
void we(int x){
	write(x);
	pc('\n');
}

#pragma GCC optimize("Ofast,no-stack-protector,unroll-loops")
//#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,tune=native")
//#pragma GCC optimize("Ofast,unroll-loops")
//#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#define LL long long
#define MOD (10000000000000061ll)
//std::vector<int> tq[7500009];
int N,mi,ct;char s[15000009];
int hd[20000009],to[30000009],k,cc,q1;
int tx[30000009],v1[30000009],v2[30000009],c1,as,hd2[7500009],nxt2[15000009],nxt[30000009];
long long v3[30000009];
char vi[20000009];
//inline bool cmp(int x,int y) {
//	return v3[x]<v3[y];
//}
inline void co(int u,int v) {
	to[++k]=v;nxt[k]=hd[u];hd[u]=k;
}
int cq[32768+5];unsigned short le[30000009];
void st() {
	long long BB=1;
	for(int i=1;i<=2;i++) {
		memset(cq,0,sizeof(cq));
		#pragma GCC unroll 16
		for(int k=1;k<=c1;k++) {
			le[k]=(v3[tx[k]]/BB)%32768;
			cq[le[k]+1]++;
		}
		#pragma GCC unroll 16
		for(int k=1;k<=32768;k++) {
			cq[k]+=cq[k-1];
		}
		#pragma GCC unroll 16
		for(int k=1;k<=c1;k++) {
			to[++cq[le[k]]]=tx[k];
		}
		#pragma GCC unroll 16
		for(int k=1;k<=c1;k++) tx[k]=to[k];
		BB*=32768;
	}
}
int cf=0;
void dfs(int n) {
	for(int i=hd[n];i;i=nxt[i]) {
		if((vi[to[i]]&1)==0) {
			vi[to[i]]++;
			if(to[i]<=N) cf++;
			if(vi[to[i]]&2) dfs(to[i]);
		}
	}
}
int p;
void sv() {
	for(int i=1;i<=N;i++) vi[i]=2;
		
	vi[p]++;
	dfs(p);
	int aa=0;cf=1;
	for(int i=mi;i>=1;i--) {
		for(int j=hd2[i];j;j=nxt2[j]) {
			int x=j+N;vi[x]+=2;
		//	printf("?? %d %d\n",i,j);
			if(vi[x]&1) {
				dfs(x);
			}
		}
		if(cf==N) {
			aa=i;
			break;
		}
	}
	as=std::min(as,aa);	
}
//int qv()
signed main(void) {
	srand(time(0));
//	N=150000;
	N=read();
//	scanf("%d",&N);
	if(N==1) {
		printf("0");
		return 0;
	}
	std::mt19937 rng(114);
	q1=0;
	mi=15000000;
	char ccc=0;int uu=0;
	char op=getchar();
	for(int i=1;i<=N;i++) {
		
		int tt=0;
		while(op<'a'||op>'z') op=getchar();
		while(op>='a'&&op<='z') {
			s[++tt]=op;op=getchar();
		}
		s[tt+1]=0;
	//	printf("%s\n",s+1);
//		for(int j=1;j<=100;j++) s[j]=rand()%2+'a';
//		scanf("%s",s+1);

	//	printf("%d\n",strlen(s+1));
		long long hsh=0;
		int le=strlen(s+1);
	//	ll[i]=c1+1;rr[i]=c1+le;
		#pragma GCC unroll 16
		for(int j=1;j<=le;j++) {
			hsh=(hsh*137ll+s[j]-'a'+17)%MOD;
		//	int ix=qv(hsh);
			c1++;
			v1[c1]=2*i;v2[c1]=j;v3[c1]=hsh;
			tx[++q1]=c1;
		}
//		printf("%d\n",N);
		LL vv=1;
		mi=std::min(mi,le);
		hsh=0;
		#pragma GCC unroll 16
		for(int j=le;j>=1;j--) {
			hsh=(hsh+1ll*(s[j]-'a'+17)*vv)%MOD;
			vv=vv*137ll%MOD;
		//	int ix=qv(hsh);
			c1++;
			v1[c1]=2*i+1;v2[c1]=le-j+1;v3[c1]=hsh;
			tx[++q1]=c1;
		}
		//printf("%d\n",N);
	}
//	if(uu==0) {
//		printf("%d",mi);
//		return 0;
//	}
//	if(N==2) {
//
//	}
	st();
	p=rand()%N+1;
	int r;
//	return 0;
	as=mi;
	cc=0;
	for(int i=1;i<=q1;i=r+1) {
		r=i;
		while(r<q1&&v3[tx[r]]==v3[tx[r+1]]) r++;
		if(i==r) continue;
		cc++;
		int ll=std::min(v2[tx[i]],mi);
		nxt2[cc]=hd2[ll];hd2[ll]=cc;
//		cl[j]=v1[tx[j]];
		for(int j=i;j<=r;j++) {
			if(v1[tx[j]]%2==0) {
				co(v1[tx[j]]/2,N+cc);
			} else {
				co(N+cc,v1[tx[j]]/2);
			}
		}
	}
//	return 0;
	sv();
//	assert(clock()<3*CLOCKS_PER_SEC);
	if(clock()<1.5*CLOCKS_PER_SEC) {
	//	assert(0);
	memset(hd,0,sizeof(hd));k=0;
	cc=0;
	for(int i=1;i<=q1;i=r+1) {
		r=i;
		while(r<q1&&v3[tx[r]]==v3[tx[r+1]]) r++;
		if(i==r) continue;
		cc++;
		for(int j=i;j<=r;j++) {
			if(v1[tx[j]]%2==0) {
				co(N+cc,v1[tx[j]]/2);
			} else {
				co(v1[tx[j]]/2,N+cc);
			}
		}
	}
	memset(vi,0,sizeof(vi));

	sv();
	}
	if(as<0) as=0;printf("%d",as);
}
