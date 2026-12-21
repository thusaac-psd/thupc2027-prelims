#include<bits/stdc++.h>
#define ll long long
#define rep(i,s,e) for(int i=(s);i<=(e);i++)
#define dep(i,s,e) for(int i=(s);i>=(e);i--)
#define pii pair<int,int>
#define pb push_back
using namespace std;
const int maxn=1e5+10;
ll x[4],y[4],u[4],v[4],dx[4],dy[4],Dx[4],Dy[4];
ll gcd(ll a,ll b,ll &x,ll &y){
    if(b==0) return x=1,y=0,a;
    ll d=gcd(b,a%b,x,y);
    ll t=x;
    x=y;
    y=t-a/b*y;
    return d;
}
void solve(){
    rep(i,1,3) cin>>x[i]>>y[i];
    rep(i,1,3) cin>>u[i]>>v[i];
    rep(i,1,3) dx[i]=x[i%3+1]-x[i],dy[i]=y[i%3+1]-y[i];
    rep(i,1,3) Dx[i]=u[i%3+1]-u[i],Dy[i]=v[i%3+1]-v[i];
    bool fg=0;
    rep(i,1,3){
        if(Dx[1]==dx[i]&&Dy[1]==dy[i]){
            rep(j,1,3) if(i!=j){
                if(Dx[2]==dx[j]&&Dy[2]==dy[j]) fg=1;
            }
        }
    }
    if(!fg){
        cout<<"No\n";
        return;
    }
    ll a=dx[1],b=dx[2],c=dy[1],d=dy[2],e=u[1]-x[1],f=v[1]-y[1],X,Y;
    if((b*c-a*d)!=0&&((c*e-a*f)%(b*c-a*d))==0){
        Y=(c*e-a*f)/(b*c-a*d);
        if(a!=0&&(e-b*Y)%a==0){
            X=(e-b*Y)/(a);
            if(((X+Y)%3+3)%3==0){
                cout<<"Yes\n";
                return;                
            }
        }else if(a==0&&(e-b*Y)==0){
            if(c==0&&(f-d*Y)==0){
                cout<<"Yes\n";
                return;
            }else if(c!=0){
                X=(f-d*Y)/c;
                if(((X+Y)%3+3)%3==0){
                    cout<<"Yes\n";
                    return;                
                }
            }   
        }
    }else if((b*c-a*d)==0&&(c*e-a*f)==0){
        ll d=gcd(a,b,X,Y);
        if(d!=0&&e%d==0){
            X*=e/d;
            Y*=e/d;
            if(((X+Y)%3+3)%3==0){
                cout<<"Yes\n";
                return;                
            }
        }else if(e==0&&d==0){
            cout<<"Yes\n";
            return;            
        }

    }
    cout<<"No\n";
    return;
}
int T;
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
    cin>>T;
    while(T--) solve();
	return 0;
}
