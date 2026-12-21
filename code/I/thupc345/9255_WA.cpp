#include<bits/stdc++.h>
#define ll long long 
using namespace std;
namespace _HLyzh_{
	ll px[5],py[5],qx[5],qy[5];
	ll rx[5],ry[5];
	bool pd(ll xx,ll yx,ll zx,ll xy,ll yy,ll zy)
	{
		ll xxx=qx[1]-xx;
		ll xxy=qy[1]-xy;
		ll yxx=qx[2]-yx;
		ll yxy=qy[2]-yy;
		ll zxx=qx[3]-zx;
		ll zxy=qy[3]-zy;
		if (xxx==yxx && yxx==zxx && xxy==yxy && yxy==zxy)return true;
		return false;
	}
	void dfs(ll dep,ll xx,ll yx,ll zx,ll xy,ll yy,ll zy,ll last)
	{
		if (dep==10)return ;
		if (pd(xx,yx,zx,xy,yy,zy))
		{
			rx[1]=xx;
			rx[2]=yx;
			rx[3]=zx;
			ry[1]=xy;
			ry[2]=yy;
			ry[3]=zy;
			return ;
		}
		ll xxx=yx+zx-xx;
		ll xxy=yy+zy-xy;
		ll yxx=xx+zx-yx;
		ll yxy=xy+zy-yy;
		ll zxx=xx+yx-zx;
		ll zxy=xy+yy-zy;
		if (last!=1)dfs(dep+1,xxx,yx,zx,xxy,yy,zy,1);
		if (last!=2)dfs(dep+1,xx,yxx,zx,xy,yxy,zy,2);
		if (last!=3)dfs(dep+1,xx,yx,zxx,xy,yy,zxy,3);
		return ;
	}
	int main(){
		int t;
		scanf("%d",&t);
		while (t--)
		{
			rx[1]=rx[2]=rx[3]=ry[1]=ry[2]=ry[3]=-1;
			for (int i=1;i<=3;i++)scanf("%lld%lld",&px[i],&py[i]);
			for (int i=1;i<=3;i++)scanf("%lld%lld",&qx[i],&qy[i]);
			dfs(0,px[1],px[2],px[3],py[1],py[2],py[3],0);
			if (rx[1]==-1)printf("No\n");
			else
			{
				qx[1]-=rx[1];
				qx[2]-=rx[2];
				qx[3]-=rx[3];
				qy[1]-=ry[1];
				qy[2]-=ry[2];
				qy[3]-=ry[3];
				ll modxx=abs(rx[2]+rx[3]-rx[1]-rx[1]);
				ll modxy=abs(ry[2]+ry[3]-ry[1]-ry[1]);
				ll modyx=abs(rx[1]+rx[3]-rx[2]-rx[2]);
				ll modyy=abs(ry[1]+ry[3]-ry[2]-ry[2]);
				ll modzx=abs(rx[1]+rx[2]-rx[3]-rx[3]);
				ll modzy=abs(ry[1]+ry[2]-ry[3]-ry[3]);
				if (qx[1]==0 && qy[1]!=0 || 
					qx[1]!=0 && qy[1]==0 || 
					qx[2]==0 && qy[2]!=0 || 
					qx[2]!=0 && qy[2]==0 || 
					qx[3]==0 && qy[3]!=0 || 
					qx[3]!=0 && qy[3]==0)
				{
					printf("No\n");
				}
				else if ((modxx==0 || qx[1]%modxx==0) && 
						 (modxy==0 || qy[1]%modxy==0) || 
						 (modyx==0 || qx[2]%modyx==0) && 
						 (modyy==0 || qy[2]%modyy==0) || 
						 (modzx==0 || qx[3]%modzx==0) && 
						 (modzy==0 || qy[3]%modzy==0))
				{
					printf("Yes\n");
				}
				else
				{
					printf("No\n");
				}
			}
		}
		return 0;
	}
};
int main(){
	return _HLyzh_::main();
}