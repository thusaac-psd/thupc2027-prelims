#include <stdio.h>
#include <cassert>

int T,ok;
long long t1[5],t2[5],x1[5],y1[5],x2[5],y2[5];
void fl(int x) {
	long long aa=0,bb=0;
	for(int i=1;i<=3;i++) {
		if(x==i) aa-=x1[i],bb-=y1[i];
		else aa+=x1[i],bb+=y1[i];
	}
	x1[x]=aa;y1[x]=bb;
}
long long abss(long long v) {
	assert(v!=0);
	if(v<0) return -v;
	return v;
}
void chk() {
	if(x2[2]-x2[1]!=x1[2]-x1[1]) return;
	if(y2[2]-y2[1]!=y1[2]-y1[1]) return;
	if(x2[3]-x2[1]!=x1[3]-x1[1]) return;
	if(y2[3]-y2[1]!=y1[3]-y1[1]) return;
	long long a1=x1[2]-x1[1],a2=y1[2]-y1[1];
	long long a3=x1[3]-x1[1],a4=y1[3]-y1[1];
	long long m1=x2[1]-x1[1],m2=y2[1]-y1[1];
	if(m1%3) return;
	if(m2%3) return;
	m1/=3;m2/=3;
	if((1ll*m1*a2-1ll*m2*a1)%abss(1ll*a3*a2-1ll*a1*a4)!=0) return;
	if((1ll*m1*a4-1ll*m2*a3)%abss(1ll*a1*a4-1ll*a3*a2)!=0) return;
	ok=1;
//	long long yy=/;
//	long long xx=1ll*(m1*a4-1ll*m2*a3)/(1ll*a1*a4-1ll*a3*a2);
}
signed main(void) {
	scanf("%d",&T);
	while(T--) {
		ok=0;
		for(int i=1;i<=3;i++) {
			scanf("%lld %lld",&x1[i],&y1[i]);
			t1[i]=x1[i];t2[i]=y1[i];
		}
		for(int i=1;i<=3;i++) {
			scanf("%lld %lld",&x2[i],&y2[i]);
		}
		chk();
		fl(1);
		chk();
		fl(2);
		chk();
		fl(3);
		chk();
		fl(1);
		chk();
		fl(2);
		chk();
		for(int i=1;i<=3;i++) {
			x1[i]=t1[i];y1[i]=t2[i];
		}
		fl(1);
		fl(3);
		chk();
		fl(2);
		chk();
		fl(3);
		chk();
		fl(1);
		chk();
		fl(2);
		chk();
		fl(3);
		chk();
		for(int i=1;i<=3;i++) {
			x1[i]=t1[i];y1[i]=t2[i];
		}
		fl(1);fl(3);fl(2);fl(1);
		chk();
		fl(3);
		chk();
		fl(1);
		chk();
		fl(2);
		chk();
		fl(3);
		chk();
		fl(1);
		chk();
		if(ok) printf("Yes\n");else printf("No\n");
	}
}