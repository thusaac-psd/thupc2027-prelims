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
    void main()
    {
        print("Mirror");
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