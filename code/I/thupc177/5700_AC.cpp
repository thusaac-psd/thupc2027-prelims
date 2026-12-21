#include<bits/stdc++.h>
using namespace std;
#define LL long long
#define i8 __int128
int T;
template<typename T>inline void read(T &n){
	T w=1;n=0;char ch=getchar();
	while(!isdigit(ch)&&ch!=EOF){if(ch=='-')w=-1;ch=getchar();}
	while(isdigit(ch)&&ch!=EOF)n=(n<<1)+(n<<3)+(ch&15),ch=getchar();
	n*=w;
}
struct op{
	LL x,y;
	op(const LL&aa=0,const LL&bb=0):x(aa),y(bb){}
	op operator+(const op&aa)const{return op(x+aa.x,y+aa.y);}
	op operator-(const op&aa)const{return op(x-aa.x,y-aa.y);}
	bool operator<(const op&aa)const{return x<aa.x||x==aa.x&&y<aa.y;}
	bool operator!=(const op&aa)const{return x!=aa.x||y!=aa.y;}
	i8 operator*(const op&aa)const{return(i8)x*aa.y-(i8)y*aa.x;}
	void in(){read(x),read(y);}
	void out()const{cout<<"("<<x<<","<<y<<")";}
}a[3][3],b[2][3],p[2][3];int q[2];
bool ck(int o,int i){
	for(int h=0;h<3;h++)b[0][h]=a[o][h],b[1][h]=a[i][h];sort(b[0],b[0]+3),sort(b[1],b[1]+3);
	op z=b[1][0]-b[0][0];if((b[1][1]-b[0][1])!=z||(b[1][2]-b[0][2])!=z)return 0;
	op x=b[0][1]-b[0][0],y=b[0][2]-b[0][0];
	i8 k1=x*y,k2=z*y,k3=x*z;if(k2%k1!=0||k3%k1!=0)return 0;LL xa=k2/k1,xb=k3/k1;int ki=((xa-xb)%3+3)%3;
//	cout<<o<<' '<<i<<' '<<xa<<' '<<xb<<'\n';
	q[0]=o,q[1]=i;
	for(int g=0;g<2;g++){
		for(int h=0;h<3;h++){
			int gg=-1;
			for(int j=0;j<3&&gg==-1;j++)if(!(b[g][h]!=a[q[g]][j]))gg=j;
			p[g][h]=gg;
		}
	}
	for(int h=0;h<3;h++)if(p[0][(h+ki)%3]!=p[1][h])return 0;
	return 1;
}
int main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	read(T);
	while(T--){
		for(int g=0;g<2;g++)for(int h=0;h<3;h++)a[g][h].in();for(int h=0;h<3;h++)a[2][h]=a[0][h];
		a[2][2]=a[2][0]+a[2][1]-a[2][2];
//		for(int h=0;h<3;h++)a[2][h].out();
		if(ck(1,0)||ck(1,2))cout<<"yes\n";else cout<<"no\n";
	}
	return 0;
}