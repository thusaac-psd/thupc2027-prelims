#include <bits/stdc++.h>
#define LL long long
#define MOD 10000000000000061ll
std::vector<int> t2[15000009],t1[15000009],t[15000009];
int N,le[15000009],ct;char s[15000009];
int hd[20000009],to[30000009],nxt[30000009],k,d[20000009];
void co(int u,int v) {
	to[++k]=v;nxt[k]=hd[u];hd[u]=k;
}
std::unordered_map<long long,int> vx;
int qv(long long a,int b) {
	if(vx[a]==0) {
		vx[a]=++ct;le[ct]=b;
	}
	return vx[a];
}
signed main(void) {
	scanf("%d",&N);
	int ma=0;
	for(int i=1;i<=N;i++) {
		scanf("%s",s+1);
		long long hsh=0;
		for(int j=1;s[j];j++) {
			hsh=(hsh*137ll+s[j]-'a'+17)%MOD;
			int ix=qv(hsh,j);
			t1[ix].push_back(i);
		}
		int le=strlen(s+1);
		LL vv=1;
		ma=std::max(ma,le);
		hsh=0;
		for(int j=le;j>=1;j--) {
			hsh=(hsh+1ll*(s[j]-'a'+17)*vv)%MOD;
			vv=vv*137ll%MOD;
			int ix=qv(hsh,le-j+1);
			t2[ix].push_back(i);
		}
	}

	for(int i=1;i<=ct;i++) {
		for(int j=0;j<t1[i].size();j++) {
			co(t1[i][j],i+N);
		}
		for(int j=0;j<t2[i].size();j++) {
			co(i+N,t2[i][j]);
		}
	}
	memset(d,-0x3f,sizeof(d));d[1]=ma;t[ma].push_back(1);
	for(int i=ma;i>=0;i--) {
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
		t[i].clear();
	}
	int as=ma;
	for(int i=1;i<=N;i++) as=std::min(as,d[i]);
	memset(hd,0,sizeof(hd));k=0;
	for(int i=1;i<=ct;i++) {
		for(int j=0;j<t1[i].size();j++) {
			co(t1[i][j],i+N);
		}
		for(int j=0;j<t2[i].size();j++) {
			co(i+N,t2[i][j]);
		}
	}
	memset(d,-0x3f,sizeof(d));d[1]=ma;t[ma].push_back(1);
	for(int i=ma;i>=0;i--) {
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
		t[i].clear();
	}
	if(as<0) as=0;printf("%d",as);
}
