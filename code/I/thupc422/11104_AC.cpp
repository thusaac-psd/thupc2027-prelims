#include <bits/stdc++.h>
#define int int64_t
//#define int __int128
//#define MOD (1000000007)
//#define eps (1e-6)
#define endl '\n'
#define debug_endl cout<<endl;
#define debug cout<<"debug"<<endl;
using namespace std;
int T;
inline int max(int a,int b,int c){
	return max(a,max(b,c));
}
inline int min(int a,int b,int c){
	return min(a,min(b,c));
}
inline int calc(int ux,int uy,int vx,int vy){
	return ux*vy-uy*vx;
}
inline int mod(int x){
	return (x%3+3)%3;
}
bool operator==(const pair<int,int> p1,const pair<int,int> p2){
	return p1.first==p2.first&&p1.second==p2.second;
}
signed main(){
	//freopen(".in","r",stdin);
	//freopen(".out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>T;
	while(T--){
		int ux[3],uy[3];
		int vx[3],vy[3];
		for(int i=0;i<3;++i) cin>>ux[i]>>uy[i];
		for(int i=0;i<3;++i) cin>>vx[i]>>vy[i];
		int vecax=ux[1]-ux[0],vecay=uy[1]-uy[0];
		int vecbx=ux[2]-ux[0],vecby=uy[2]-uy[0];
		int d=calc(vecax,vecay,vecbx,vecby);
		pair<int,int> pos[3];
		bool flag=true;
		for(int i=0;i<3;++i){
			int wx=vx[i]-ux[0];
			int wy=vy[i]-uy[0];
			int a=calc(wx,wy,vecbx,vecby);
			int b=calc(vecax,vecay,wx,wy);
			if(a%d!=0||b%d!=0) {
				cout<<"No"<<endl;
				flag=false;
				break;
			}
			a/=d,b/=d;
			if(mod(a-b)!=i){
				cout<<"No"<<endl;
				flag=false;
				break;
			}
			pos[i]={a,b};
		}
		if(!flag) continue;
		int mx=INT64_MAX,my=INT64_MAX;
		for(int i=0;i<3;++i){
			mx=min(mx,pos[i].first);
			my=min(my,pos[i].second);
		}
		for(int i=0;i<3;++i){
			pos[i].first-=mx;
			pos[i].second-=my;
		}
		sort(pos,pos+3);
		if((pos[0]==make_pair(0ll,0ll)&&pos[1]==make_pair(0ll,1ll)&&pos[2]==make_pair(1ll,0ll))||
			(pos[0]==make_pair(0ll,1ll)&&pos[1]==make_pair(1ll,0ll)&&pos[2]==make_pair(1ll,1ll))){
			cout<<"Yes"<<endl;
		}
		else{
			cout<<"No"<<endl;
		}
	}
	return 0;
}
/*
或许我们可以通过坐标变换公式看看能不能凑出来
2xj-xk,2yj-yk
如果i不动，借助k的移动i可以到达这个位置
一个点不可能连续动两次
所以总的来说是这样动的
考虑几何意义
初始三角形把平面划分
但这没有保证位置对上
三角形有正位和反位
正位123循环
反位321循环
我们发现排列上的斜线是一类
那我们只需要计算一下这个东西即可
好难写
太麻烦了
考虑好写的办法
考虑换基底？
我们选取原本的u1点为原点
然后表示出来
这样可以认为是直角三角形了
然后我们不关心小数之类的，因为划分后变换坐标一定是整数
否则不合法
考虑怎么刻画斜线
x-y mod 3不变
斜线是3-同余
那等价斜线必须同余
怎么判定为同一个三角形
平移
哦哦那个变换后一定是直角三角形
那直接判就行
*/