#include<bits/stdc++.h>
// #pragma GCC optimize("Ofast")
// #pragma GCC optimize("unroll-loops")
// #pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,avx2,tune=native")
using namespace std;
#define int long long
inline int read(){
   int s=0,w=1;
   char ch=getchar();
   while(ch<'0'||ch>'9'){if(ch=='-')w=-1;ch=getchar();}
   while(ch>='0'&&ch<='9') s=s*10+ch-'0',ch=getchar();
   return s*w;
}
#define x first
#define y second
pair<int,int> a[3],b[3];
signed main()
{
	for(int T=read();T--;)
	{
		for(int i=0; i<3; ++i)
			a[i].x=read(),a[i].y=read();
		for(int i=0; i<3; ++i)
			b[i].x=read(),b[i].y=read();	
		int ok=0;
		// for(int u=3; u--;)
		for(int u=0; u<3; ++u,swap(b[0],b[1]),swap(b[1],b[2]))
		{
			pair<int,int>
				v1={a[1].x-a[0].x,a[1].y-a[0].y},
				v2={a[2].x-a[1].x,a[2].y-a[1].y},
				v3={b[1].x-b[0].x,b[1].y-b[0].y},
				v4={b[2].x-b[1].x,b[2].y-b[1].y};
			if(v1==v4&&v2==v3);
			else if(v1==v3&&v2==v4);
			else continue;
			int A=a[1].x-a[0].x,B=a[2].x-a[1].x,
			C=b[0].x-a[0].x
			,D=a[1].y-a[0].y,
			E=a[2].y-a[1].y,
			F=b[0].y-a[0].y;
			
			int fz=F*B-C*E,fm=D*B-A*E;
			if(fz%fm) continue;
			int X=fz/fm;
			fz=F*A-C*D,fm=E*A-D*B;
			if(fz%fm) continue;
			int Y=fz/fm;
			if(((X+Y)%3+3)%3==u)
			{
				ok=1;
				// printf("%d\n",u);
			}			
		}
		if(ok) puts("Yes"); else puts("No");
	}
	return 0;
}