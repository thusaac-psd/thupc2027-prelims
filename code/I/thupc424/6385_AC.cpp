#include<bits/stdc++.h>
#define ll long long
int T;
struct nod{
	ll x,y;
	nod operator +(const nod u)const{
		return {x+u.x,y+u.y};
	}
	nod operator -(const nod u)const{
		return {x-u.x,y-u.y};
	}
	nod operator *(const ll u)const{
		return {u*x,u*y};
	}
}p[3],q[3];
inline bool perform(int i0,int i1,int i2){
	// std::cout<<i0<<" "<<i1<<" "<<i2<<std::endl;
	auto [x1,y1]=p[i1]+p[i2]-p[i0]*2;
	auto [x2,y2]=(p[i1]-p[i0])*3;
	auto [x0,y0]=p[i0]-q[i0];
	// std::cout<<x1<<" "<<y1<<" "<<x2<<" "<<y2<<std::endl;
	ll tmp=std::abs(x1*y2-x2*y1);
	ll tmp1=std::abs(x0*y2-x2*y0);
	ll tmp2=std::abs(x1*y0-x0*y1);
	// std::cout<<tmp<<"/"<<tmp1<<"/"<<tmp2<<std::endl;
	return tmp1%tmp==0&&tmp2%tmp==0;
}inline bool check(nod a,nod b){
	if(a.x==b.x&&a.y==b.y) return true;
	if(a.x==-b.x&&a.y==-b.y) return true;
	return false;
}
int main(){
	std::cin>>T;
	while(T--){
		for(int i=0;i<3;++i) std::cin>>p[i].x>>p[i].y;
		for(int i=0;i<3;++i) std::cin>>q[i].x>>q[i].y;
		if(!(perform(0,1,2)&&perform(1,0,2)&&perform(2,0,1))){
			std::cout<<"No"<<std::endl;
			continue;
		}nod pp[3]={p[1]-p[0],p[2]-p[0],p[2]-p[1]};
		nod qq[3]={q[1]-q[0],q[2]-q[0],q[2]-q[1]};
		int id[3]={0,1,2};
		bool flag=false;
		do{
			if(check(pp[0],qq[id[0]])&&check(pp[1],qq[id[1]])
				&&check(pp[2],qq[id[2]]))
				flag=true;
		}while(std::next_permutation(id,id+3));
		std::cout<<(flag?"Yes":"No")<<std::endl;
	}
	return 0;
}