#include<bits/stdc++.h>
using namespace std;
#define ll long long
typedef pair<int,int> pii;
#define pb emplace_back

int T;

ll p[4][3],q[4][3];

ll a[3],b[3];

ll r[4][3];

ll x;

int main(){
	//freopen(".in","r",stdin);
	//freopen(".out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
    cin>>T;
    while(T--){
        for(int i=1;i<=3;i++) for(int j=1;j<=2;j++) cin>>x,p[i][j]=x;
        for(int i=1;i<=3;i++) for(int j=1;j<=2;j++) cin>>x,q[i][j]=x;
        for(int j=1;j<=2;j++){
            a[j]=p[2][j]-p[1][j];
            b[j]=p[3][j]-p[1][j];
        }
        ll d=a[1]*b[2]-a[2]*b[1];
        bool f=1;
        for(int i=1;i<=3;i++){
            ll u=q[i][1]-p[1][1];
            ll v=q[i][2]-p[1][2];
            ll xx=u*b[2]-v*b[1];
            ll yy=a[1]*v-a[2]*u;
            if(xx%d||yy%d){
                f=0;
                break;
            }
            r[i][1]=xx/d;
            r[i][2]=yy/d;
            if(((r[i][1]-r[i][2])%3+3)%3!=i-1){
                f=0;
                break;
            }
        }
        if(f){
            for(int i=1;i<=3;i++){
                int j=i%3+1;
                ll u=r[i][1]-r[j][1];
                ll v=r[i][2]-r[j][2];
                if(u<0){
					u=-u;
					v=-v;
				}
                if(!((u==0&&(v==1||v==-1))||(u==1&&(v==0||v==-1)))) f=0;
            }
        }
        cout<<(f?"Yes":"No")<<endl;
    }
    return 0;
}