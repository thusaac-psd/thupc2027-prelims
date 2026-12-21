//Ad astra per aspera
#include<iostream>
#include<cstdio>
using namespace std;
void solve(long long dif_x2,long long dif_x3,long long x,long long dif_y2,long long dif_y3,long long y,long long &a,long long &b){
	long long tmp_x2=dif_x2,tmp_x3=dif_x3,Tx=x;
	long long tmp_y2=dif_y2,tmp_y3=dif_y3,Ty=y;
	long long tmp_x=dif_x2,tmp_y=dif_y2;
	dif_x2*=tmp_y;
	dif_x3*=tmp_y;
	x*=tmp_y;
	dif_y2*=tmp_x;
	dif_y3*=tmp_x;
	y*=tmp_x;
	if((x-y)%(dif_x3-dif_y3)!=0){
		a=0x3f3f3f3f3f3f3f3f;
		b=0x3f3f3f3f3f3f3f3f;
		return ;
	}
	b=(x-y)/(dif_x3-dif_y3);
	dif_x2=tmp_x2;
	dif_x3=tmp_x3;
	x=Tx;
	dif_y2=tmp_y2;
	dif_y3=tmp_y3;
	y=Ty;
	tmp_x=dif_x3,tmp_y=dif_y3;
	dif_x2*=tmp_y;
	dif_x3*=tmp_y;
	x*=tmp_y;
	dif_y2*=tmp_x;
	dif_y3*=tmp_x;
	y*=tmp_x;
	if((x-y)%(dif_x2-dif_y2)!=0){
		a=0x3f3f3f3f3f3f3f3f;
		b=0x3f3f3f3f3f3f3f3f;
		return ;
	}
	a=(x-y)/(dif_x2-dif_y2);
	if((a-b)%3!=0){
		a=0x3f3f3f3f3f3f3f3f;
		b=0x3f3f3f3f3f3f3f3f;
	}
}
int main(){
	int T;
	scanf("%d",&T);
	while(T--){
		long long px1,py1,px2,py2,px3,py3;
		scanf("%lld %lld %lld %lld %lld %lld",&px1,&py1,&px2,&py2,&px3,&py3);
		long long qx1,qy1,qx2,qy2,qx3,qy3;
		scanf("%lld %lld %lld %lld %lld %lld",&qx1,&qy1,&qx2,&qy2,&qx3,&qy3);
		long long dif_x2=px2-px1,dif_y2=py2-py1,dif_x3=px3-px1,dif_y3=py3-py1;
		long long dif_x1=px3-px2,dif_y1=py3-py2;
		long long T2,T3;
		solve(dif_x2,dif_x3,qx1-px1,dif_y2,dif_y3,qy1-py1,T2,T3);
		if(T2==0x3f3f3f3f3f3f3f3f  &&  T3==0x3f3f3f3f3f3f3f3f){
			printf("No\n");
			continue;
		}
		long long X1=qx1+dif_x2,Y1=qy1+dif_y2;
		long long X2=qx1+dif_x3,Y2=qy1+dif_y3;
		long long X3=qx1+dif_x1,Y3=qy1+dif_y1;
		long long X4=qx1-dif_x2,Y4=qy1-dif_y2;
		long long X5=qx1-dif_x3,Y5=qy1-dif_y3;
		long long X6=qx1-dif_x1,Y6=qy1-dif_y1;
		int id2=-1,id3=-1;
		if(qx2==X1  &&  qy2==Y1){
			id2=1;
		}
		if(qx2==X3  &&  qy2==Y3){
			id2=3;
		}
		if(qx2==X5  &&  qy2==Y5){
			id2=5;
		}
		if(qx3==X2  &&  qy3==Y2){
			id3=2;
		}
		if(qx3==X4  &&  qy3==Y4){
			id3=4;
		}
		if(qx3==X6  &&  qy3==Y6){
			id3=6;
		}
		if(id2!=-1  &&  id3!=-1  &&  (id2==id3-1  ||  id2==id3+1  ||  (id2==1  &&  id3==6))){
			printf("Yes\n");
		}
		else{
			printf("No\n");
		}
	}
	return 0;
}
