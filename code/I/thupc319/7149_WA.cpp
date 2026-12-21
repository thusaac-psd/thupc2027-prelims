#include<bits/stdc++.h>
using namespace std;
#define int long long
int T,g[4];
struct A{int x,y;}a[4],b[4];
double di(A x,A y){
	return sqrt(1.0*(x.x-y.x)*(x.x-y.x)+(x.y-y.y)*(x.y-y.y));
}
double xl(A x,A y,A p,A q){
	if(x.x==y.x){
		if(p.x!=q.x)return 0;
		if((x.y>y.y)^(p.y>q.y))return 0;
		return 1;
	}
	if(x.y==y.y){
		if(p.y!=q.y)return 0;
		if((x.x>y.x)^(p.x>q.x))return 0;
		return 1;
	}
	return (x.y-y.y)*(p.x-q.x)==(p.y-q.y)*(x.x-y.x);
}
bool pd(int p,int q,int r){
//	cout<<p<<' '<<q<<' '<<r<<'\n';
//	cout<<di(a[1],a[2])<<' '<<di(b[p],b[q])<<'\n';
//	cout<<a[1].x<<' '<<a[1].y<<'\n';
//	cout<<a[2].x<<' '<<a[2].y<<'\n';
//	cout<<b[p].x<<' '<<b[p].y<<'\n';
//	cout<<b[q].x<<' '<<b[q].y<<'\n';
	if(di(a[1],a[2])!=di(b[p],b[q]))return 0;
	if(di(a[1],a[3])!=di(b[p],b[r]))return 0;
	if(di(a[2],a[3])!=di(b[q],b[r]))return 0;
	if(!xl(a[1],a[2],b[p],b[q]))return 0;
	if(!xl(a[1],a[3],b[p],b[r]))return 0;
	if(!xl(a[2],a[3],b[q],b[r]))return 0;
	return 1;
}
bool ch(){
	for(int i=1;i<=3;i++)g[i]=i;
	do{
		if(!pd(g[1],g[2],g[3]))continue;
		cout<<g[1]<<' '<<g[2]<<' '<<g[3]<<'\n';
		int p=g[1],q=g[2],r=g[3],s1,s2;
//		cout<<a[1].x<<' '<<a[1].y<<'\n';
//		cout<<a[2].x<<' '<<a[2].y<<'\n';
//		cout<<a[3].x<<' '<<a[3].y<<'\n';
//		cout<<b[p].x<<' '<<b[p].y<<'\n';
//		cout<<b[q].x<<' '<<b[q].y<<'\n';
//		cout<<b[r].x<<' '<<b[r].y<<'\n';
		if(a[1].y==a[2].y){
			if(a[1].y==a[3].y){
				if((b[q].y-a[3].y)%(a[2].y-a[3].y))continue;
				s1=(b[q].y-a[3].y)/(a[2].y-a[3].y)-1;
			}else{
				if((b[p].y-a[3].y)%(a[1].y-a[3].y))continue;
				s1=(b[p].y-a[3].y)/(a[1].y-a[3].y)-1;
			}
		}else{
			if((b[p].y-a[2].y)%(a[1].y-a[2].y))continue;
			s1=(b[p].y-a[2].y)/(a[1].y-a[2].y)-1;
		}
//		cout<<"ok\n";
		if(a[1].x==a[2].x){
			if(a[1].x==a[3].x){
				if((b[q].x-a[3].x)%(a[2].x-a[3].x))continue;
				s2=(b[q].x-a[3].x)/(a[2].x-a[3].x)-1;
			}else{
				if((b[p].x-a[3].x)%(a[1].x-a[3].x))continue;
				s2=(b[p].x-a[3].x)/(a[1].x-a[3].x)-1;
			}
		}else{
			if((b[p].x-a[2].x)%(a[1].x-a[2].x))continue;
			s2=(b[p].x-a[2].x)/(a[1].x-a[2].x)-1;
		}
//		cout<<s1<<' '<<s2<<'\n';
		s1%=3,s2%=3,s1=(s1+3)%3,s2=(s2+3)%3;
		int k1=1,k2=2,k3=3;
		k1=(k1-s1+2)%3+1,k2=(k2-s1+2)%3+1,k3=(k3-s1+2)%3+1;
		k1=(k1+s2-1)%3+1,k2=(k2+s2-1)%3+1,k3=(k3+s2-1)%3+1;
//		cout<<k1<<' '<<k2<<' '<<k3<<'\n';
		if(k1==p&&k2==q&&k3==r)return 1;
	}while(next_permutation(g+1,g+4));
	return 0;
}
signed main(){
	ios::sync_with_stdio(0);
	cin>>T;
	while(T--){
		for(int i=1;i<=3;i++)cin>>a[i].x>>a[i].y;
		for(int i=1;i<=3;i++)cin>>b[i].x>>b[i].y;
		if(ch()){cout<<"Yes\n";continue;}
		a[2].x=a[1].x+a[3].x-a[2].x;
		a[2].y=a[1].y+a[3].y-a[2].y;
//		cout<<a[1].x<<' '<<a[1].y<<'\n';
//		cout<<a[2].x<<' '<<a[2].y<<'\n';
//		cout<<a[3].x<<' '<<a[3].y<<'\n';
		cout<<(ch()?"Yes\n":"No\n"); 
	} 
	return 0;
} 