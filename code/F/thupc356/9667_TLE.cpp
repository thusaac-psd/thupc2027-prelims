#include<bits/stdc++.h>
using namespace std;
#define pb push_back
#define ll long long
#define fi first
#define se second
const int MAXN=200010,MAXX=65;
const ll inf = 1e18;
struct node{
    int x,a,b;
    bool operator<(const node& p) const {
        if (x==p.x){
            if (a==p.a) return b<p.b;
            else return a<p.a;
        }
        return x<p.x;
    } 
    bool operator==(const node& p) const {
        return x==p.x&&a==p.a&&b==p.b;
    } 
};
namespace std {
	template<> struct hash<node> {
		size_t operator()(const node& p) const {
			return std::hash<int>{}(p.x) ^ std::hash<int>{}(p.a)^ std::hash<int>{}(p.b);
		}
	};
}
unordered_map<node,int> s;
ll T,n,a[MAXN],k[MAXX][MAXX],mina,sum;
vector<int> g[MAXX][MAXX];
int fans,fout[MAXN],fout1[MAXN],fout2[MAXN],fout3[MAXN];
bool dfs(node p){
    if (!p.x) return 1;
    if (p.a<0||p.b<0) return 0;
    if (s.find(p)!=s.end()) return 1;
    if (k[p.a][p.b]>=p.x) return 1;
    for (int i=0;i<=p.x-k[p.a][p.b];i++){
        if (dfs(node{i*2,p.a-1,p.b})&&dfs(node{(p.x-k[p.a][p.b]-i)*3,p.a,p.b-1})){
            s[p]=i;
            return 1;
        }
    }
    return 0;
}
vector<int> out(node p){
    int x=s[p];
    vector<int> t={};
    vector<int> t2;
    vector<int> t3;
    if (p.x<=k[p.a][p.b]){
        for (int i=0;i<p.x;i++){
            t.push_back(g[p.a][p.b].back());
            g[p.a][p.b].pop_back();
        }
        sort(t.begin(),t.end());
        return t;
    }
    for (int i=0;i<k[p.a][p.b];i++){
        t.push_back(g[p.a][p.b].back());
        g[p.a][p.b].pop_back();
    }
    if (x!=0){
        t2=out(node{x*2,p.a-1,p.b});
    }
    if (p.x-k[p.a][p.b]-x!=0){
        t3=out(node{(p.x-k[p.a][p.b]-x)*3,p.a,p.b-1});
    }
    for (int i=0;i<t2.size()/2;i++){
        ++fans;
        fout[fans]=2; fout1[fans]=t2[i*2]; fout2[fans]=t2[i*2+1];
        t.push_back(t2[i*2]);
    }
    for (int i=0;i<t3.size()/3;i++){
        ++fans;
        fout[fans]=3; fout1[fans]=t3[i*3]; fout2[fans]=t3[i*3+1]; fout3[fans]=t3[i*3+2];
        t.push_back(t3[i*3]);
    }
    sort(t.begin(),t.end());
    return t;
}
int main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin>>T;
    while (T--){
        cin>>n; mina=inf; sum=0; s.clear();
        for (int i=0;i<=64;i++) for (int j=0;j<=60;j++) k[i][j]=0,g[i][j].clear();
        for (int i=1;i<=n;i++) cin>>a[i];
        for (int i=1;i<=n;i++) {
            mina=min(mina,a[i]),sum+=a[i];
        }
        bool ok=1;
        for (int i=1;i<=n;i++) if (a[i]%mina) ok=0;
        for (int i=1;i<=n;i++) a[i]/=mina; sum/=mina;

        for (int i=1;i<=n;i++){
            int cnt2=0,cnt3=0;
            while (a[i]%2==0) a[i]/=2,cnt2++;
            while (a[i]%3==0) a[i]/=3,cnt3++;
            if (a[i]!=1) {
                ok=0;
                break;
            }
            k[cnt2][cnt3]++;
            g[cnt2][cnt3].push_back(i);
        }
        ll cnt2=0,cnt3=0;
        while (sum%2==0) sum/=2,cnt2++;
        while (sum%3==0) sum/=3,cnt3++;
        if (sum!=1) ok=0;
        if (!ok) {
            cout<<"NO\n";
            continue;
        }
        if (dfs(node{1,cnt2,cnt3})){
            cout<<"YES\n";
            out(node{1,cnt2,cnt3});
            cout<<fans<<'\n';
            for (int i=1;i<=fans;i++){
                if (fout[i]==2){
                    cout<<2<<" "<<fout1[i]<<" "<<fout2[i]<<'\n';
                }
                else{
                    cout<<3<<" "<<fout1[i]<<" "<<fout2[i]<<" "<<fout3[i]<<'\n';
                }
            }
        }
        else{
            cout<<"NO\n";
            continue;
        }
    }
	return 0;
}