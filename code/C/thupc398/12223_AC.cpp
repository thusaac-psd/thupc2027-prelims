#include<bits/stdc++.h>
using namespace std;
namespace MySpace{
    #define lowbit(x) (x&(-x))
    #define sqrt sqrtl
    #define whileu(p) while (p--)
    #define forl(a,b,c) for (auto a=b;a<=c;a=a+1)
    inline void read() {}
    template <typename T, typename... R>
    inline void read(T &x,R &... oth){
        x=0;T f=1;
        char c=getchar();
        while(c<'0' || c>'9') {
            if(c=='-') f=-1;
            c=getchar();
        }
        while(c>='0' && c<='9') x=(x<<1)+(x<<3)+(c&15),c=getchar();
        x*=f;
        read(oth...);
        return;
    }
    template<typename T>
    T qpow(T a,T n,T p){
        T res=1;a%=p;
        while (n){
            if (n&1) res=1ll*res*a%p;
            a=1ll*a*a%p;
            n>>=1;
        }
        return res;
    }
    template<typename T>
    T gcd(T a,T b){return (b>0?gcd(b,a%b):a);}
    template<typename T>
    T exgcd(T a,T b,T& x,T& y){
        if (b<=0ll){
            x=1ll,y=0ll;
            return a;
        }
        T d=exgcd(b,a%b,y,x);
        y-=(a/b)*x;
        return d;
    }
}
using namespace MySpace;
#define int long long
using pii=pair<int,int>;
const int maxn=1e5+5;
const int INF=2e18;
int n,Q;
int cp[maxn],tp[maxn];
bool inI[maxn];
int mn[maxn<<2],tag[maxn<<2];
set<pii> sI[maxn],sU[maxn];
pii mnI[maxn<<2],mxU[maxn<<2];
void build1(int rt,int l,int r){
	tag[rt]=0;
	if (l==r){
		mn[rt]=n-1-l;
		return;
	}
	int mid=(l+r)>>1;
	build1(rt<<1,l,mid);
	build1(rt<<1|1,mid+1,r);
	mn[rt]=min(mn[rt<<1],mn[rt<<1|1]);
	return;
}
void pushdown(int rt){
	if (tag[rt]){
		int v=tag[rt];
		mn[rt<<1]+=v;tag[rt<<1]+=v;
		mn[rt<<1|1]+=v;tag[rt<<1|1]+=v;
		tag[rt]=0;
	}
	return;
}
void add1(int rt,int l,int r,int ql,int qr,int v){
	if (ql<=l && r<=qr){
		mn[rt]+=v;
		tag[rt]+=v;
		return;
	}
	pushdown(rt);
	int mid=(l+r)>>1;
	if (ql<=mid) add1(rt<<1,l,mid,ql,qr,v);
	if (qr>mid) add1(rt<<1|1,mid+1,r,ql,qr,v);
	mn[rt]=min(mn[rt<<1],mn[rt<<1|1]);
	return;
}
int find_r0(int rt,int l,int r,int ql,int qr){
	if (mn[rt]>0) return -1;
	if (l==r) return l;
	pushdown(rt);
	int mid=(l+r)>>1;
	if (qr>mid){
		int res=find_r0(rt<<1|1,mid+1,r,ql,qr);
		if (res!=-1) return res;
	}
	if (ql<=mid) return find_r0(rt<<1,l,mid,ql,qr);
	return -1;
}
int find_l0(int rt,int l,int r){
	if (mn[rt]>0) return n;
	if (l==r) return l;
	pushdown(rt);
	int mid=(l+r)>>1;
	if (mn[rt<<1]==0) return find_l0(rt<<1,l,mid);
	return find_l0(rt<<1|1,mid+1,r);
}
void build2(int rt,int l,int r){
	mnI[rt]={INF+1,0};
	mxU[rt]={-1,0};
	if (l==r) return;
	int mid=(l+r)>>1;
	build2(rt<<1,l,mid);
	build2(rt<<1|1,mid+1,r);
	return;
}
void updI(int rt,int l,int r,int pos){
	if (l==r){
		mnI[rt]=(sI[pos].empty()?pii{INF+1,0}:*sI[pos].begin());
		return;
	}
	int mid=(l+r)>>1;
	if (pos<=mid) updI(rt<<1,l,mid,pos);
	else updI(rt<<1|1,mid+1,r,pos);
	mnI[rt]=min(mnI[rt<<1],mnI[rt<<1|1]);
	return;
}
pii qryI(int rt,int l,int r,int ql,int qr){
	if (ql<=l && r<=qr) return mnI[rt];
	int mid=(l+r)>>1;
	pii res={INF+1,0};
	if (ql<=mid) res=min(res,qryI(rt<<1,l,mid,ql,qr));
	if (qr>mid) res=min(res,qryI(rt<<1|1,mid+1,r,ql,qr));
	return res;
}
void updU(int rt,int l,int r,int pos){
	if (l==r){
		mxU[rt]=(sU[pos].empty()?pii{-1,0}:*sU[pos].rbegin());
		return;
	}
	int mid=(l+r)>>1;
	if (pos<=mid) updU(rt<<1,l,mid,pos);
	else updU(rt<<1|1,mid+1,r,pos);
	mxU[rt]=max(mxU[rt<<1],mxU[rt<<1|1]);
	return;
}
pii qryU(int rt,int l,int r,int ql,int qr){
	if (ql<=l && r<=qr) return mxU[rt];
	int mid=(l+r)>>1;
	pii res={-1,0};
	if (ql<=mid) res=max(res,qryU(rt<<1,l,mid,ql,qr));
	if (qr>mid) res=max(res,qryU(rt<<1|1,mid+1,r,ql,qr));
	return res;
}
void ins_I(int id){
	inI[id]=1;
	sI[cp[id]].insert({tp[id],id});
	updI(1,0,n,cp[id]);
	if (cp[id]>0) add1(1,0,n-1,0,cp[id]-1,-1);
	return;
}
void rem_I(int id){
	inI[id]=0;
	sI[cp[id]].erase({tp[id],id});
	updI(1,0,n,cp[id]);
	if (cp[id]>0) add1(1,0,n-1,0,cp[id]-1,1);
	return;
}
void ins_U(int id){
	inI[id]=0;
	sU[cp[id]].insert({tp[id],id});
	updU(1,0,n,cp[id]);
	return;
}
void rem_U(int id){
	sU[cp[id]].erase({tp[id],id});
	updU(1,0,n,cp[id]);
	return;
}
void add_dog(int id,int c,int t){
	cp[id]=min(c,n);
	tp[id]=(t==-1?INF:t);
	int p=(cp[id]==0?-1:find_r0(1,0,n-1,0,cp[id]-1));
	if (p==-1){
		ins_I(id);
		return;
	}
	pii y=(p+1<=n?qryI(1,0,n,p+1,n):pii{INF+1,0});
	if (y.second && tp[id]>y.first){
		rem_I(y.second);
		ins_U(y.second);
		ins_I(id);
	}
	else ins_U(id);
	return;
}
void del_dog(int id){
	if (!inI[id]){
		rem_U(id);
		return;
	}
	rem_I(id);
	int q=find_l0(1,0,n-1);
	pii y=qryU(1,0,n,0,q);
	if (y.second){
		rem_U(y.second);
		ins_I(y.second);
	}
	return;
}
void print_ans(){
	int mx=mxU[1].first;
	if (mx==-1) printf("0\n");
	else if (mx==INF) printf("-1\n");
	else printf("%lld\n",mx);
	return;
}
signed main(){
	read(n,Q);
	build1(1,0,n-1);
	build2(1,0,n);
	for (int i=1;i<=n;i++){
		int c,t;
		read(c,t);
		add_dog(i,c,t);
	}
	print_ans();
	while(Q--){
		int id,c,t;
		read(id,c,t);
		del_dog(id);
		add_dog(id,c,t);
		print_ans();
	}
	return 0;
}