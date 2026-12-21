#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#define ll long long 
#define R(a,b,c) for(ll a=b;a<=c;a++)
#define E(a,b,c) for(ll a=b;a>=c;a--)
using namespace std;
ll a[200025]; 
ll s[125][125]; 
queue<ll> tt[125][125];
struct node{
	ll a=0,b=0,c=0;
};
vector<node> op;
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	ll T;
	cin>>T;
	while(T--){
		op.clear();
		ll n;
		cin>>n;
		R(i,1,n)cin>>a[i];
		R(i,1,40)R(j,1,60)s[i][j]=0;
		R(i,1,40)R(j,1,60)while(tt[i][j].size())tt[i][j].pop();
		ll lst=0;
		bool y=0;
		ll mx=0,my=0;
		R(i,1,n){
			ll x=0,y=0;
			ll nw=a[i];
			while(nw%3==0){
				x++;
				nw/=3;
			}
			while(nw%2==0){
				y++;
				nw/=2;
			}
			mx=max(mx,x);
			my=max(my,y);
			if(lst&&nw!=lst){
				y=1;
				cout<<"No\n";
				break;
			}
			s[x][y]++;
			tt[x][y].push(i);
		}
		if(y)continue;
		R(i,1,mx-1){
			E(j,my,1){
				while(s[i][j]>=3){
					s[i][j]-=3;
					node nw;
					nw.a=tt[i][j].front();
					tt[i][j].pop();
					nw.b=tt[i][j].front();
					tt[i][j].pop();
					nw.c=tt[i][j].front();
					tt[i][j].pop();
					s[i+1][j]++;
					tt[i+1][j].push(min(nw.a,min(nw.b,nw.c)));
					op.push_back(nw);
				}
				if(s[i][j]){
					while(s[i][j]<3){
						R(k,1,j-1){
							if(s[i][k]>=2){
								s[i][k]-=2;
								node nw;
								nw.a=tt[i][k].front();
								tt[i][k].pop();
								nw.b=tt[i][k].front();
								tt[i][k].pop();
								tt[i][k+1].push(min(nw.a,nw.b));
								s[i][k+1]++;
							}
							else{
								y=1;
								cout<<"No\n";
								break;
							}
						} 
						if(y)break;
						s[i][j]-=3;
						node nw;
						nw.a=tt[i][j].front();
						tt[i][j].pop();
						nw.b=tt[i][j].front();
						tt[i][j].pop();
						nw.c=tt[i][j].front();
						tt[i][j].pop();
						s[i+1][j]++;
						tt[i+1][j].push(min(nw.a,min(nw.b,nw.c)));
						op.push_back(nw);
					} 
				}
				if(y)break;
			}
			if(y)break;
		}
		if(y)continue;
		ll i=mx;
		R(j,1,my-1){
			if(s[i][j]>=2){
				s[i][j]-=2;
				node nw;
				nw.a=tt[i][j].front();
				tt[i][j].pop();
				nw.b=tt[i][j].front();
				tt[i][j].pop();
				tt[i][j+1].push(min(nw.a,nw.b));
				s[i][j+1]++;
			}
			else{
				y=1;
				cout<<"No\n";
				break;
			}
		} 
		if(y)continue;
		while(s[mx][my]%2==0){
			while(s[mx][my]){
				s[mx][my+1]++;
				s[mx][my]--;
				s[mx][my]--;
			}
		}
	}
	return 0;
}