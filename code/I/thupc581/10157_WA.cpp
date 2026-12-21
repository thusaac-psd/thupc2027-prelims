#include<bits/stdc++.h>
using namespace std;
#define int long long
int x[6],y[6];
int p[6],tx[6],ty[6];
int zx[6],zy[6];
pair<int,int>z1,z2;
bool cong()
{
	for(int i=0;i<3;i++) p[i]=i+3;
	bool flag=1;
	int cx=tx[p[0]]-tx[0],cy=ty[p[0]]-ty[0];
	for(int i=1;i<3;i++) flag&=(tx[p[i]]-tx[i]==cx&&ty[p[i]]-ty[i]==cy);
	return flag;
}
void op(int id)
{
	if(id==0)
	{
		tx[0]=tx[1]+tx[2]-tx[0];
		ty[0]=ty[1]+ty[2]-ty[0];
	}
	else if(id==1)
	{
		tx[1]=tx[0]+tx[2]-tx[1];
		ty[1]=ty[0]+ty[2]-ty[1];
	}
	else if(id==2)
	{
		tx[2]=tx[0]+tx[1]-tx[2];
		ty[2]=ty[0]+ty[1]-ty[2];
	}
}
int mgcd(int x,int y)
{
	if(x<0) x=-x;
	if(y<0) y=-y;
	return (y==0?x:mgcd(y,x%y));
}
bool hassol(int a1,int b1,int c1,int a2,int b2,int c2)
{
	int D=a1*b2-a2*b1;
	int D1=c1*b2-c2*b1;
	int D2=a1*c2-a2*c1;
	if(D!=0) return (D1%D==0&&D2%D==0);
	if(D1!=0||D2!=0) return 0;
	return c1%mgcd(a1,b1)==0; 
}
void jd()
{
//	cerr<<"found\n"; 
	//tx[0],ty[0] tx[1],ty[1], tx[p[0]],tx[p[1]]
	for(int i=0;i<3;i++) zx[i]=tx[i],zy[i]=ty[i];
	op(2),op(1),op(0),op(1);
	z1={tx[0]-zx[0],ty[0]-zy[0]};
	for(int i=0;i<3;i++) tx[i]=zx[i],ty[i]=zy[i];
	op(1),op(2),op(0),op(2);
	z2={tx[0]-zx[0],ty[0]-zy[0]};
//	cerr<<z1.first<<" "<<z1.second<<"\n";
//	cerr<<z2.first<<" "<<z2.second<<"\n";
//	for(int i=0;i<3;i++) cerr<<p[i]<<" ";
//	cerr<<"\n";
//	cerr<<tx[p[0]]-zx[0]<<" "<<ty[p[0]]-zy[0]<<"\n";
	bool flag=0;
	flag|=hassol(z1.first,z2.first,tx[p[0]]-zx[0],z1.second,z2.second,ty[p[0]]-zy[0]);
	z1.first=-z1.first;
	flag|=hassol(z1.first,z2.first,tx[p[0]]-zx[0],z1.second,z2.second,ty[p[0]]-zy[0]);
	z1.first=-z1.first,z2.first=-z2.first;
	flag|=hassol(z1.first,z2.first,tx[p[0]]-zx[0],z1.second,z2.second,ty[p[0]]-zy[0]);
	z1.first=-z1.first;
	flag|=hassol(z1.first,z2.first,tx[p[0]]-zx[0],z1.second,z2.second,ty[p[0]]-zy[0]);
	if(flag) cout<<"Yes\n";
	else cout<<"No\n";
}
void solve()
{
	cin>>x[0]>>y[0]>>x[1]>>y[1]>>x[2]>>y[2];
	cin>>x[3]>>y[3]>>x[4]>>y[4]>>x[5]>>y[5];
	for(int i=0;i<6;i++) tx[i]=x[i],ty[i]=y[i];
	if(cong())
	{
		jd();
		return;
	}
	op(2);
	if(cong())
	{
		jd();
		return;
	}
	for(int i=0;i<6;i++) tx[i]=x[i],ty[i]=y[i];
	op(2),op(0);
	if(cong())
	{
		jd();
		return;
	}
	for(int i=0;i<6;i++) tx[i]=x[i],ty[i]=y[i];
	op(2),op(0),op(1);
	if(cong())
	{
		jd();
		return;
	}
	for(int i=0;i<6;i++) tx[i]=x[i],ty[i]=y[i];
	op(2),op(0),op(1),op(2);
	if(cong())
	{
		jd();
		return;
	}
	for(int i=0;i<6;i++) tx[i]=x[i],ty[i]=y[i];
	op(2),op(0),op(1),op(2),op(0);
	if(cong())
	{
		jd();
		return;
	}
	cout<<"No\n";
}
signed main()
{
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int t;cin>>t;
	while(t--) solve();
	return 0;	
}
/*

*/