#include<bits/stdc++.h>
using namespace std;
long long sx[4],sy[4],ex[4],ey[4];
//int check(int x,int y){
//	if(ex[x]-ex[y]==sx[x]-sx[y]&&ey[x]-ey[y]==sy[x]-sy[y])
//		return 1;
//	if(ex[y]-ex[x]==sx[x]-sx[y]&&ey[y]-ey[x]==sy[x]-sy[y])
//		return -1;	
//	return 3e8;
//}
//int pd(int i){
//	int dx=0,dy=0;
//	for(int i=1;i<=3;i++)
//		dx+=sx[i],dy+=sy[i];
//	dx-=sx[i]*3,dy-=sy[i]*3;
//	if((ex[i]-sx[i])%dx!=0||(ey[i]-sy[i])%dy!=0)
//		return 0;
//	else if((ex[i]-sx[i])/dx!=(ey[i]-sy[i])/dy)
//		return 0;
//	else
//		return 1;
//}
bool dfs(int d){
	if(ex[1]-sx[1]==ex[2]-sx[2]&&ex[3]-sx[3]==ex[2]-sx[2]&&ey[1]-sy[1]==ey[2]-sy[2]&&ey[3]-sy[3]==ey[2]-sy[2])
		return 1;
	if(d>=5)
		return 0;
	for(int i=1;i<=3;i++){
		sx[i]=sx[1]+sx[2]+sx[3]-2*sx[i];
		sy[i]=sy[1]+sy[2]+sy[3]-2*sy[i];
		if(dfs(d+1))
			return 1;
		sx[i]=sx[1]+sx[2]+sx[3]-2*sx[i];
		sy[i]=sy[1]+sy[2]+sy[3]-2*sy[i];		
	}
	return 0;
}
//bool pd(long double x){
//	long long y=x;
////	cout<<x-y<<endl;
//	if(fabs(x-y)<=1e-15&&fabs(x-y)>=-1e-15)
//		return 1;
//	if(fabs(x-y+1)<=1e-15&&fabs(x-y+1)>=-1e-15)
//		return 1;
//	if(fabs(x-y-1)<=1e-15&&fabs(x-y-1)>=-1e-15)
//		return 1;
//	return 0;
//}
int main(){
	int t;
	cin>>t;
	while(t--){
		for(int i=1;i<=3;i++)
			cin>>sx[i]>>sy[i];
		for(int i=1;i<=3;i++)
			cin>>ex[i]>>ey[i];
		if(dfs(1)==0){
			cout<<"No"<<endl;
			continue;
		}
		long long dx=ex[1]-sx[1],dy=ey[1]-sy[1];
		long long dx1=sx[2]+sx[3]-sx[1]*2,dy1=sy[2]+sy[3]-sy[1]*2;
		long long dx2=sx[1]+sx[3]-sx[2]*2,dy2=sy[1]+sy[3]-sy[2]*2;
		long long k2,k1;
		if(dx1==0){
			if(dx%dx2)cout<<"No"<<endl;
			else{
				k2=dx/dx2;
				if((dy-k2*dy2)%dy1)cout<<"No"<<endl;
				else cout<<"Yes"<<endl;
			}
//			k1=(dy-k2*dy2)/dy1;
		}else if(dy1==0){
			if(dy%dy2)cout<<"No"<<endl;
			else{
				k2=dy/dy2;
				if((dx-k2*dx2)%dx1)cout<<"No"<<endl;
				else cout<<"Yes"<<endl;
			}
		//	k2=dy/dy2;
		//	k1=(dx-k2*dx2)/dx1;
		}else{
			long long num1=dx1,num2=dy1;
			dx*=num2,dx1*=num2,dx2*=num2;
			dy*=num1,dy1*=num1,dy2*=num1;
			if((dx-dy)%(dx2-dy2))
				cout<<"No"<<endl;
			else{
				k2=(dx-dy)/(dx2-dy2);
				if((dx-(long long)k2*dx2)%dx1)
					cout<<"No"<<endl;
				else
					cout<<"Yes"<<endl;
			}
		}
//		if(pd(k2)&&pd(k1))
//			cout<<"Yes"<<endl;
//		else
//			cout<<"No"<<endl;
//		int zf1=check(1,2),zf2=check(1,3),zf3=check(2,3);
//		cout<<zf1<<" "<<zf2<<" "<<zf3<<endl;
//		if(zf1+zf2+zf3>1e8)
//			cout<<"No"<<endl;
//		else{
//			if(pd(1)||pd(2)||pd(3))
//				cout<<"Yes"<<endl;
//			else
//				cout<<"No"<<endl;
//		}
	}
	return 0;
}