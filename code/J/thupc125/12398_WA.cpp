#include<stdio.h>
#include<algorithm>
#include<vector>
constexpr int N{300000},L{15};
int prev[2][2][L+1][(1<<L)+5];
int pos[2][2][L+1][(1<<L)+5];
int step[2][2][L+1][(1<<L)+5];
int que[(1<<L)+5];
constexpr int find_prev(const int &l,const int &x,const int &i) {
    for(int j=i-1;j!=-1;j--) {
        if((x>>j&1)==(x>>i&1)) {
            return j;
        }
    }
    return -1;
}
constexpr int find_next(const int &l,const int &x,const int &i) {
    for(int j=i+1;j!=l;j++) {
        if((x>>j&1)==(x>>i&1)) {
            return j;
        }
    }
    return -1;
}
void initialize() {
    for(int vl=0;vl!=2;vl++) {
        for(int vr=0;vr!=2;vr++) {
            for(int l=1;l<=L;l++) {
                std::fill(prev[vl][vr][l],prev[vl][vr][l]+(1<<l),-1);
                int qb{0},qe{1};
                prev[vl][vr][l][0]=0;
                pos[vl][vr][l][0]=-1;
                step[vl][vr][l][0]=0;
                que[0]=0;
                while(qb!=qe) {
                    int x{que[qb++]};
                    for(int i=0;i!=l;i++) {
                        int nx{x};
                        nx^=1<<i;
                        int err{0};
                        int temp{find_prev(l,x,i)};
                        if(temp!=-1) {
                            nx^=1<<temp;
                        }
                        else if(vl==0) {
                            err=1;
                        }
                        temp=find_next(l,x,i);
                        if(temp!=-1) {
                            nx^=1<<temp;
                        }
                        else if(vr==0) {
                            err=1;
                        }
                        if(err==0&&prev[vl][vr][l][nx]==-1) {
                            prev[vl][vr][l][nx]=x;
                            pos[vl][vr][l][nx]=i;
                            step[vl][vr][l][nx]=step[vl][vr][l][x]+1;
                            que[qe++]=nx;
                        }
                    }
                }
            }
        }
    }
}
char str[N+5];
void solve() {
    int n;
    scanf("%d",&n);
    scanf("%s",str+1);
    if(n<=L) {
        int val{0};
        for(int i=1;i<=n;i++) {
            val^=str[i]-'0'<<i-1;
        }
        if(prev[1][1][n][val]==-1||step[1][1][n][val]>=n) {
            puts("-1");
            return;
        }
        std::vector<int> ans;
        while(val!=0) {
            ans.emplace_back(1+pos[1][1][n][val]);
            val=prev[1][1][n][val];
        }
        std::reverse(ans.begin(),ans.end());
        printf("%d\n",int(ans.size()));
        for(int i=0;i!=ans.size();i++) {
            printf("%d%c",ans[i],i+1==ans.size()?'\n':' ');
        }
        if(ans.empty()) {
            puts("");
        }
        return;
    }
    std::vector<int> ans;
    int mid{-1};
    if(mid==-1) {
        for(int i=2;i<=n-1;i++) {
            if(str[i-1]==str[i]&&str[i]==str[i+1]) {
                mid=i;
                break;
            }
        }
    }
    if(mid==-1&&str[1]==str[2]) {
        mid=1;
    }
    if(mid==-1&&str[n-1]==str[n]) {
        mid=n;
    }
    // fprintf(stderr,"mid = %d\n",mid);
    auto check{[&](const int &l,const int &r,const int &c)->bool {
        // fprintf(stderr,"check %d %d %d\n",l,r,c);
        int val{0};
        for(int i=l;i<=r;i++) {
            val^=str[i]-'0'<<i-l;
        }
        if(prev[l==1][r==n][r-l+1][val]==-1||step[l==1][r==n][r-l+1][val]>c) {
            return false;
        }
        while(val!=0) {
            ans.emplace_back(l+pos[l==1][r==n][r-l+1][val]);
            val=prev[l==1][r==n][r-l+1][val];
        }
        for(int i=l;i<=r;i++) {
            str[i]='0';
        }
        return true;
    }};
    if(mid<=L>>1) {
        for(int j=mid+1;j<=L;j++) {
            if(check(1,j,j-1)) {
                break;
            }
        }
    }
    else if(mid>=n-(L>>1)+1) {
        for(int j=mid-1;j>=1;j--) {
            if(check(j,n,n-j)) {
                break;
            }
        }
    }
    else {
        check(mid-1,mid+1,1);
    }
    for(int i=mid+2;i<=n;i++) {
        if(str[i]=='1'||n-i+3<=L) {
            for(int j=(n-i+3<=L?n:i);j-i+3<=L&&j<=n;j++) {
                if(check(i-2,j,j-i+1)) {
                    break;
                }
            }
        }
    }
    for(int i=mid-2;i>=1;i--) {
        if(str[i]=='1'||i+2<=L) {
            for(int j=(i+2<=L?1:i);i-j+3<=L&&j>=1;j--) {
                if(check(j,i+2,i-j+1)) {
                    break;
                }
            }
        }
    }
    // fprintf(stderr,"%s\n",str+1);
    printf("%d\n",int(ans.size()));
    std::reverse(ans.begin(),ans.end());
    for(int i=0;i!=ans.size();i++) {
        printf("%d%c",ans[i],i+1==ans.size()?'\n':' ');
    }
}
int main() {
    initialize();
    int t;
    scanf("%d",&t);
    while(t--) {
        solve();
    }
    return 0;
}