#include<bits/stdc++.h>
using namespace std;
#define int long long
struct point{
	int x,y;
};
point mns(point a,point b){
	return {a.x-b.x,a.y-b.y};
}
int cross(point a,point b){
	return a.x*b.y-a.y*b.x;
}
bool eq(point l1,point l2){
	return (l1.x==l2.x)&&(l1.y==l2.y);
}
const int mzhxi=2e9+7;
int hsh(point x){
	return x.x*mzhxi+x.y;
}
point p,q,r;
vector<point> to;
#define pb push_back
bool zuhe(point u,point v,point w){
	int m=cross(w,v),n=cross(u,w);
	int tmp=cross(u,v);
	if(m%tmp==0&&n%tmp==0) return 1;
	return 0;
}
vector<point> doit(vector<point> ve,int x){
	int sx=0,sy=0;
	for(int i=0;i<ve.size();i++){
		if(i==x) sx-=ve[i].x,sy-=ve[i].y;
		else sx+=ve[i].x,sy+=ve[i].y;
	}
	ve[x]={sx,sy};
	return ve;
}
bool check(vector<point> tmp){
	point cs=mns(tmp[0],to[0]);
	for(int i=1;i<=2;i++){
		if(!eq(mns(tmp[i],to[i]),cs)) return 0;
	}
	return 1;
}
vector<point> get(vector<point> ve){
	for(int i=0;i<ve.size();i++){
		vector<point> tmp=doit(ve,i);
		if(check(tmp)) return tmp;
	}
	return {};
}
signed main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int t;
	cin>>t;
	while(t--){
		int x1,y1,x2,y2,x3,y3;
		cin>>x1>>y1>>x2>>y2>>x3>>y3;
		vector<point> ve;
		point a={x1,y1};
		point b={x2,y2};
		point c={x3,y3};
		ve.clear();
		to.clear();
		ve.pb(a),ve.pb(b),ve.pb(c);
		point ba=mns(b,a);
		point ca=mns(c,a);
		cin>>x1>>y1>>x2>>y2>>x3>>y3;
		p={x1,y1};
		q={x2,y2};
		r={x3,y3};
		to.pb(p),to.pb(q),to.pb(r);
		p=mns(p,a);
		q=mns(q,a);
		r=mns(r,a);
		bool fl=0;
//		sort(s.begin(),s.end());
//		sort(to.begin(),to.end());
//		for(int i=0;i<s.size();i++){
//			if(s[i]!=to[i]) fl=1;
//		}
		vector<point> tmp=get(ve);
		if(tmp.empty()) tmp=get(doit(ve,0));
		ve=tmp;
		if(ve.empty()){
			cout<<"No\n";
		}
		else{
			point tmpa=a;
			point tmpb=b;
			point tmpc=c;
			point aa=mns(tmpa,tmpb);
			point bb=mns(tmpc,tmpa);
			point cc=mns(tmpb,tmpc);
			point mov=mns(p,ve[0]);
			a=mns(aa,cc),b=mns(bb,cc);
			if(zuhe(a,b,mov)) cout<<"Yes\n";
			else cout<<"No\n";
		}
////		cerr<<s.size()<<" "<<to.size()<<endl;
////		cerr<<zuhe(ba,ca,p)<<endl;
//		if(fl==1||!zuhe(ba,ca,p)||!zuhe(ba,ca,q)||!zuhe(ba,ca,r)){
//			cout<<"No";
//		}
//		else cout<<"Yes";
//		cout<<endl;
	}
	return 0;
}