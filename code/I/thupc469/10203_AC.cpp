#include<bits/stdc++.h>
using namespace std;
namespace{
//=======================
	using ll=long long;
	using i128=__int128;
	struct Point{
		i128 x,y;
		void in(){
			ll _x,_y;
			cin>>_x>>_y;
			x=_x;y=_y;
		}
		Point operator-(const Point &rhs)const{
			return {x-rhs.x,y-rhs.y};
		}
		Point& operator-=(const Point &rhs){
			return *this=*this-rhs;
		}
	}a,b,c,u,v,w,v1,v2;
	int type(i128 x,i128 y){
		i128 bu=v1.x*y-x*v1.y;
		i128 bd=v1.x*v2.y-v1.y*v2.x;
		if(bu%bd)return -1;
		i128 b=bu/bd;
		i128 au=x-b*v2.x;
		if(au%v1.x)return -1;
		i128 a=au/v1.x;
		i128 res=((a-b)%3+3)%3+1;
		// cerr<<ll(x)<<' '<<ll(y)<<'\n'<<ll(res)<<'\n';
//		 cerr<<"a="<<ll(a)<<" ,b="<<ll(b)<<'\n';
//		cerr<<"typ= "<<(ll)res<<endl;
		/**
		 * 
		 * 0 0 1 0 0 1
		  0 0 -1 1 0 1
		 */
		return res;
	}
	i128 dis(const Point &a,const Point &b){
		return (a.x-b.x)*(a.x-b.x)+(a.y-b.y)*(a.y-b.y);
	}
	void run(){
		a.in();b.in();c.in();u.in();v.in();w.in();
		b-=a;c-=a;u-=a;v-=a;w-=a;a-=a;
		v1=b;v2=c;
		if(!v1.x)swap(v1,v2),swap(v,w),swap(b,c);
		
		if(type(u.x,u.y)==1&&type(v.x,v.y)==2&&type(w.x,w.y)==3){
			vector<i128>vec1,vec2;
			vec1.push_back(dis(a,b));
			vec1.push_back(dis(b,c));
			vec1.push_back(dis(a,c));
			vec2.push_back(dis(u,v));
			vec2.push_back(dis(v,w));
			vec2.push_back(dis(u,w));
			sort(vec1.begin(),vec1.end());
			sort(vec2.begin(),vec2.end());
			if(vec1==vec2){
				cout<<"Yes\n";
				return;
			}
		}
		cout<<"No\n";
	}
//=======================
}
signed main(){
	signed T=1;
	cin>>T;
	while(T--)run();
}