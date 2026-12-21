#include <bits/stdc++.h>
#define i128 __int128
#define int long long
using namespace std;

struct node{
	int x,y;
	node operator *(const int &num) const{
		return (node){x*num,y*num};
	} 
	node operator +(const node &oth) const{
		return (node){x+oth.x,y+oth.y};
	}
	node operator -(const node &oth) const{
		return (node){x-oth.x,y-oth.y};
	}
	bool operator ==(const node &oth) const{
		return x==oth.x&&y==oth.y;
	}
	bool operator <(const node &oth){
		return x==oth.x?y<oth.y:x<oth.x;
	}
}p1,p2,p3,q1,q2,q3;

int sqr(int x){
	return x*x;
}

node get(node x){
	return (node){(x.x%2+2)%2,(x.y%2+2)%2};
}

int dis(node a,node b){
	return sqr(a.x-b.x)+sqr(a.y-b.y);
}

signed main(){
	int T;
	scanf("%lld",&T);
	while(T--){
		scanf("%lld%lld%lld%lld%lld%lld",&p1.x,&p1.y,&p2.x,&p2.y,&p3.x,&p3.y);
		scanf("%lld%lld%lld%lld%lld%lld",&q1.x,&q1.y,&q2.x,&q2.y,&q3.x,&q3.y);
		vector<int> a;
		a.push_back(dis(p1,p2));
		a.push_back(dis(p2,p3));
		a.push_back(dis(p1,p3));
		vector<int> b;
		b.push_back(dis(q1,q2));
		b.push_back(dis(q2,q3));
		b.push_back(dis(q1,q3));
		sort(a.begin(),a.end());
		sort(b.begin(),b.end());
		bool flag=1;
		for(int i=0;i<3;i++) if(a[i]!=b[i]) flag=0;
		if(!flag){
			puts("No");
			continue;
		}
		node v1=p2+p3-(p1*2),v2=p3+p1-(p2*2);
		node tar=q1-p1;
		i128 val=(i128)v1.x*v2.y-(i128)v1.y*v2.x;
		i128 aa=(i128)tar.x*v2.y-(i128)tar.y*v2.x;
		if(aa%val){
			puts("No");
			continue;
		}
		i128 bb=(i128)tar.y*v1.x-(i128)tar.x*v1.y;
		if(bb%val){
			puts("No");
			continue;
		}
		
		node sp=p1+p2+p3;
		node sq=q1+q2+q3;
		node u[3],v[3];
		u[0]=p1*3-sp,u[1]=p2*3-sp,u[2]=p3*3-sp;
		v[0]=q1*3-sq,v[1]=q2*3-sq,v[2]=q3*3-sq;
		
		bool ok=0;
		vector<int> p;
		p.push_back(0),p.push_back(1),p.push_back(2);
		do{
			int cnt=(p[0]>p[1])+(p[0]>p[2])+(p[1]>p[2]);
			if(v[0]==u[p[0]]&&v[1]==u[p[1]]&&v[2]==u[p[2]]&&cnt%2==0) ok=1;
			node nu[3];
			for(int i=0;i<3;i++) nu[i]=u[i]*-1;
			if(v[0]==nu[p[0]]&&v[1]==nu[p[1]]&&v[2]==nu[p[2]]&&cnt%2==1) ok=1;
		}while(next_permutation(p.begin(),p.end()));
		if(!ok){
			puts("No");
			continue;
		}
		
		puts("Yes");
	}
	return 0;
}