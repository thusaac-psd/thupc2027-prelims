#include<bits/stdc++.h>
using namespace std;
const int N=300010;
int n;
int a[N];
vector<int> ans;
bool mi;
void op(int x,int y,int z){
    ans.push_back(y);
    if(~x)a[x]^=1;
    a[y]^=1;
    if(~z)a[z]^=1;
}
void Solve(){
    ans.clear();
    cin>>n;
    string s;
    cin>>s;
    for(int i=1;i<=n;++i){
        a[i]=s[i-1]-'0';
    }
    a[n+1]=a[n+2]=a[n+3]=0;
    int ok=0;
    if(a[1]==a[2]||a[n]==a[n-1])ok=1;
    for(int i=2;i<n;++i){
        if(a[i-1]==a[i]&&a[i]==a[i+1])ok=1;
    }
    if(!ok){
        cout<<-1<<'\n';
        return;
    }
    mi=false;
    int L,R;
    if(a[n]==a[n-1]){
        mi=true;
        reverse(a+1,a+n+1);
    }
    if(a[1]==a[2]){
        if(a[2]==a[3]){
            if(a[1]){
                op(1,2,3);
            }
            L=1,R=3;
        }
        else{
            if(a[1]){
                op(-1,1,2);
                L=1,R=3;
            }
            else{
                L=1,R=2;
            }
        }
    }
    else{
        for(int i=2;i<n;++i){
            if(a[i-1]==a[i]&&a[i]==a[i+1]){
                if(a[i]){
                    op(i-1,i,i+1);
                }
                L=i-1,R=i+1;
                break;
            }
        }
    }
    while(L!=1&&R!=n){
        //cerr<<" ?? "<<L<<" "<<R<<endl;
        if(!a[L-1]){
            --L;
            continue;
        }
       // cerr<<" --- "<<a[L-1]<<endl;
        if(R<n&&!a[R+1]){
            ++R;
            continue;
        }
        if(a[R+1]&&a[R+2]&&a[R+3]){
            op(R+1,R+2,R+3);
            continue;
        }
        //cerr<<" --- "<<a[L-1]<<endl;
        if(L>=4&&a[L-1]&&a[L-2]&&a[L-3]){
            op(L-3,L-2,L-1);
        }
        else if(L==3&&a[1]&&a[2]){
            op(-1,1,2);
        }
        else if(L==2&&a[1]){
            if(a[R+1]&&a[R+2]){
                op(2,3,R);
                op(R,R+1,R+2);
                op(1,2,3);
            }
            else{
                op(2,R-1,R);
                op(R-1,R,R+1);
                op(-1,1,2);
            }
        }
        else if(a[L-1]&&a[L-2]){
            op(L,R-1,R);
            op(L-2,L-1,L);
        }
        else if(a[L-1]){
            op(L,L+1,R);
            op(L-1,L,L+1);
        }
        else{
            assert(false);
        }
    }
    if(R==n){
        mi^=1;
        for(auto &x:ans){
            x=n-x+1;
        }
        reverse(a+1,a+n+1);
        L=n-L+1;
        R=n-R+1;
        swap(L,R);
    }
    while(R!=n){
        if(!a[R+1]){
            ++R;
            continue;
        }
        if(a[R+1]&&a[R+2]&&a[R+3]){
            op(R+1,R+2,R+3);
            continue;
        }
        if(a[R+1]&&a[R+2]){
            if(R>=3){
                op(1,2,R);
                op(R,R+1,R+2);
                op(-1,1,2);
            }
            else{
                op(-1,1,2);
                op(-1,3,4);
                op(-1,1,2);
            }
        }
        else{
            op(-1,R-1,R);
            op(R-1,R,R+1);
        }
    }
    // for(int i=1;i<=n;++i){
    //     cerr<<" "<<a[i];
    // }
    // cerr<<endl;
    // for(int i=1;i<=n;++i){
    //     assert(!a[i]);
    // }
    //cerr<<endl;
    reverse(ans.begin(),ans.end());
    cout<<ans.size()<<'\n';
    if(mi){
        for(auto &x:ans){
            x=n-x+1;
        }
    }
    for(auto x:ans){
        cout<<x<<' ';
    }
    cout<<'\n';
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    cin>>T;
    while(T--)Solve();
    return 0;
}