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
    int cpt{0};
    while (T--) {
        ++cpt;
        auto debug{[&](bool x){
            if (!x) {
                cout<<cpt<<endl;
                assert(0);
            }
        }};
        int n;read(n);
        string s;read(s);
        // string t(n,'\0');
        for (char &c:s) c-='0';
        // string o{s};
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
                    if (s[i]) {
                        if (i+3<s.size()&&s[i+3]&&i-2>=0&&s[i-2]&&!s[i-1]) {
                            op(i+1,i,i+3);
                            op(i,i-1,i+1);
                            op(i+1,i+2,i);if (s[0]==s[1]||s[s.size()-1]==s[s.size()-2]) break;
                        } else 
                        op(i+1,i,i+2);if (s[0]==s[1]||s[s.size()-1]==s[s.size()-2]) break;
                    }
                    while (i+3<s.size()&&!s[i+3]) ++i;
                    for (int j{i-1};j>=0;--j) {
                        if (!s[j]) continue;
                        if (!j||!s[j-1]) {
                            // if (j-2>=0&&s[j-2]) {
                            //     op(j+2,j+1,j+3);if (s[0]==s[1]||s[s.size()-1]==s[s.size()-2]) break;
                            //     op(j+1,j,j+3);if (s[0]==s[1]||s[s.size()-1]==s[s.size()-2]) break;
                            //     op(j,j-1,j+1);if (s[0]==s[1]||s[s.size()-1]==s[s.size()-2]) break;
                            //     op(j+1,j,j+2);
                            //     continue;
                            // }
                            op(j+2,j+1,i+2);
                            if (s[0]==s[1]||s[s.size()-1]==s[s.size()-2]) break;
                            op(j+1,j,j+2);
                            --i;--j;
                            continue;
                        } if (!(j-1)||!s[j-2]) {
                            if (!(j-1)) {
                                break;
                            }
                            op(i+1,i+2,j+1);
                            if (s[0]==s[1]||s[s.size()-1]==s[s.size()-2]) break;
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
            
            if (s[s.size()-1]==s[s.size()-2]) {
                rev=true;
                for (auto &v:ans) v=n-v-1;
                reverse(s.begin(),s.end());
            }
            
        }
        if (s[0]==s[1]) {
            int i=2;
            if (s[0])
                if (s[2]) {
                    if (6<s.size()&&(7==s.size()||!s[7])&&s[6]&&!s[5]&&s[4]&&s[3]) {
                        op(3,2,4);
                        op(4,5,2);
                        op(1,0,2);
                        op(5,6,4);
                    } else if (4<s.size()&&(5==s.size()||!s[5])&&s[4]&&s[3]) {
                        op(3,2,4);
                        op(1,0);
                    }
                    else op(1,0,2),i=3;
                }
                else op(0,1);
            while (i<s.size()) {
                if (!s[i]) {
                    ++i;
                    continue;
                }
                if (i+1==s.size()||!s[i+1]) {
                    // if (i+2<s.size()&&s[i+2]&&i!=2&&i+3==s.size()) {
                    //     op(i-2,i-1,i-3);
                    //     op(i-1,i-3,i);
                    //     op(i,i-1,i+1);
                    //     op(i-1,i-2,i);
                    //     continue;
                    // }
                    op(i-2,i-1);
                    op(i-1,i-2,i);
                    ++i;
                    continue;
                }
                if (i+2==s.size()||!s[i+2]) {
                    if (i+2==s.size()) {
                        op(i+1,i);
                        continue;
                    }
                    if (i+3<s.size()&&s[i+3]) {
                        if (i==2&&i+4==s.size()) {
                            op(0,1);
                            op(2,3,0);
                            op(3,2,4);
                            op(2,1,3);
                            op(5,4);
                            continue;
                        }
                        if (i>2&&(i+4==s.size()||!s[i+4])) {
                            op(1,0,i-1);
                            op(i,i-1,i+1);
                            op(i+1,i+2,2);
                            op(1,0,2);
                            continue;
                        }
                    }
                    if (i+5<s.size()&&s[i+3]&&!s[i+4]&&s[i+5]&&(i+6==s.size()||!s[i+6])) {
                        if (i==2) {
                            op(0,1);
                            op(2,0,3);
                            op(3,2,4);
                            op(4,3,5);
                            op(5,6,3);
                            op(2,1,3);
                            continue;
                        }
                    }
                    if (i==2) {
                        if (6<s.size()&&s[5]&&s[6]) {
                            op(0,1);
                            op(2,3,0);
                            op(3,2,4);
                            op(2,1,3);
                            continue;
                        }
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
            for (auto v:ans) {
                int p(rev?s.size()-v:v+1);
                write(p,' ');
                --p;
                // for (int i{p-1};i>=0;--i)
                //     if (t[p]==t[i]) {
                //         t[i]^=1;
                //         break;
                //     }
                // for (int i{p+1};i<s.size();++i)
                //     if (t[p]==t[i]) {
                //         t[i]^=1;
                //         break;
                //     }
                // t[p]^=1;
            }
            // debug(ans.size()<n);
            // debug(t==o);
            putchar('\n');
        } else write(-1);
    }
    return 0;
}