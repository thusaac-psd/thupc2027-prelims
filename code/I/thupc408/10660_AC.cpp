#include<bits/stdc++.h>
using namespace std;
long long mp[4][4];
bool calc(){
	long long k1,k2;
	//k1*mp[1][1]+k2*mp[1][2]=mp[1][3];
	//k1*mp[2][1]+k2*mp[2][2]=mp[2][3];
	long long p1=mp[1][3]*mp[2][2]-mp[2][3]*mp[1][2];
	long long p2=mp[1][1]*mp[2][3]-mp[2][1]*mp[1][3];
	long long q=mp[1][1]*mp[2][2]-mp[1][2]*mp[2][1];
	if(p1%q || p2%q)return 0;
	k1=p1/q;
	k2=p2/q;
//	cout<<p1<<' '<<p2<<'\n';
//	cout<<k1<<' '<<k2<<'\n';
	return (k1+2*k2+300000000000ll)%3==0;
}
void solve(){
	long long x1,y1,x2,y2,x3,y3;
	long long u1,v1,u2,v2,u3,v3;
	cin>>x1>>y1>>x2>>y2>>x3>>y3;
	cin>>u1>>v1>>u2>>v2>>u3>>v3;
	x1+=1000000000ll;
	y1+=1000000000ll;
	x2+=1000000000ll;
	y2+=1000000000ll;
	x3+=1000000000ll;
	y3+=1000000000ll;
	u1+=1000000000ll;
	v1+=1000000000ll;
	u2+=1000000000ll;
	v2+=1000000000ll;
	u3+=1000000000ll;
	v3+=1000000000ll;
	long long dx1=x1-x2,dy1=y1-y2;
	long long dx2=x1-x3,dy2=y1-y3;
	long long du1=u1-u2,dv1=v1-v2;
	long long du2=u1-u3,dv2=v1-v3;
//	cout<<"???\n";
//	cout<<dx1<<' '<<dy1<<'\n';
//	cout<<dx2<<' '<<dy2<<'\n';
//	cout<<du1<<' '<<dv1<<'\n';
//	cout<<du2<<' '<<dv2<<'\n';
//	cout<<"???\n";
	bool flag=0;
	if(dx1==du1 && dy1==dv1 && dx2==du2 && dy2==dv2)flag=1;
	if(dx1==-du2 && dy1==-dv2 && dx2==-du1 && dy2==-dv1)flag=1;
	if(dx1==du1 && dy1==dv1 && dx2==du1-du2 && dy2==dv1-dv2)flag=1;
	if(dx1==-du2 && dy1==-dv2 && dx2==du1-du2 && dy2==dv1-dv2)flag=1;
	if(dx1==du2-du1 && dy1==dv2-dv1 && dx2==-du1 && dy2==-dv1)flag=1;
	if(dx1==du2-du1 && dy1==dv2-dv1 && dx2==du2 && dy2==dv2)flag=1;
	/*
1
-1 -2 2 -1 7 2
-2 3 1 4 6 7
	*/
	//right?
	//cout<<flag<<'\n';
	if(flag){
		long long nx,ny;
		nx=x1-u1,ny=y1-v1;
//		//dx1,dy1,dx2,dy2?
//		cout<<dx1<<' '<<dy1<<' '
		mp[1][1]=dx1,mp[1][2]=dx2,mp[1][3]=nx;
		mp[2][1]=dy1,mp[2][2]=dy2,mp[2][3]=ny;
		flag&=calc();
		nx=x2-u2,ny=y2-v2;
		mp[1][1]=dx1,mp[1][2]=dx2,mp[1][3]=nx;
		mp[2][1]=dy1,mp[2][2]=dy2,mp[2][3]=ny;
		flag&=calc();
		nx=x3-u3,ny=y3-v3;
		mp[1][1]=dx1,mp[1][2]=dx2,mp[1][3]=nx;
		mp[2][1]=dy1,mp[2][2]=dy2,mp[2][3]=ny;
		flag&=calc();
	}
	if(!flag)cout<<"No\n";
	else cout<<"Yes\n";
	//the shape won't change?!
	//how to confirm?
	//above can 
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	long long _;
	cin>>_;
	while(_--)solve(); 
    return 0;
}