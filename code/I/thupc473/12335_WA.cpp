#include<iostream>
#include<algorithm>
using namespace std;
typedef long long ll;

int t;
ll x[4],y[4],u[4],v[4];
int ia[4],ib[4],pr[4];
int d[4][4]={{0,0,0,0},{0,1,2,3},{0,2,3,1},{0,3,1,2}};
bool f;

struct eg{
	ll u,v,w,p,q;
}a[4],b[4];

bool cmp1(eg a,eg b){
	return a.w<b.w;
}

bool cmp2(eg a,eg b){
	return a.q*b.p<b.q*a.p;
}

void sv(){
	for(int i=1;i<=3;i++){
		ll px=x[i],qx=x[i%3+1],py=y[i],qy=y[i%3+1];
		a[i].w=(px-qx)*(px-qx)+(py-qy)*(py-qy);
		if(px<qx||px==qx&&py<qy)a[i].u=i,a[i].v=i%3+1;
		else a[i].u=i%3+1,a[i].v=i;
		a[i].p=x[a[i].v]-x[a[i].u],a[i].q=y[a[i].v]-y[a[i].u];
		px=u[i],qx=u[i%3+1],py=v[i],qy=v[i%3+1];
		b[i].w=(px-qx)*(px-qx)+(py-qy)*(py-qy);
		if(px<qx||px==qx&&py<qy)b[i].u=i,b[i].v=i%3+1;
		else b[i].u=i%3+1,b[i].v=i;	
		b[i].p=u[b[i].v]-u[b[i].u],b[i].q=v[b[i].v]-v[b[i].u];		
//			cout<<a[i].w<<','<<b[i].w<<'\n';
	}
	sort(a+1,a+4,cmp1);
	sort(b+1,b+4,cmp1);
	for(int i=1;i<=3;i++)if(a[i].w!=b[i].w)f=1;
	sort(a+1,a+4,cmp2);
	sort(b+1,b+4,cmp2);
	for(int i=1;i<=3;i++)if(a[i].p*b[i].q!=b[i].p*a[i].q)f=1;
	for(int i=1;i<=3;i++){
		if(a[i].u==a[i%3+1].u||a[i].u==a[i%3+1].v)ia[i]=a[i].u;
		else ia[i]=a[i].v;
		if(b[i].u==b[i%3+1].u||b[i].u==b[i%3+1].v)ib[i]=b[i].u;
		else ib[i]=b[i].v;
//			cout<<a[i].p<<','<<a[i].q<<','<<a[i].u<<','<<a[i].v<<','<<ia[i]<<'\n';
//			cout<<b[i].p<<','<<b[i].q<<','<<b[i].u<<','<<b[i].v<<','<<ib[i]<<'\n';
	}
	for(int i=1;i<=3;i++){
		ll px=x[ia[i]],qx=x[ia[i%3+1]],py=y[ia[i]],qy=y[ia[i%3+1]];
		a[i].w=(px-qx)*(px-qx)+(py-qy)*(py-qy);
		a[i].p=qx-px,a[i].q=qy-py;
		px=u[i],qx=u[i%3+1],py=v[i],qy=v[i%3+1];
		px=u[ib[i]],qx=u[ib[i%3+1]],py=v[ib[i]],qy=v[ib[i%3+1]];
		b[i].w=(px-qx)*(px-qx)+(py-qy)*(py-qy);
		b[i].p=qx-px,b[i].q=qy-py;
	}
}

bool chk(int i1,int i2){
	bool f=0;
	ll px=x[ia[1]]-u[ib[1]],py=y[ia[1]]-v[ib[1]];
	ll x1=a[i1].p,x2=a[i2].p,y1=a[i1].q,y2=a[i2].q;
	ll pa=y1*x2-x1*y2,qa=x2*py-y2*px;
	ll pb=-pa,qb=x1*py-y1*px;
	if(qa%pa||qb%pb)f=1;
	qa/=pa,qb/=pb;
	if(x1*px<0&&y1*py<0||y1*py>0&&x1*px>=0)qa=-qa;
	if(x2*px<0&&y2&py<0||y2*py>0&&x2*px>=0)qb=-qb;
//	cout<<x1<<','<<y1<<','<<x2<<','<<y2<<','<<px<<','<<py<<','<<qa<<','<<qb<<'\n';
	qa=((qa+qb)%3+3)%3+1;
	for(int i=1;i<=3;i++)if(ib[i]!=ia[d[qa][i]])f=1;
	return f;
}

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>t;
	while(t--){
		f=0;
		for(int i=1;i<=3;i++)cin>>x[i]>>y[i];
		for(int i=1;i<=3;i++)cin>>u[i]>>v[i];
		f=0;
		sv();
		int c=0,c0=0;
		for(int i=1;i<=3;i++){
			ll px=x[ia[i]]-u[ib[i]],py=y[ia[i]]-v[ib[i]];
			c0+=(!px&&!py);
			pr[i]=0;
			bool fd=0;
			for(int j=1;j<=3;j++)if(px*a[j].q==py*a[j].p)fd=1,pr[i]=j;
			if(fd)c++;
		}
//		cout<<c0<<','<<c<<"!\n";
		if(c==3&&c0==3){
			bool ff=1;
			for(int i=1;i<=3;i++)ff&=(x[i]==u[i]&&y[i]==v[i]);
			if(ff){
				cout<<"Yes\n";
				continue;
			}
			f=1;
		}
		bool tp=(x[ia[2]]<x[ia[3]]||x[ia[2]]==x[ia[3]]&&y[ia[2]]<y[ia[3]])==(u[ib[2]]<u[ib[3]]||u[ib[2]]==u[ib[3]]&&v[ib[2]]<v[ib[3]]);
		if(!f){
			if(!tp)x[1]=x[2]+x[3]-x[1],y[1]=y[2]+y[3]-y[1],sv();
			int c=0,c0=0;
			for(int i=1;i<=3;i++){
				ll px=x[ia[i]]-u[ib[i]],py=y[ia[i]]-v[ib[i]];
				c0+=(!px&&!py);
				pr[i]=0;
				bool fd=0;
				for(int j=1;j<=3;j++)if(px*a[j].q==py*a[j].p)fd=1,pr[i]=j;
				if(fd)c++;
			}
		//		cout<<c0<<','<<c<<"!\n";
			if(c==3&&c0==3){
				bool ff=1;
				for(int i=1;i<=3;i++)ff&=(x[i]==u[i]&&y[i]==v[i]);
				if(ff){
					cout<<"Yes\n";
					continue;
				}
				f=1;
			}
//			cout<<f<<"!\n";
			//tp1
			f|=chk(1,2)&chk(2,3)&chk(1,3);
		}
		if(f)cout<<"No\n";
		else cout<<"Yes\n";
	}
	return 0;
}