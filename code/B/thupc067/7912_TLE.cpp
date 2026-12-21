#include <bits/stdc++.h>
#define LL long long
#define MOD 10000000000000061ll
std::vector<int> t[7500009];
int N,mi,le[15000009],le2[15000009],ct;char s[15000009];
int hd[20000009],to[30000009],nxt[30000009],k,d[20000009],cc;
void co(int u,int v) {
	to[++k]=v;nxt[k]=hd[u];hd[u]=k;
}
struct n_t{
	long long a;int id,c;
}tx[30000009];
inline bool cmp(n_t x,n_t y) {
	return x.a<y.a;
}
std::unordered_map<long long,int> vx;
int qv(long long a,int b) {
	auto it=vx.find(a);
	if(it==vx.end()) {
		vx[a]=++ct;
		le[ct]=b;
		return ct;
	}
	return (*it).second;
}
void sv() {
	memset(d,-0x3f,sizeof(d));d[1]=mi;t[mi].push_back(1);
	for(int i=mi;i>=0;i--) {
		for(int j=0;j<t[i].size();j++) {
			int x=t[i][j];if(d[x]!=i) continue;
			for(int k=hd[x];k;k=nxt[k]) {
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
	int q1=0;
	mi=15000000;
	for(int i=1;i<=N;i++) {
		scanf("%s",s+1);
	//	printf("%d\n",strlen(s+1));
		long long hsh=0;
		int le=strlen(s+1);
		for(int j=1;j<=le;j++) {
			hsh=(hsh*137ll+s[j]-'a'+17)%MOD;
		//	int ix=qv(hsh,j);
			tx[++q1]=(n_t){hsh,2*i,j};
		}
//		printf("%d\n",N);
		LL vv=1;
		mi=std::min(mi,le);
		hsh=0;
		for(int j=le;j>=1;j--) {
			hsh=(hsh+1ll*(s[j]-'a'+17)*vv)%MOD;
			vv=vv*137ll%MOD;
//			int ix=qv(hsh,le-j+1);
			tx[++q1]=(n_t){hsh,2*i+1,le-j+1};
		}
		//printf("%d\n",N);
	}
//	for(int i=1;i<=q1;i++) {}
	//printf("%d\n",q1);
	std::sort(tx+1,tx+q1+1,cmp);

//	return 0;
	int r;cc=0;
	for(int i=1;i<=q1;i=r+1) {
		r=i;
		while(r<q1&&tx[r].a==tx[r+1].a) r++;
		if(i==r) continue;
		cc++;le[cc]=tx[i].c;
//		printf("%d\n",cc);
		for(int j=i;j<=r;j++) {
			if(tx[j].id%2==0) {
				co(tx[j].id/2,N+cc);
			} else {
				co(N+cc,tx[j].id/2);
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
		while(r<q1&&tx[r].a==tx[r+1].a) r++;
		if(i==r) continue;
		cc++;
		for(int j=i;j<=r;j++) {
			if(tx[j].id%2==0) {
				co(N+cc,tx[j].id/2);
			} else {
				co(tx[j].id/2,N+cc);
			}
		}
	}
	sv();
	for(int i=1;i<=N;i++) as=std::min(as,d[i]);
	if(as<0) as=0;printf("%d",as);
}
