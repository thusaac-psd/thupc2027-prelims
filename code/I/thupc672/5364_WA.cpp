#include<bits/stdc++.h>
using namespace std;
bool ST;
namespace FastIO
{
#ifdef ONLINE_JUDGE
    char IN[1<<20],*inS=IN,*inT=IN;
    #define getchar() inS==inT&&(inT=(inS=IN)+fread(IN,1,1<<20,stdin),inS==inT)?EOF:*inS++
    char OUT[1<<20],*outS=OUT;
    #define putchar(x) (outS-OUT==1<<20?fwrite(OUT,1,1<<20,stdout),outS=OUT,0:0,*outS++=x)
    struct Writer{~Writer(){fwrite(OUT,1,outS-OUT,stdout);}}Writ;
#endif
    template<typename T> inline void read(T &x)
    {
        x=0;short f=1;char ch=getchar();
        for(;ch<'0'||ch>'9';ch=getchar()) if(ch=='-') f=-1;
        for(;ch>='0'&&ch<='9';ch=getchar()) x=(x<<1)+(x<<3)+(ch^48);
        x=~f?x:-x;
    }
    inline void read(char &ch){ch=getchar();for(;ch=='\n'||ch==' ';ch=getchar());}
    inline void read(char s[])
    {
        int len=0;char ch=getchar();
        for(;ch=='\n'||ch==' ';ch=getchar());
        for(;ch!='\n'&&ch!=' '&&ch!='\r'&&ch!=EOF;ch=getchar()) s[++len]=ch;
        s[++len]='\0';
    }
    template<typename T> inline void write(T x)
    {
        static char s[105];int top=0;
        do s[top++]=x%10+'0',x/=10;while(x);
        for(;top;) putchar(s[--top]);
    }
    inline void write(const char* s){for(int i=0;s[i]!='\0';i++)putchar(s[i]);}
    template<typename T> inline void print(T x,char ch='\n')
    {
        if(is_same<char,T>::value) putchar(x);
        else{if(x<0)putchar('-'),x=-x;write(x);}
        if(ch!=' '&&ch!='\n'&&ch!='\0') putchar(' ');
        if(ch!='\0') putchar(ch);
        if(ch!=' '&&ch!='\n'&&ch!='\0') putchar('\n');
    }
    inline void print(const char* s,char ch='\n'){write(s);if(ch!='\0')putchar(ch);}
    template<typename T,typename... Args> inline void read(T &x,Args&... args){read(x);read(args...);}
    template<typename T,typename... Args> inline void print(T x,Args... args){print(x,' ');print(args...);}
}
using namespace FastIO;
namespace Junounly
{
    int T;
    long long X[4],Y[4];
    struct P{long long x,y;}p[4],q[4];
    long long cross(P x,P y){return x.x*y.y-x.y*y.x;}
    bool check(P p1,P p2,P p0,long long &x,long long &y)
    {
        if(p0.x==0&&p0.y==0){x=0;y=0;return 1;}
        if(cross(p0,p1)==0)
        {
            if(p1.x)
            {
                if(p0.x%p1.x==0){x=p0.x/p1.x;y=0;return 1;}
                return 0;
            }
            else
            {
                if(p0.y%p1.y==0){x=p0.y/p1.y;y=0;return 1;}
                return 0;
            }
        }
        if(cross(p0,p2)==0)
        {
            if(p2.x)
            {
                if(p0.x%p2.x==0){x=0;y=p0.x/p2.x;return 1;}
                return 0;
            }
            else
            {
                if(p0.y%p2.y==0){x=0;y=p0.y/p2.y;return 1;}
                return 0;
            }
            return 0;
        }
        if(cross(p1,p0)%cross(p1,p2)==0&&cross(p2,p0)%cross(p2,p1)==0)
        {
            x=cross(p2,p0)/cross(p2,p1);y=cross(p1,p0)/cross(p1,p2);
            return 1;
        }
        return 0;
    }
    long long disx(int x,int y){return llabs(X[x]-X[y]);}
    long long disy(int x,int y){return llabs(Y[x]-Y[y]);}
    void main()
    {
        read(T);
        for(;T--;)
        {
            for(int i=1;i<=3;i++) read(p[i].x,p[i].y);
            for(int i=1;i<=3;i++) read(q[i].x,q[i].y);
            P p1={p[2].x-p[1].x,p[2].y-p[1].y},p2={p[3].x-p[1].x,p[3].y-p[1].y};
            bool flg=1;
            for(int i=1;i<=3;i++)
            {
                P p0={q[i].x-p[1].x,q[i].y-p[1].y};
                long long x=0,y=0;
                if(!check(p1,p2,p0,x,y)){flg=0;break;}
                flg&=((x-y)%3+3)%3==i-1;X[i]=x;Y[i]=y;
            }
            bool FLG=0;
            FLG|=(disx(1,2)==1&&disy(1,3)==1)||(disy(1,2)==1&&disx(1,3)==1);
            FLG|=(disx(2,1)==1&&disy(2,3)==1)||(disy(2,1)==1&&disx(2,3)==1);
            FLG|=(disx(3,1)==1&&disy(3,2)==1)||(disy(3,1)==1&&disx(3,2)==1);
            flg&=FLG;
            if(!flg) print("No");
            else print("Yes");
        }
    }
}
bool ED;
int main()
{
#ifdef ONLINE_JUDGE
    Junounly::main();
#else
    double st=clock();
    Junounly::main();
    double ed=clock();
    cerr<<endl;
    cerr<<"Time: "<<ed-st<<" ms\n";
    cerr<<"Memory: "<<abs(&ST-&ED)/1024.0/1024.0<<" MB\n";
#endif
    return 0;
}