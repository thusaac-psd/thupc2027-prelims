#include <bits/stdc++.h>
#define In(x) freopen(x".in","r",stdin)
#define Out(x) freopen(x".out","w",stdout)
#define File(x) (In(x),Out(x))
using namespace std;
typedef long long ll;
struct Pos{
	ll x,y,id;
	inline void init(int op){cin>>x>>y;id=op;}
	friend bool operator < (Pos A,Pos B){
		if(A.y!=B.y)return A.y<B.y;
		return A.x<B.x;
	}
}p[3],q[3],pp[3],qq[3];
struct Dire{
	ll tx,ty;
}dir[2];
int di; 
void cal()
{
	if(pp[0].x==pp[1].x)
	{
		di=(pp[2].x<pp[0].x?1:0);
		return;
	}
	double num=1.0*(pp[1].y-pp[0].y)/(pp[1].x-pp[0].x);
	double num2=pp[0].y-num*pp[0].x;
	if(num>0)
	{
		di=(pp[2].x*num+num2<pp[2].y?1:0);
	}
	else
	{
		di=(pp[2].x*num+num2<pp[2].y?0:1);
	}
}
inline void solve(){
	for(int i=0;i<3;i++)p[i].init(i),pp[i]=p[i];
	for(int i=0;i<3;i++)q[i].init(i),qq[i]=q[i];
	sort(pp,pp+3),sort(qq,qq+3);
	ll dx=qq[0].x-pp[0].x,dy=qq[0].y-pp[0].y;
	int flg=1;
	for(int i=1;i<3;i++){
		ll tmpdx=qq[i].x-pp[i].x,tmpdy=qq[i].y-pp[i].y;
		if(dx!=tmpdx||dy!=tmpdy){
			flg=0;
			break;
		}
	}
	if(!flg){
		flg=2;
		pp[0].x=pp[1].x+pp[2].x-pp[0].x;
		pp[0].y=pp[1].y+pp[2].y-pp[0].y;
		sort(pp,pp+3);dx=qq[0].x-pp[0].x,dy=qq[0].y-pp[0].y;
		for(int i=1;i<3;i++){
			ll tmpdx=qq[i].x-pp[i].x,tmpdy=qq[i].y-pp[i].y;
			if(dx!=tmpdx||dy!=tmpdy){
				flg=0;
				break;
			}
		}	
	}
	if(!flg){
		cout<<"No\n";
		return ;
	}
	dir[0].tx=pp[1].x-pp[0].x;
	dir[0].ty=pp[1].y-pp[0].y;
	dir[1].tx=pp[2].x-pp[0].x;
	dir[1].ty=pp[2].y-pp[0].y;
	__int128 k2=((__int128)qq[0].y*dir[0].tx-(__int128)qq[0].x*dir[0].ty+(__int128)dir[0].ty*pp[0].x-(__int128)dir[0].tx*pp[0].y)/((__int128)dir[1].ty*dir[0].tx-(__int128)dir[0].ty*dir[1].tx);
	if(k2*((__int128)dir[1].ty*dir[0].tx-(__int128)dir[0].ty*dir[1].tx)!=(__int128)qq[0].y*dir[0].tx-(__int128)qq[0].x*dir[0].ty+(__int128)dir[0].ty*pp[0].x-(__int128)dir[0].tx*pp[0].y){
		cout<<"No\n";
		return ;
	}
	__int128 k1=((__int128)qq[0].x-(__int128)pp[0].x-(__int128)dir[1].tx*k2)/((__int128)dir[0].tx);
	if(k1*((__int128)dir[0].tx)!=((__int128)qq[0].x-(__int128)pp[0].x-(__int128)dir[1].tx*k2)){
		cout<<"No\n";
		return ;
	}
	ll g;
	if(flg==1)g=k2+k1;
	else g=-k2-k1;
	g=(g%3+3)%3;
	cal();
	for(int i=1;i<=g;i++)
	{
		if(di==0)
		{
			Pos tmp=pp[2];
			pp[2]=pp[1];
			pp[1]=pp[0];
			pp[0]=tmp;
		}
		else
		{
			Pos tmp=pp[0];
			pp[0]=pp[1];
			pp[1]=pp[2];
			pp[2]=tmp;
		}
	}
	// for(int i=0;i<3;i++)cout<<pp[i].x<<" "<<pp[i].y<<" ";
	// cout<<"\n";
	// for(int i=0;i<3;i++)cout<<qq[i].x<<" "<<qq[i].y<<" ";
	// cout<<"\n";
	if(pp[1].id==qq[1].id&&pp[2].id==qq[2].id&&pp[0].id==qq[0].id)cout<<"Yes\n";
	else cout<<"No\n";
	// cout<<(ll)k1<<" "<<(ll)k2<<'\n';
	// cout<<g<<'\n';
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int T;cin>>T;
	while(T--)solve();
	return 0;
}

