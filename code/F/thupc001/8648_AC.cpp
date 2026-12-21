# include <bits/stdc++.h>
using namespace std;

int T,n,cnt[70][70];
long long a[200010];
vector<int> v[70][70];

struct Operation {
    int d,a,b,c;
    Operation() {}
    Operation(int _a,int _b) { d=2, a=_a, b=_b;}
    Operation(int _a,int _b,int _c) { d=3, a=_a, b=_b, c=_c;}
    void print_() {
        if (d==2) printf("2 %d %d",a,b);
        if (d==3) printf("3 %d %d %d",a,b,c);
    }
};
vector<Operation> ans;

void dou_(int x,int y) {
    int a,b;
    a=v[x][y].back(), v[x][y].pop_back();
    b=v[x][y].back(), v[x][y].pop_back();
    ans.push_back(Operation(a,b));
    v[x+1][y].push_back(min(a,b));
}
void tri_(int x,int y) {
    int a,b,c;
    a=v[x][y].back(), v[x][y].pop_back();
    b=v[x][y].back(), v[x][y].pop_back();
    c=v[x][y].back(), v[x][y].pop_back();
    ans.push_back(Operation(a,b,c));
    v[x][y+1].push_back(min({a,b,c}));
}

int main() {
    // freopen("in.in","r",stdin);
    // freopen("out.out","w",stdout);

    scanf("%d",&T);

    while (T--) {
        scanf("%d",&n);
        for (int i=1;i<=n;i++) scanf("%lld",&a[i]);

        long long D=0;
        for (int i=1;i<=n;i++) D=__gcd(D,a[i]);
        long long tot=0;
        for (int i=1;i<=n;i++) a[i]/=D, tot+=a[i];
        int ax=0,ay=0;
        while (tot%2==0) tot/=2, ax++;
        while (tot%3==0) tot/=3, ay++;
        if (tot!=1) { printf("No\n"); goto end;}
        for (int i=1;i<=n;i++) {
            int x=0,y=0;
            while (a[i]%2==0) a[i]/=2, x++;
            while (a[i]%3==0) a[i]/=3, y++;
            if (a[i]!=1) { printf("No\n"); goto end;}
            if (x>ax||y>ay) { printf("No\n"); goto end;}
            v[x][y].push_back(i);
        }
        for (int x=0;x<ax;x++) {
            long long ccnt=0;
            for (int y=ay;y>=0;y--) {
                cnt[x][y]=ccnt, ccnt*=3;
                if (ccnt>1e9) { printf("No\n"); goto end;}
                if (ccnt>(int)v[x][y].size()) ccnt-=v[x][y].size();
                else ccnt=(v[x][y].size()-ccnt)%2;
            }
            if (ccnt!=0) { printf("No\n"); goto end;}
            for (int y=0;y<=ay;y++) {
                for (int k=1;k<=cnt[x][y];k++) tri_(x,y);
                while (!v[x][y].empty()) dou_(x,y);
            }
        }
        for (int y=0;y<ay;y++) {
            if (v[ax][y].size()%3) { printf("No\n"); goto end;}
            while (!v[ax][y].empty()) tri_(ax,y);
        }
        if (v[ax][ay].empty()) { printf("No\n"); goto end;}
        printf("Yes\n%d\n",(int)ans.size());
        for (auto o : ans) o.print_(), printf("\n");

end:
        ans.clear();
        for (int x=0;x<=69;x++) for (int y=0;y<=69;y++) v[x][y].clear(), cnt[x][y]=0;
    }

    return 0;
}