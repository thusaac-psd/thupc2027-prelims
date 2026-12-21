#include <bits/stdc++.h>
#define int long long
using namespace std;
struct node{
    int x,y;
    friend node operator - (node x,node y){
        return (node){x.x-y.x,x.y-y.y};
    }
}a,b,c,ta,tb,tc,sa,sb,sc;
int T;
int read(){
    int k=0,f=1;
    char ch=getchar();
    while(ch<'0'||ch>'9'){
        ch=getchar();
        if(ch=='-') f=-1;
    }
    while(ch>='0'&&ch<='9')
        k=k*10+ch-'0',ch=getchar();
    return k*f;
}
int exgcd(int a,int b,int &x,int &y){
	if(!b){
		x=1,y=0;
		return a;
	}
	int g=exgcd(b,a%b,x,y);
	int tmp=x;
	x=y;
	y=tmp-a/b*y;
	return g;
}
bool check(int op){
    node v1,v2;
    if(op==0) v1=(node){b.x-a.x,b.y-a.y},v2=(node){c.x-b.x,c.y-b.y};
    else v1=(node){c.x-a.x,c.y-a.y},v2=(node){c.x-b.x,c.y-b.y};
    sa=ta-a,sb=tb-b,sc=tc-c;
    if(sb.x!=sa.x||sc.x!=sb.x) return false;
    int px1,px2,py1,py2;
    int dx=exgcd(v1.x,v2.x,px1,px2),dy=exgcd(v1.y,v2.y,py1,py2);
    if(sa.x!=0&&sa.y!=0){
        if(sa.x%dx!=0||sa.y%dy!=0) return false;
        int hx1=px2/dx,hx2=px1/dx,hy1=py2/dy,hy2=py1/dy;
        px1*=sa.x/dx,px2*=sa.x/dx;
        py1*=sa.y/dx,py2*=sb.y/dx;
        if(px1!=py1){
            int pkx,pky;
            int dk=exgcd(hx1,hy1,pkx,pky);
            int ed=(px1-py1);
            if(dk==0||ed%dk!=0) return false;
            pkx*=ed/dk,pky*=ed/dk;
            px1=px1+pkx*hx1,py1=py1+pky*hy1;
            px2=px2+pkx*hx2,py2=py2+pky*hy2;
        }
        if(px2!=py2) return false;
        return true;
    }
    else if(sa.x!=0){
        if(sa.x%dx!=0) return false;
        int hx1=px2/dx,hx2=px1/dx;
        px1*=sa.x/dx,px2*=sa.x/dx;
        if(px1!=py1||px2!=py2) return false;
        return true;
    }
    else if(sa.y!=0){
        if(sa.y%dy!=0) return false;
        int hy1=py2/dy,hy2=py1/dy;
        py1*=sa.y/dx,py2*=sb.y/dx;
        if(px1!=py1||px2!=py2) return false;
        return true;
    }
    else
        return true;
}
signed main(){
    T=read();
    while(T--){
        a.x=read(),a.y=read(),b.x=read(),b.y=read(),c.x=read(),c.y=read();
        ta.x=read(),ta.y=read(),tb.x=read(),tb.y=read(),tc.x=read(),tc.y=read();
        if(check(0))
            printf("Yes\n");
        else{
            a.x=b.x+c.x-a.x,a.y=b.y+c.y-a.y;
            if(check(1))
                printf("Yes\n");
            else
                printf("No\n");
        }
    }
    return 0;
}