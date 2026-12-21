#include<iostream>
#include<algorithm>
#include<cstdio>
#include<string>
#include<vector>
#define PII pair<double,double>
#define int long long
#define N 100005
using namespace std;
int T;
PII p[5],q[5],tp[5],tq[5];
int ABS(double x){
	return x<0?-x:x;
}
bool cmp(PII x,PII y){
	if(x.first==y.first)
		return x.second<y.second;
	return x.first<y.first;
}
bool check_shape(PII a,PII b,PII c,PII d,PII e,PII f){
	return (a==d&&b==e&&c==f);
}
PII query(double x,double y,double X,double Y)
{
    if(x>X)
		swap(x,X),swap(y,Y);
    double k=(Y-y)/(X-x);
    double b=y-k*x;
    return PII(k,b);
}
PII getjd(PII f_1,PII f_2){
	double x=(f_2.second-f_1.second)/(f_1.first-f_2.first);
	double y=f_1.first*x+f_1.second;
	return PII(x,y);
}
int solve_cnt(){
	sort(p+1,p+3+1,cmp);
	sort(q+1,q+3+1,cmp);
	if(check_shape(p[1],p[2],p[3],q[1],q[2],q[3])){
		if(p[1].first==p[2].first){
			int mx=p[3].first-p[1].first;
			int my=p[3].second-p[1].second;
			int len=q[1].first-p[1].first;
			if(len%mx==0){
				int cnt=len/mx;
				if(p[1].second+len*my==q[1].second)
					return cnt;
			}
		}else{
			PII mv1=PII(p[2].first-p[1].first,p[2].second-p[1].second);
			PII mv2=PII(p[3].first-p[1].first,p[3].second-p[1].second);
			PII f_1=query(p[1].first,p[1].second,p[1].first+mv1.first,p[1].second+mv1.second);
			PII f_2=query(q[3].first,q[3].second,q[3].first+mv2.first,q[3].second+mv2.second);
			PII jd=getjd(f_1,f_2);
			double len1=jd.first-p[1].first;
			double len2=q[1].first-jd.first;
			int cntx1=len1/mv1.first,cntx2=cntx1+1;
			int cnty1=len2/mv2.first,cnty2=cnty1+1;
			if(p[1].first+cntx1*mv1.first+cnty1*mv2.first==q[1].first&&p[1].second+cntx1*mv1.second+cnty1*mv2.second==q[1].second)
				return cntx1+cnty1*2;
			if(p[1].first+cntx2*mv1.first+cnty1*mv2.first==q[1].first&&p[1].second+cntx2*mv1.second+cnty1*mv2.second==q[1].second)
				return cntx2+cnty1*2;
			if(p[1].first+cntx1*mv1.first+cnty2*mv2.first==q[1].first&&p[1].second+cntx1*mv1.second+cnty2*mv2.second==q[1].second)
				return cntx1+cnty2*2;
			if(p[1].first+cntx2*mv1.first+cnty2*mv2.first==q[1].first&&p[1].second+cntx2*mv1.second+cnty2*mv2.second==q[1].second)
				return cntx2+cnty2*2;
		}
	}
	return -1;
}
bool solve(){
	return solve_cnt();
}
signed main(){
	ios::sync_with_stdio(false),cin.tie(0),cout.tie(0);
	cin>>T;
	while(T--){
		for(int i=1;i<=3;i++)
			cin>>p[i].first>>p[i].second,tp[i]=p[i];
		for(int i=1;i<=3;i++)
			cin>>q[i].first>>q[i].second,tq[i]=q[i];
		if(solve())
			cout<<"Yes\n";
		else
			cout<<"No\n";
	}
	return 0;
}