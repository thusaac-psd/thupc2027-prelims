//////////////////////////////////////////////////////////////gai i128
#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using i128=__int128;
ll T;
struct Node{
	i128 x,y;
}a[3],b[3];
pair<pair<i128,i128>,pair<i128,i128> > stk[10005];
ll topstk;
Node p0[10005];
set<pair<pair<i128,i128>,pair<i128,i128> > > vst;
void dfs(Node p[3]){
	// cerr<<p[0].x<<","<<p[0].y<<"  "<<p[1].x<<","<<p[1].y<<"  "<<p[2].x<<","<<p[2].y<<"\n";//
	pair<pair<i128,i128>,pair<i128,i128> > nd;
	nd.first.first=p[1].x-p[0].x;
	nd.first.second=p[1].y-p[0].y;
	nd.second.first=p[2].x-p[0].x;
	nd.second.second=p[2].y-p[0].y;
	if(vst.count(nd))return;
	vst.insert(nd);
	stk[++topstk]=nd;
	p0[topstk]=p[0];
	Node np[3];
	for(ll i=0;i<=2;++i){
		for(ll j=0;j<=2;++j)np[j]=p[j];
		np[i].x=0;
		np[i].y=0;
		for(ll j=0;j<=2;++j){
			if(i==j){
				np[i].x-=p[j].x;
				np[i].y-=p[j].y;
			}
			else{
				np[i].x+=p[j].x;
				np[i].y+=p[j].y;
			}
		}
		dfs(np);
	}
}
bool yessss;
void solve(){
	for(ll i=0;i<=2;++i){
		ll x,y;
		cin>>x>>y;
		a[i].x=x;
		a[i].y=y;
	}
	for(ll i=0;i<=2;++i){
		ll x,y;
		cin>>x>>y;
		b[i].x=x;
		b[i].y=y;
	}
	topstk=0;
	vst.clear();
	dfs(a);
	//cerr<<"topstk="<<topstk<<"\n";//
	pair<pair<i128,i128>,pair<i128,i128> > nd;
	nd.first.first=b[1].x-b[0].x;
	nd.first.second=b[1].y-b[0].y;
	nd.second.first=b[2].x-b[0].x;
	nd.second.second=b[2].y-b[0].y;
	if(!vst.count(nd)){
		cout<<"No\n";
		return;
	}
	for(ll i=1;i<=topstk;++i){
		if(stk[i].first.first==nd.first.first&&stk[i].first.second==nd.first.second&&stk[i].second.first==nd.second.first&&stk[i].second.second==nd.second.second){
			a[0]=p0[i];
			a[1].x=a[0].x+nd.first.first;
			a[1].y=a[0].y+nd.first.second;
			a[2].x=a[0].x+nd.second.first;
			a[2].y=a[0].y+nd.second.second;
			break;
		}
	}
	// cerr<<"a0:"<<a[0].x<<" "<<a[0].y<<"\n";
	// cerr<<"a1:"<<a[1].x<<" "<<a[1].y<<"\n";
	// cerr<<"a2:"<<a[2].x<<" "<<a[2].y<<"\n";
	// cerr<<"b0:"<<b[0].x<<" "<<b[0].y<<"\n";
	// cerr<<"b1:"<<b[1].x<<" "<<b[1].y<<"\n";
	// cerr<<"b2:"<<b[2].x<<" "<<b[2].y<<"\n";
	i128 dx1=(a[1].x-a[0].x)*3;
	i128 dy1=(a[1].y-a[0].y)*3;
	i128 dx2=(a[2].x+a[1].x-a[0].x*2);
	i128 dy2=(a[2].y+a[1].y-a[0].y*2);
	i128 nx1=b[0].x-a[0].x;
	i128 nx2=b[0].y-a[0].y;
	// cerr<<dx1<<" "<<dy1<<" "<<dx2<<" "<<dy2<<" "<<nx1<<" "<<nx2<<"\n";
	// cerr<<(nx1*dy1-nx2*dx1)<<" "<<(dx2*dy1-dy2*dx1)<<"\n";
	if(dy1==0){
		if(nx2%dy2==0){
			i128 k2=nx2/dy2;
			if((nx1-k2*dx2)%dx1==0){
				cout<<"Yes\n";
			}else{
				cout<<"No\n";
			}
		}else{
			cout<<"No\n";
		}
		return;
	}
	// if(dx1==0){
	// 	if(nx2%dx2==0){
	// 		i128 k2=nx1/dx2;
	// 		if((nx2-k2*dy2)%dy1==0){
	// 			cout<<"Yes\n";
	// 		}else{
	// 			cout<<"No\n";
	// 		}
	// 	}else{
	// 		cout<<"No\n";
	// 	}
	// 	return;
	// }
	// if(dy2==0){
	// 	if(nx2%dy1==0){
	// 		i128 k1=nx2/dy1;
	// 		if((nx1-k1*dx1)%dx2==0){
	// 			cout<<"Yes\n";
	// 		}else{
	// 			cout<<"No\n";
	// 		}
	// 	}else{
	// 		cout<<"No\n";
	// 	}
	// 	return;
	// }
	// if(dx2==0){
	// 	if(nx1%dx1==0){
	// 		i128 k1=nx1/dx1;
	// 		if((nx2-k1*dy1)%dy2==0){
	// 			cout<<"Yes\n";
	// 		}else{
	// 			cout<<"No\n";
	// 		}
	// 	}else{
	// 		cout<<"No\n";
	// 	}
	// 	return;
	// }
	if((dx2*dy1-dy2*dx1)==0){
		assert(false);
		return;
	}
	if((nx1*dy1-nx2*dx1)%(dx2*dy1-dy2*dx1)==0){
		i128 k2=(nx1*dy1-nx2*dx1)/(dx2*dy1-dy2*dx1);
		if((dx1==0||(nx1-dx2*k2)%dx1==0)&&(dy1==0||(nx2-dy2*k2)%dy1==0)){
			cout<<"Yes\n";
		}else{
			cout<<"No\n";
		}
	}else{
		cout<<"No\n";
	}
}//////////////////////////////////////////////////////////////gai i128
int main(){
	/*ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);*/
	// srand(time(0));
	cin>>T;
	while(T--){
		solve();
	}
	return 0;
}
