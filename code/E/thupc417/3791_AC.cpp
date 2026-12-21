#include<bits/stdc++.h>
#define int long long
using namespace std;
const int inf=0x3f3f3f3f;
int n,m;
struct sgt {
	struct node {
		int l,r;
		int s,add;
	}t[400010];
	void push_up(int p) {
		t[p].s=t[p<<1].s+t[p<<1|1].s;
	}
	void push_down(int p) {
		if(t[p].add) {
			t[p<<1].add+=t[p].add;
			t[p<<1|1].add+=t[p].add;
			t[p<<1].s+=t[p].add*(t[p<<1].r-t[p<<1].l+1);
			t[p<<1|1].s+=t[p].add*(t[p<<1|1].r-t[p<<1|1].l+1);
			t[p].add=0;
		}
	}
	void build(int p, int l, int r) {
		t[p].l=l; t[p].r=r;
		if(l==r) {
			t[p].s=0;
			return;
		}
		int mid=(l+r)>>1;
		build(p<<1,l,mid);
		build(p<<1|1,mid+1,r);
		push_up(p);
		return;
	}
	void update(int p, int x, int y, int z) {
		if(x<=t[p].l&&t[p].r<=y) {
			t[p].s+=z*(t[p].r-t[p].l+1);
			t[p].add+=z;
			return;
		}
		push_down(p);
		int mid=(t[p].l+t[p].r)>>1;
		if(x<=mid) update(p<<1,x,y,z);
		if(mid<y) update(p<<1|1,x,y,z);
		push_up(p);
		return;
	}
	int query(int p, int x, int y) {
		if(x<=t[p].l&&t[p].r<=y) {
			return t[p].s;
		}
		push_down(p);
		int mid=(t[p].l+t[p].r)>>1;
		int sum=0;
		if(x<=mid) sum+=query(p<<1,x,y);
		if(mid<y) sum+=query(p<<1|1,x,y);
		return sum;
	}
}t;
struct query{
	int l, r;
}q[100010];
char s[100010];
signed main() {
	scanf("%lld",&n);
	if(n%2==0) {
		m=n/2;
		for(int i=1;i<=m;i++) {
			q[i].l=i, q[i].r=m+i-1;
		}
	}
	else {
		m=(n+1)/2;
		for(int i=1;i<=m;i++) {
			q[i].l=i, q[i].r=m+i-1; 
		}
	}
	printf("%lld\n", m);
	for(int i=1;i<=m;i++) printf("%lld %lld\n", q[i].l, q[i].r);
	fflush(stdout);
	scanf("%s", s+1);
	t.build(1, 1, n);
	int sum=0;
	for(int i=1;i<=m;i++) {
		if(s[i]=='1') {
			t.update(1, q[i].l, q[i].r, 1);
			sum++;
		}
		else {
			t.update(1, q[i].l, q[i].r, -inf);
		}
	}
	for(int i=1;i<=n;i++) {
		if(t.query(1, i, i) == sum) {
			printf("%lld\n", i);
			break;
		}
	}
	fflush(stdout);
	return 0;
}