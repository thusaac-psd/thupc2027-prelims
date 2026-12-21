#include<bits/stdc++.h>
using namespace std;
#define ll long long
typedef pair<int,int> pii;
#define pb emplace_back

int T;

ll a[200005];

int c[75][75],f[75][75],h[75][75];

int nxt[200005];

int ans[200005][5];

int main(){
    //freopen(".in","r",stdin);
	//freopen(".out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
    cin>>T;
    while(T--){
        int n,p=1,q=1,m=0;
        cin>>n;
        ll s=0;
        for(int i=1;i<=n;i++){
        	cin>>a[i];
			s+=a[i];
		}
        while(s%2==0){
        	s/=2;
			p++;
		}
        while(s%3==0){
        	s/=3;
			q++;
		}
        memset(c,0,sizeof(c));
        memset(f,0,sizeof(f));
        memset(h,0,sizeof(h));
        bool fl=1;
        for(int i=1;i<=n;i++){
            int x=1,y=1;
            while(a[i]%2==0){
            	a[i]/=2;
				x++;
			}
            while(a[i]%3==0){
            	a[i]/=3;
				y++;
			}
            if(a[i]!=s||x>p||y>q){
                fl=0;
                break;
            }
            c[x][y]++;
            nxt[i]=h[x][y];
            h[x][y]=i;
        }
        for(int i=p;i>=1&&fl;i--){
            int r=0;
            for(int j=1;j<=q;j++){
                int d=2*f[i+1][j]+(i==p&&j==q)-c[i][j]-r;
                int x=max(d,0);
                x+=((d-x)%3+3)%3;
                f[i][j]=x;
                r=(x-d)/3;
                if(x>n||(i==1&&x)||(j==q&&r)){
                    fl=0;
                    break;
                }
            }
        }
        if(!fl){
            cout<<"No\n";
            continue;
        }
        for(int i=1;i<=p;i++){
            for(int j=1;j<=q;j++){
                if(i==p&&j==q) continue;
                int k=f[i+1][j];
                while(h[i][j]){
                    int d=(k>0?2:3);
					int mn=n+1;
                    if(k) k--;
                    ans[++m][1]=d;
                    for(int t=1;t<=d;t++){
                        int x=h[i][j];
                        h[i][j]=nxt[x];
                        ans[m][t+1]=x;
                        mn=min(mn,x);
                    }
                    int x=i+(d==2);
					int y=j+(d==3);
                    nxt[mn]=h[x][y];
                    h[x][y]=mn;
                }
            }
        }
        cout<<"Yes\n"<<m<<endl;
		for(int i=1;i<=m;i++){
		    sort(ans[i]+2,ans[i]+2+ans[i][1]);
		    cout<<ans[i][1];
		    for(int j=1;j<=ans[i][1];j++)
		        cout<<' '<<ans[i][j+1];
		    cout<<endl;
		}
    }
    return 0;
}