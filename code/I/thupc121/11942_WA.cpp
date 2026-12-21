#include<bits/stdc++.h>
#define ll long long
#define fr(i,j,k) for(register int i=j;i<=k;++i)
#define rf(i,j,k) for(register int i=j;i>=k;--i)
#define foredge(i,j) for(register int i=head[j];i;i=e[i].nxt)
#define pb push_back
#define Times printf("Time:%.3lf\n",clock()/CLOCKS_PER_SEC)
#define pii pair<int,int>
#define mk make_pair
using namespace std;
inline int read(){
	int x=0;
	bool f=0;
	char c=getchar();
	while(!isdigit(c)) f|=(c=='-'),c=getchar();
	while(isdigit(c)) x=(x<<3)+(x<<1)+(c^48),c=getchar();
	return f?-x:x;
}
inline void write(int x){
    if(x<0){putchar('-');x=-x;}
    if(x>9)write(x/10);
    putchar(x%10+'0');
}
inline void writeln(int x){write(x); puts("");}
inline void writepl(int x){write(x); putchar(' ');}
mt19937 rnd(chrono::steady_clock::now().time_since_epoch().count());
inline int randfind(int l,int r){return rnd()%(r-l+1)+l;}
int Ax,Ay,Bx,By,Cx,Cy;
int Dx,Dy,Ex,Ey,Fx,Fy;
pair<int,int> x,y;
int flag=0;
inline int Solve(int a,int b,int v1,int c,int d,int v2){
    // cout<<a<<' '<<b<<' '<<v1<<endl;
    // cout<<c<<' '<<d<<' '<<v2<<endl;
    int k,h;
    k=(b*c-d*a);
    h=v1*c-v2*a;
    // cout<<k<<' '<<h<<endl;
    if(k==0) {
        if(h!=0){
            flag=1;
            return -1;
        }
        return 0;
    }
    if(h%abs(k)!=0){
        flag=1;
        return -1;
    }
    return h/k;
}
inline bool check1(){
    if(Ex-Dx!=x.first || Ey-Dy!=x.second) return 0;
    if(Fx-Dx!=y.first || Fy-Dy!=y.second) return 0;
    return 1;
}
inline bool check2(){
    if(Ex-Dx!=x.first || Ey-Dy!=x.second) return 0;
    if(Fx-Dx!=x.first-y.first || Fy-Dy!=x.second-y.second) return 0;
    return 1;
}
inline bool check3(){
    if(Ex-Dx!=-y.first || Ey-Dy!=-y.second) return 0;
    if(Fx-Dx!=x.first-y.first || Fy-Dy!=x.second-y.second) return 0;
    return 1;
}
inline bool check4(){
    if(Ex-Dx!=-y.first || Ey-Dy!=-y.second) return 0;
    if(Fx-Dx!=-x.first || Fy-Dy!=-x.second) return 0;
    return 1;
}
inline bool check5(){
    if(Ex-Dx!=y.first-x.first || Ey-Dy!=y.second-x.second) return 0;
    if(Fx-Dx!=y.first || Fy-Dy!=y.second) return 0;
    return 1;
}
inline bool check6(){
    if(Ex-Dx!=y.first-x.first || Ey-Dy!=y.second-x.second) return 0;
    if(Fx-Dx!=-x.first || Fy-Dy!=-x.second) return 0;
    return 1;
}
inline void work(){
    Ax=read();Ay=read();Bx=read();By=read();Cx=read();Cy=read();
    Dx=read();Dy=read();Ex=read();Ey=read();Fx=read();Fy=read();
    x=mk(Bx-Ax,By-Ay);y=mk(Cx-Ax,Cy-Ay);
    int a,b;flag=0;
    b=Solve(x.first,y.first,Dx-Ax,x.second,y.second,Dy-Ay);
    if(flag){puts("No");return;}
    // cout<<b<<endl;
    int k=0,h=0;
    if(x.first!=0){k=x.first;h=Dx-Ax-b*y.first;}
    else if(x.second!=0){k=x.second;h=Dy-Ay-b*y.second;}
    // cout<<h<<' '<<k<<endl;
    if(k==0){
        if(h!=0) {puts("No");return;}
        a=0;
    }
    else{
        if(h%abs(k)!=0){puts("No");return;}
        a=h/k;
    }
    // cout<<a<<' '<<b<<endl;
    if(((b-a)%3+3)%3!=0) {puts("No");return;}
    if(check1()){puts("Yes");return;}
    if(check2()){puts("Yes");return;}
    if(check3()){puts("Yes");return;}
    if(check4()){puts("Yes");return;}
    if(check5()){puts("Yes");return;}
    if(check6()){puts("Yes");return;}
    puts("No");
}
inline void init(){
	int t=read();
	while(t--) work();
}
signed main(){
	// freopen("input.in","r",stdin);
	// freopen("output.out","w",stdout);
    init();
    // printf("\nTIME:%.3lf",(double)clock()/CLOCKS_PER_SEC);
	return 0;
}