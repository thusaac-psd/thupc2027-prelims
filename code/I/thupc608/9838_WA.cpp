#include<bits/stdc++.h>
using namespace std;
const double eps = 1e-7;
struct node{
	long long x,y;
}s[3],t[3];
void IO_read(){
	for(int i = 0;i<3;i++)cin>>s[i].x>>s[i].y;
	for(int i = 0;i<3;i++)cin>>t[i].x>>t[i].y;
}
#define int long long
pair<int,int> get_val(int x,int y,int derx,int dery,int derx2,int dery2,int fx,int fy){
//	cout<<x<<" "<<y<<" "<<derx<<" "<<dery<<" "<<derx2<<" "<<dery2<<" "<<fx<<" "<<fy<<"\n"; 
	if(fx==x&&fy==y)return {0,0};
	int opt = 0;
	if(derx==0){
		swap(derx,derx2);swap(dery,dery2);opt = 1;
	}
	__int128 f = 0;
	int opt1 = 0,opt2 = 0;
	double k = (double)dery2/derx2;
//	cout<<k<<"\n";
//	cout<<derx<<" "<<dery<<"\n"; 
	for(int i = 32;i>=0;i--){
		__int128 tx = x+(f+(1ll<<i))*derx;//,ty = y+(f+(1ll<<i))*dery;
		__int128 cx = tx-fx;
		double x1,x2;
		x1 = tx;x2 = x+(f+(1ll<<(i+1)))*derx;
		if(derx2){
			x1 = tx+y/k;
//			yy = tx+cx*k;
			x2 = x2+y/k;
		}
//		cout<<(fy-yy>=-eps)<<" "<<(nyy-fy>=-eps)<<"\n";
		if(((fx-x1>=-eps)^(x2-fx>=-eps))==0)f+=(1ll<<i);
//		}
	}
//	cout<<(long long)f<<" ";
	int xx = x+f*derx,yy = y+f*dery;
//	cout<<xx<<" "<<yy<<"\n";
	__int128 s = 0;
	for(int i = 32;i>=0;i--){
		if(((fy-yy-(s+(1ll<<i))*dery2>=-eps)^(yy+(s+(1ll<<(i+1)))*dery2-fy>=-eps))==0)s+=(1ll<<i);
	}
	for(int i = 32;i>=0;i--){
		if(((fy-yy-(s-(1ll<<i))*dery2>=-eps)^(yy+(s-(1ll<<(i+1)))*dery2-fy>=-eps))==0)s-=(1ll<<i);
	}
//	cout<<(long long)s<<"\n";
	xx+=s*derx2;yy+=s*dery2;
	if(xx!=fx||yy!=fy){return {-1,-1};}
//	cout<<114514;
	if(opt==0)
	return {f,s};
	else 
	return {s,f};
} 
bool solve(){
	int ff = 0;
	for(int i = 1;i<3;i++){if(s[i].x<s[ff].x||(s[i].x==s[ff].x&&s[i].y>s[ff].y))ff = i;}
	int ss = 0;
	for(int i = 1;i<3;i++){if(t[i].x<t[ss].x||(t[i].x==t[ss].x&&t[i].y>t[ss].y))ss = i;}
	pair<int,int>th = get_val(s[ff].x,s[ff].y,(ff==0?s[1].x-s[0].x:s[0].x-s[ff].x),(ff==0?s[1].y-s[0].y:s[0].y-s[ff].y),
							  s[0].x+s[1].x+s[2].x-3*s[ff].x-(ff==0?s[1].x-s[0].x:s[0].x-s[ff].x),
							  s[0].y+s[1].y+s[2].y-3*s[ff].y-(ff==0?s[1].y-s[0].y:s[0].y-s[ff].y),t[ss].x,t[ss].y);
	if(th.first==-1){
		return 0;
	}
	int mf = 0,ms = 0;
	for(int i = 1;i<3;i++){if(s[i].x>s[mf].x||(s[i].x==s[mf].x&&s[i].y>s[mf].y))mf = i;}
	for(int i = 1;i<3;i++){if(t[i].x>t[ms].x||(t[i].x==t[ms].x&&t[i].y>t[ms].y))ms = i;}
//	cout<<th.first<<" "<<th.second<<"\n";;
	int tt = th.first%3;
	while(tt>0){if(ff==0)ff=2;else ff--;tt--;}
	while(tt<0){if(ff==2)ff=0;else ff++;tt++;}
	tt = th.second%3;
	while(tt>0){if(ff==2)ff=0;else ff++;tt--;}
	while(tt<0){if(ff==0)ff=2;else ff--;tt++;}
	if(ff!=ss){return 0;}
	tt = th.first%3;
	while(tt>0){if(mf==0)mf=2;else mf--;tt--;}
	while(tt<0){if(mf==2)mf=0;else mf++;tt++;}
	tt = th.second%3;
	while(tt>0){if(mf==2)mf=0;else mf++;tt--;}
	while(tt<0){if(mf==0)mf=2;else mf--;tt++;}
	if(mf!=ms){return 0;}
	return 1;
}
void Yorushika(){
	IO_read();
	if(solve()){
		cout<<"Yes\n";return;
	}
	s[0].x = (s[1].x+s[2].x-s[0].x);s[0].y = (s[1].y+s[2].y-s[0].y);
	if(solve()){
		cout<<"Yes\n";return;
	}
	cout<<"No\n";
}
signed main(){
//	ios::sync_with_stdio(0);
//	cin.tie(0);cout.tie(0);
	int _;
	cin>>_;
	while(_--){
		Yorushika();
	}
	return 0;
}
