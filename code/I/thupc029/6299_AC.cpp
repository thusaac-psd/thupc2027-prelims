#include<bits/stdc++.h>
using namespace std;
__int128 a[3][3];
__int128 hls()
{
	__int128 ans=0;
	ans+=(__int128)a[0][0]*a[1][1]*a[2][2];
	ans-=(__int128)a[0][0]*a[1][2]*a[2][1];
	ans+=(__int128)a[0][1]*a[1][2]*a[2][0];
	ans-=(__int128)a[0][1]*a[1][0]*a[2][2];
	ans+=(__int128)a[0][2]*a[1][0]*a[2][1];
	ans-=(__int128)a[0][2]*a[1][1]*a[2][0];
	return ans;
}
int t[3][3],to[3][3];
int main()
{
	int tim;cin>>tim;
	while(tim--)
	{
		int flg=1;
		scanf("%d%d",&t[1][0],&t[2][0]);
		scanf("%d%d",&t[1][1],&t[2][1]);
		scanf("%d%d",&t[1][2],&t[2][2]);
		scanf("%d%d",&to[1][0],&to[2][0]);
		scanf("%d%d",&to[1][1],&to[2][1]);
		scanf("%d%d",&to[1][2],&to[2][2]);
		__int128 b[3][3];
		for(int i=0;i<=2;i++)
		{
			for(int j=1;j<=2;j++)
			for(int k=0;k<=2;k++)
			a[j][k]=t[j][k];
			a[0][0]=a[0][1]=a[0][2]=1;
			__int128 q=hls();
			for(int j=0;j<=2;j++)
			{
				a[1][j]=to[1][i];
				a[2][j]=to[2][i];
				__int128 p=hls();
				if(p%q!=0) {flg=0;break;}
				// cout<<i<<" "<<j<<":"<<(long long)(p/q)<<" "<<endl;
				b[i][j]=p/q;
				a[1][j]=t[1][j];
				a[2][j]=t[2][j];
			}
			if(!flg) break;
			__int128 x=b[i][i]-1,y=b[i][(i+1)%3],z=b[i][(i+2)%3];
			__int128 aa=(x*2+y),bb;
			// cout<<(int)x<<" "<<(int)y<<" "<<(int)z<<endl;
			if(aa%3!=0) {flg=0;break;}
			aa=-aa/3;
			bb=-(x+aa*2);
			if(z!=aa-bb) {flg=0;break;}
		}
		for(int i=0;i<=2;i++)
		{
			__int128 sum=0;
			vector<__int128>vec;
			for(int j=0;j<=2;j++)
			vec.push_back(b[i][j]-b[(i+1)%3][j]);
			sort(vec.begin(),vec.end());
			if(vec[0]==-1&&vec[1]==0&&vec[2]==1);
			else {flg=0;break;}
		}
		// for(int i=0;i<=2;i++)
		// cout<<(long long)tmp[i]<<endl;
		// if(tmp[i]%2==0) flg=0;
		if(flg) puts("Yes");
		else puts("No");
	}
	return 0;
}