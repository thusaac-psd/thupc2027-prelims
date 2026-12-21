#include <bits/stdc++.h>
#pragma GCC optimize("Ofast,no-stack-protector")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,tune=native")
#define LL long long
#define MOD 10000000000000061ll
std::vector<int> t[7500009];
int N,mi,le[15000009],ct;char s[15000009];
int hd[20000009],to[30000009],nxt[30000009],k,d[20000009],cc,q1;
int tx[30000009],v1[30000009],v2[30000009],c1;
long long v3[30000009];
inline bool cmp(int x,int y) {
	return v3[x]<v3[y];
}
inline void co(int u,int v) {
	to[++k]=v;v2[k]=hd[u];hd[u]=k;
}
int cq[262148];
void st() {
	long long BB=1;
	for(int i=1;i<=2;i++) {
		memset(cq,0,sizeof(cq));
		for(int k=1;k<=c1;k++) {
			cq[(v3[tx[k]]/BB)%262144+1]++;
		}
		for(int k=1;k<=262144;k++) {
			cq[k]+=cq[k-1];
		}
		for(int k=1;k<=c1;k++) {
			to[++cq[(v3[tx[k]]/BB)%262144]]=tx[k];
		}
		for(int k=1;k<=c1;k++) tx[k]=to[k];
		BB*=262144;
	}
}
void sv() {
	memset(d,-0x3f,sizeof(d));d[1]=mi;t[mi].push_back(1);
	for(int i=mi;i>=0;i--) {
		for(int j=0;j<t[i].size();j++) {
			int x=t[i][j];if(d[x]!=i) continue;
			for(int k=hd[x];k;k=v2[k]) {
				int y=to[k];
				int as=d[x];
				if(y>N) as=std::min(as,le[y-N]);
				if(d[y]<as) {
					d[y]=as;
					t[d[y]].push_back(y);
				}
			}
		}
		t[i].clear();t[i].shrink_to_fit();
	}	
}
signed main(void) {
	scanf("%d",&N);
	if(N==1) {
		printf("0");
		return 0;
	}
	q1=0;
	mi=15000000;
	for(int i=1;i<=N;i++) {
		scanf("%s",s+1);
	//	printf("%d\n",strlen(s+1));
		long long hsh=0;
		int le=strlen(s+1);
		for(int j=1;j<=le;j++) {
			hsh=(hsh*137ll+s[j]-'a'+17)%MOD;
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
			c1++;
			v1[c1]=2*i+1;v2[c1]=le-j+1;v3[c1]=hsh;
			tx[++q1]=c1;
		}
		//printf("%d\n",N);
	}
	st();
//	for(int i=1;i<=q1;i++) {}
	//printf("%d\n",q1);
//	std::sort(tx+1,tx+q1+1,cmp);
	//return 0;
//	return 0;
	int r;cc=0;
	for(int i=1;i<=q1;i=r+1) {
		r=i;
		while(r<q1&&v3[tx[r]]==v3[tx[r+1]]) r++;
		if(i==r) continue;
		cc++;le[cc]=v2[tx[i]];
	}
	cc=0;
	for(int i=1;i<=q1;i=r+1) {
		r=i;
		while(r<q1&&v3[tx[r]]==v3[tx[r+1]]) r++;
		if(i==r) continue;
		cc++;
		for(int j=i;j<=r;j++) {
			if(v1[tx[j]]%2==0) {
				co(v1[tx[j]]/2,N+cc);
			} else {
				co(N+cc,v1[tx[j]]/2);
			}
		}
	}
//	for(int i=1;i<=cc;i++) le[i]=le2[i];
	sv();
	int as=mi;
	for(int i=1;i<=N;i++) as=std::min(as,d[i]);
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

	sv();
	for(int i=1;i<=N;i++) as=std::min(as,d[i]);
	if(as<0) as=0;printf("%d",as);
}
