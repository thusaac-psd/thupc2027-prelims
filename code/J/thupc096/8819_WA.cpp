#include <bits/stdc++.h>
#include <cassert>
using namespace std;
constexpr int Spp{1<<20},S2{1<<20};
char buf[Spp],*p1,*p2,buf2[S2],*l2=buf2,_st[22];
#define getchar() (p1==p2&&(p2=(p1=buf)+fread(buf,1,Spp,stdin),p1==p2)?EOF:*p1++)
#define putchar(c) (l2==buf2+S2&&(fwrite(buf2,1,S2,stdout),l2=buf2),*l2++=(c))
template <typename T>
void read(T &x) {
    cin>>x;
}
template <typename T,typename ...Args>
void read(T& x,Args&... args) {read(x);read(args...);}
template<typename T>
void write(T x,char c='\n') {
    if (x<0) putchar('-'),x*=-1;
    int tp=0;
    do _st[++tp]=x%10; while (x/=10);
    while (tp) putchar(_st[tp--]+'0');
    putchar(c);
}
struct OI{~OI(){fwrite(buf2,1,l2-buf2,stdout);}}oi;
int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    int T;read(T);
    while (T--) {
        int n;read(n);
        string s;read(s);
        for (char &c:s) c-='0';
        vector<int> ans;
        auto op{[&](int x,int y=-1,int z=-1){
            s[x]^=1;
            if (y!=-1) s[y]^=1;
            if (z!=-1) s[z]^=1;
            ans.push_back(x);
        }};
        bool rev{false};
        if (s[s.size()-1]==s[s.size()-2]) {
            rev=true;
            reverse(s.begin(),s.end());
        }
        if (s[0]!=s[1]) {
            for (int i{0};i+3<=s.size();++i)
                if (s[i]==s[i+1]&&s[i+1]==s[i+2]) {
                    if (s[i]) op(i+1,i,i+2);
                    for (int j{i-1};j>=0;--j) {
                        if (!s[j]) continue;
                        if (!j||!s[j-1]) {
                            op(j+2,j+1,i+2);
                            op(j+1,j,j+2);
                            --i;--j;
                            continue;
                        } if (!(j-1)||!s[j-2]) {
                            op(i+1,i+2,j+1);
                            i-=2;
                            op(j,j-1,j+1);
                            j-=2;
                            continue;
                        }
                        op(j-1,j,j-2);
                        j-=3;
                    }
                    break;
                }
            
        }
        if (s[0]==s[1]) {
            int i=2;
            if (s[0])
                if (s[2]) op(1,0,2),i=3;
                else op(0,1);
            while (i<s.size()) {
                if (!s[i]) {
                    ++i;
                    continue;
                }
                if (i+1==s.size()||!s[i+1]) {
                    op(i-2,i-1);
                    op(i-1,i-2,i);
                    ++i;
                    continue;
                }
                if (i+2==s.size()||!s[i+2]) {
                    if (i==2) {
                        op(0,1);
                        op(1,0,2);
                        i=3;
                        continue;
                    } else {
                        op(1,0,i-1);
                        op(0,1);
                        op(i,i-1,i+1);
                        i=i+2;
                        continue;
                    }
                }
                op(i+1,i,i+2);
                i+=3;
            }
            reverse(ans.begin(),ans.end());
            write(ans.size());
            for (auto v:ans)
                write(rev?s.size()-v:v+1,' ');
            putchar('\n');
        } else write(-1);
    }
    return 0;
}