#include<bits/stdc++.h>
using namespace std;
long long T,ax1,ay1,ax2,ay2,ax3,ay3;
struct node {
	long long qx1,qy1,qx2,qy2,qx3,qy3;
} k[10];
long long kx,ky;
long long exgcd(long long a,long long b) {
	if(b==0) {
		kx=1;
		ky=0;
		return a;
	}
	long long d=exgcd(b,a%b);
	long long t=kx;
	kx=ky;
	ky=t-a/b*ky;
	return d;
	//复制自https://www.luogu.com.cn/article/4vzo8dr6
}
int main() {
	ios::sync_with_stdio(false);
	cin.tie(0);
	cin>>T;
	while(T--) {
		cin>>k[1].qx1>>k[1].qy1>>k[1].qx2>>k[1].qy2>>k[1].qx3>>k[1].qy3;
		cin>>ax1>>ay1>>ax2>>ay2>>ax3>>ay3;
		k[2]=k[3]=k[4]=k[5]=k[6]=k[1];
		
		k[2].qx1=k[1].qx2+k[1].qx3-k[1].qx1;
		k[2].qy1=k[1].qy2+k[1].qy3-k[1].qy1;
		
		k[3].qx2=k[1].qx1+k[1].qx3-k[1].qx2;
		k[3].qy2=k[1].qy1+k[1].qy3-k[1].qy2;
		
		k[4].qx3=k[1].qx2+k[1].qx1-k[1].qx3;
		k[4].qy3=k[1].qy2+k[1].qy1-k[1].qy3;
		
		k[5].qx2=k[1].qx1+k[1].qx3-k[1].qx2;
		k[5].qy2=k[1].qy1+k[1].qy3-k[1].qy2;
		k[5].qx1=k[5].qx2+k[1].qx3-k[1].qx1;
		k[5].qy1=k[5].qy2+k[1].qy3-k[1].qy1;
		
		k[6].qx1=k[1].qx2+k[1].qx3-k[1].qx1;
		k[6].qy1=k[1].qy2+k[1].qy3-k[1].qy1;
		k[6].qx2=k[6].qx1+k[1].qx3-k[1].qx2;
		k[6].qy2=k[6].qy1+k[1].qy3-k[1].qy2;
		bool cmp=true;
		for(int i=1; i<=6; ++i) {
			long long tx1,tx2,tx3,ty1,ty2,ty3;
			tx1=ax1-k[i].qx1;
			tx2=ax2-k[i].qx2;
			tx3=ax3-k[i].qx3;
			ty1=ay1-k[i].qy1;
			ty2=ay2-k[i].qy2;
			ty3=ay3-k[i].qy3;
			if(tx1==tx2 && tx2==tx3 && ty1==ty2 && ty2==ty3) {
				long long fx1=-k[i].qx2+k[i].qx1*2-k[i].qx3;
				long long fx2=-k[i].qx3+k[i].qx2*2-k[i].qx1;
				long long fy1=-k[i].qy2+k[i].qy1*2-k[i].qy3;
				long long fy2=-k[i].qy3+k[i].qy2*2-k[i].qy1;
				long long d1=exgcd(fx1,fx2);
				if(tx1%d1!=0) {
					continue;
				}
				kx*=tx1/d1;
				ky*=tx1/d1;
				long long gx1=kx,gy1=ky,ga1=fx2/d1,gb1=fx1/d1;
				if(fy1*ga1-fy2*gb1==0 || (ty1-fy1*gx1-fy2*gy1)%(fy1*ga1-fy2*gb1)!=0){
					continue;
				}
				printf("Yes\n");
				cmp=false;
				break;
			}
		}
		if(cmp) {
			printf("No\n");
		}
	}
	return 0;
}