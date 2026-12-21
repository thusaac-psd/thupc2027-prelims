#include <bits/stdc++.h>
#define int long long
#define sor(i, l, r) for (int i = (l); i <= (r); ++i)
#define sir(i, l, r) for (int i = (l); i < (r); ++i)
#define ros(i, r, l) for (int i = (r); i >= (l); --i)
using namespace std;
namespace Eaux {
    constexpr const int P = 998244353;
    int T;
    void work() {
        cin>>T;
        while(T--){
            pair<int,int> a[3],b[3];
            sor(i,0,2) cin>>a[i].first>>a[i].second;
            sor(i,0,2) cin>>b[i].first>>b[i].second;
            
            int a1=a[1].first-a[0].first;
            int a2=a[1].second-a[0].second;
            int b1=a[2].first-a[0].first;
            int b2=a[2].second-a[0].second;
            int aa1=b[1].first-b[0].first;
            int aa2=b[1].second-b[0].second;
            int ba1=b[2].first-b[0].first;
            int ba2=b[2].second-b[0].second;
            int det=b1*a2-a1*b2;
            //cout<<det<<endl;
            int c1=b[0].first-a[0].first;
            int c2=b[0].second-a[0].second;
            if((c1*b2-b1*c2)%det==0&&(a1*c2-c1*a2)%det==0){
                int x0=(c1*b2-b1*c2)/det,y0=(a1*c2-c1*a2)/det;
                //cout<<x0<<" "<<y0<<"\n";
                if((y0-x0)%3){
                    cout<<"No\n";
                    continue;
                }
                c1=b[1].first-a[0].first;
                c2=b[1].second-a[0].second;
                if((c1*b2-b1*c2)%det==0&&(a1*c2-c1*a2)%det==0){
                    x0=(c1*b2-b1*c2)/det,y0=(a1*c2-c1*a2)/det;
                    //cout<<x0<<" "<<y0<<"\n";
                    if(((y0-x0)%3+3)%3!=1){
                        cout<<"No\n";
                        continue;
                    }   
                    c1=b[2].first-a[0].first;
                    c2=b[2].second-a[0].second;
                    if((c1*b2-b1*c2)%det==0&&(a1*c2-c1*a2)%det==0){
                        x0=(c1*b2-b1*c2)/det,y0=(a1*c2-c1*a2)/det;
                        //cout<<x0<<" "<<y0<<"\n";
                        if(((y0-x0)%3+3)%3!=2){
                            cout<<"No\n";
                            continue;
                        }   
                        if((aa1==a1&&aa2==a2&&ba1==b1&&ba2==b2)||(aa1==-b1&&aa2==-b2&&ba1==-a1&&ba2==-a2)){
                            cout<<"Yes\n";
                            continue;
                        }      
                        else{
                            cout<<"No\n";
                            continue;
                        }
                    }   
                    else{
                        cout<<"No\n";
                        continue;
                    }                 
                }
                else{
                    cout<<"No\n";
                    continue;
                }
            }
            else cout<<"No\n";
        }
    }
}
void file(const string &s) {
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w", stdout);
}
signed main() {
    // file("test");
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    return Eaux::work(), 0;
}
