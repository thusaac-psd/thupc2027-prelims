#include <bits/stdc++.h>
#pragma GCC optimize("Ofast,no-stack-protector")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,tune=native")
#pragma GCC optimize("Ofast,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#define LL long long
#define MOD (10000000000000061ll)
//std::vector<int> tq[7500009];
int N,mi,ct;char s[15000009];
int hd[20000009],to[30000009],k,cc,q1;
int tx[30000009],v1[30000009],v2[30000009],c1,as,hd2[7500009],nxt2[15000009];
long long v3[30000009],v4[30000009];
bool vi[20000009],vi2[20000009];
//inline bool cmp(int x,int y) {
//	return v3[x]<v3[y];
//}
inline void co(int u,int v) {
	to[++k]=v;v2[k]=hd[u];hd[u]=k;
}
int cq[65536+5];unsigned short le[30000009];
void st() {
	long long BB=1;
	for(int i=1;i<=2;i++) {
		memset(cq,0,sizeof(cq));
		#pragma GCC unroll 16
		for(int k=1;k<=c1;k++) {
			le[k]=(v3[tx[k]]/BB)%65536;
			cq[(signed)le[k]+1]++;
		}

		for(int k=1;k<=65536;k++) {
			cq[k]+=cq[k-1];
		}
		#pragma GCC unroll 16
		for(int k=1;k<=c1;k++) {
			to[++cq[le[k]]]=tx[k];
		}
		#pragma GCC unroll 16
		for(int k=1;k<=c1;k++) tx[k]=to[k];
		BB*=65536;
	}
}
int cf=0;
void dfs(int n) {
	for(int i=hd[n];i;i=v2[i]) {
		if(vi2[to[i]]==0) {
			vi2[to[i]]=1;
			if(to[i]<=N) cf++;
			if(vi[to[i]]) dfs(to[i]);
		}
	}
}
void sv() {
	for(int i=1;i<=N;i++) vi[i]=1;
	vi2[1]=1;
	dfs(1);
	int aa=0;cf=1;
	for(int i=mi;i>=1;i--) {
		for(int j=hd2[i];j;j=nxt2[j]) {
			int x=j+N;vi[x]=1;
		//	printf("?? %d %d\n",i,j);
			if(vi2[x]) {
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
	N=2;
	//scanf("%d",&N);
	if(N==1) {
		printf("0");
		return 0;
	}
	std::mt19937 rng(114);
	q1=0;
	mi=15000000;
	char ccc=0;int uu=0;
	for(int i=1;i<=N;i++) {
		for(int j=1;j<=15000000/2;j++) s[j]='a';
	//	scanf("%s",s+1);

	//	printf("%d\n",strlen(s+1));
		long long hsh=0;
		int le=strlen(s+1);
		for(int j=1;j<=le;j++) {
			if(ccc&&s[j]!=ccc) uu=1;ccc=s[j];
		}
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
	for(int i=1;i<=q1;i++) {
		v4[i]=v3[tx[i]];	
	}
	for(int i=1;i<=q1;i++) {
		v3[i]=v4[i];
	}
	for(int i=1;i<=q1;i++) {
		v4[i]=v1[tx[i]];	
	}
	for(int i=1;i<=q1;i++) {
		v1[i]=v4[i];
	}
	for(int i=1;i<=q1;i++) {
		v4[i]=v2[tx[i]];	
	}
	for(int i=1;i<=q1;i++) {
		v2[i]=v4[i];
	}
	int r;cc=0;
	for(int i=1;i<=q1;i=r+1) {
		r=i;
		while(r<q1&&v3[r]==v3[r+1]) r++;
		if(i==r) continue;
		cc++;
		int ll=std::min(v2[i],mi);
//		printf("%d %d\n",cc,ll);
		nxt2[cc]=hd2[ll];hd2[ll]=cc;
	}
//	return 0;
	as=mi;
	cc=0;
	for(int i=1;i<=q1;i=r+1) {
		r=i;
		while(r<q1&&v3[r]==v3[r+1]) r++;
		if(i==r) continue;
		cc++;
		for(int j=i;j<=r;j++) {
			if(v1[j]%2==0) {
				co(v1[j]/2,N+cc);
			} else {
				co(N+cc,v1[j]/2);
			}
		}
	}
//	return 0;
	sv();

/*	memset(hd,0,sizeof(hd));k=0;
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
	memset(vi2,0,sizeof(vi2));

	sv();*/
	if(as<0) as=0;printf("%d",as);
}
