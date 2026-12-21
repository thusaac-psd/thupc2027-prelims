#include<bits/stdc++.h>
#define int __int128
using namespace std;
int rd(){
	int x=0;char ch=getchar();bool f=0;
	while(ch<'0'||ch>'9')f|=ch=='-',ch=getchar();
	do{x=(x<<3)+(x<<1)+(ch^48),ch=getchar();}while(ch>='0'&&ch<='9');
	return f?-x:x;
}
int T=rd(),n=3,sx[4],sy[4],ex[4],ey[4],a[4][3],b[4][3],c[4][3],dx,dy,xx1,yy1,xx2,yy2,cy[4][3],cp[4][3],czr[3],mn[3];
signed main(){
	while(T--){
		for(int i=1;i<=n;i++)sx[i]=rd(),sy[i]=rd();
		for(int i=1;i<=n;i++)ex[i]=rd(),ey[i]=rd();
		a[1][1]=sx[1],a[1][2]=sy[1],b[1][1]=sx[2],b[2][2]=sy[2],c[1][1]=sx[3],c[1][2]=sy[3];
		a[2][1]=b[1][1]+c[1][1]-a[1][1],a[2][2]=b[1][2]+c[1][2]-a[1][2];
		c[2][1]=b[1][1]-c[1][1]+a[1][1],c[2][2]=b[1][2]-c[1][2]+a[1][2];
		a[3][1]=b[1][1]+c[2][1]-a[1][1],a[3][2]=b[1][2]+c[2][2]-a[1][2];
		xx1=a[2][1]-a[1][1],yy1=a[2][2]-a[1][2];
		xx2=a[3][1]-a[1][1],yy2=a[3][2]-a[1][2];
		dx=ex[1]-a[1][1],dy=ey[1]-a[1][2];
		if(xx1*yy2-yy1*xx2){
			if((dx*yy2-dy*xx2)%(xx1*yy2-yy1*xx2)!=0){printf("No\n");continue;}
		}
		else{
			if(dx*yy2-dy*xx2){printf("No\n");continue;}
		}
		cy[1][1]=ex[2],cy[1][2]=ey[2],cp[1][1]=ex[3],cp[1][2]=ey[3];
		cy[2][1]=ex[1]+cp[1][1]-cy[1][1],cy[2][2]=ey[1]+cp[1][2]-cy[1][2];
		cp[2][1]=ex[1]-cp[1][1]+cy[2][1],cp[2][2]=ey[1]-cp[1][2]+cy[2][2];
		cy[3][1]=ex[1]+cp[2][1]-cy[2][1],cy[3][2]=ey[1]+cp[2][2]-cy[2][2];
		cp[3][1]=ex[1]-cp[2][1]+cy[3][1],cp[3][2]=ey[1]-cp[2][2]+cy[3][2];
		czr[1]=ex[1]+sx[2]-sx[1],czr[2]=ey[1]+sy[2]-sy[1],mn[1]=ex[1]+sx[3]-sx[1],mn[2]=ey[1]+sy[3]-sy[1];
//		cout<<"Bx:\n";
//		for(int i=1;i<=n;i++)cout<<cy[i][1]<<' '<<cy[i][2]<<endl;
//		cout<<"Cx:\n";
//		for(int i=1;i<=n;i++)cout<<cp[i][1]<<' '<<cp[i][2]<<endl;
//		cout<<"pBx:\n";
//		for(int i=1;i<=2;i++)cout<<czr[i]<<' ';
//		cout<<"\npCx:\n";
//		for(int i=1;i<=2;i++)cout<<mn[i]<<' ';
//		cout<<"\n";
		if(czr[1]==cy[1][1]&&czr[2]==cy[1][2]){
			if(mn[1]==cp[1][1]&&mn[2]==cp[1][2]){printf("Yes\n");continue;}
			if(mn[1]==cp[3][1]&&mn[2]==cp[3][2]){printf("Yes\n");continue;}
			printf("No\n");
			continue;
		}
		if(czr[1]==cy[2][1]&&czr[2]==cy[2][2]){
			if(mn[1]==cp[1][1]&&mn[2]==cp[1][2]){printf("Yes\n");continue;}
			if(mn[1]==cp[2][1]&&mn[2]==cp[2][2]){printf("Yes\n");continue;}
			printf("No\n");
			continue;
		}
		if(czr[1]==cy[3][1]&&czr[2]==cy[3][2]){
			if(mn[1]==cp[3][1]&&mn[2]==cp[3][2]){printf("Yes\n");continue;}
			if(mn[1]==cp[2][1]&&mn[2]==cp[2][2]){printf("Yes\n");continue;}
			printf("No\n");
			continue;
		}
		printf("No\n");
	}
	return 0;
}