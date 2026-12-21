#include <bits/stdc++.h>
using namespace std;
#define int __int128
#define ll long long
const int Inf=1e18;
bool check(int xp1,int xp2,int xp3,int yp1,int yp2,int yp3,int xq1,int xq2,int xq3,int yq1,int yq2,int yq3){
	xp2-=xp1,xp3-=xp1,xq1-=xp1,xq2-=xp1,xq3-=xp1;
	yp2-=yp1,yp3-=yp1,yq1-=yp1,yq2-=yp1,yq3-=yp1;
	int D=xp2*yp3-xp3*yp2;
	if(D==0){
		if(xp2*yq1==yp2*xq1&&xp3*yq1==yp3*xq1) return 0;
		if(xq1%(__gcd(xp2,xp3))!=0) return 0;
		return 1;
	}
	int a,b,upa=xq1*yp3-xp3*yq1,upb=xp2*yq1-xq1*yp2;
	if(upa%D!=0||upb%D!=0){
//		cout<<"No4\n";
		return 0;
	}
	a=upa/D,b=upb/D;//cout<<a<<" "<<b<<"\n";
	if(a>b) return (a-b)%3==0;
	return (b-a)%3==0;
//	int dn=xp2*yp3-xp3*yp2,up=xp2*yq1-xq1*yp2;
//	if(dn==0){
//		if(xq1%xp2==0) a=xq1/xp2;
//		if(a*yp2==yq1) return 1;
//		cout<<"No5/n";
//		return 0;
//	}else if(up%dn!=0){
//		cout<<"No2\n";
//		return 0;
//	}
//	int b=up/dn,a,rt=xp2*yq1-b*xp2*yp3,dnl=xp2*yp2;
//	cout<<b<<" ";
//	if(dnl==0){
//		if(rt==0){
//			if(b*xp1*)
//		}
//		else{
//			cout<<"No6\n";
//			return 0;
//		}
//	}else if(rt%dnl!=0){
//		cout<<"No3\n";
//		return 0;
//	}
//	a=rt/dnl;
//	if(abs(a-b)%3==0) return 1;
//	cout<<"No4\n";
//	return 0;
}
ll xp1,xp2,xp3,yp1,yp2,yp3,xq1,xq2,xq3,yq1,yq2,yq3;
signed main(){
	ll t;
	cin>>t;
	while(t--){
		cin>>xp1>>yp1>>xp2>>yp2>>xp3>>yp3>>xq1>>yq1>>xq2>>yq2>>xq3>>yq3;
//		cout<<xp1<<yp1<<xp2<<yp2<<xp3<<yp3<<xq1<<yq1<<xq2<<yq2<<xq3<<yq3<<"\n";
		if(!check(xp1,xp2,xp3,yp1,yp2,yp3,xq1,xq2,xq3,yq1,yq2,yq3)) cout<<"No\n";
		else if(!check(xp2,xp3,xp1,yp2,yp3,yp1,xq2,xq3,xq1,yq2,yq3,yq1)) cout<<"No\n";
		else if(!check(xp3,xp1,xp2,yp3,yp1,yp2,xq3,xq1,xq2,yq3,yq1,yq2)) cout<<"No\n";
		else cout<<"Yes\n";
	}
	return 0;
}
/*
10
0 0 4 1 1 3
-5 -4 -1 -3 -4 -1
0 0 1 3 4 1
0 0 3 -2 -1 -3
0 0 4 1 1 3
3 -2 0 0 -1 -3
*/