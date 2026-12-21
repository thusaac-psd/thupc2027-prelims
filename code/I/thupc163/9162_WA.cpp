#include <bits/stdc++.h>
#define int ll
#define ls (u<<1)
#define rs ((u<<1)|1)
#define rg register
#define il inline
using namespace std;
using ui = unsigned;
using ull = unsigned long long;
using ll = long long;
using ld = long double;
namespace myspace{
	const char endl = '\n';
	const double eps = 1e-8;
	il double _k(int x1,int x2,int y1,int y2){
        if(x1-x2) return double(y1-y2)/(x1-x2);
        return 1e18;
	}
	il double _dis(int x1,int x2,int y1,int y2){
        return sqrt((x2-x1)*(x2-x1)+(y2-y1)*(y2-y1));
	}
	struct sjx{
        int x1,y1,x2,y2,x3,y3;
        bool operator==(const sjx & tmp) const{
            /*double k1 = _k(x1,x2,y1,y2);
            double k2 = _k(x2,x3,y2,y3);
            double k3 = _k(x1,x3,y1,y3);
            double K1 = _k(tmp.x1,tmp.x2,tmp.y1,tmp.y2);
            double K2 = _k(tmp.x2,tmp.x3,tmp.y2,tmp.y3);
            double K3 = _k(tmp.x1,tmp.x3,tmp.y1,tmp.y3);
            double d1 = _dis(x1,x2,y1,y2);
            double d2 = _dis(x2,x3,y2,y3);
            double d3 = _dis(x1,x3,y1,y3);
            double D1 = _dis(tmp.x1,tmp.x2,tmp.y1,tmp.y2);
            double D2 = _dis(tmp.x2,tmp.x3,tmp.y2,tmp.y3);
            double D3 = _dis(tmp.x1,tmp.x3,tmp.y1,tmp.y3);
            return (abs(k1-K1)<eps)&&(abs(k2-K2)<eps)&&(abs(k3-K3)<eps)&&(abs(d1-D1)<eps)&&(abs(d2-D2)<eps)&&(abs(d3-D3)<eps);
            */
            return abs((x1-x2)-(tmp.x1-tmp.x2))<eps && abs((x1-x3)-(tmp.x1-tmp.x3))<eps && abs((x2-x3)-(tmp.x2-tmp.x3))<eps && abs((y1-y2)-(tmp.y1-tmp.y2))<eps && abs((y1-y3)-(tmp.y1-tmp.y3))<eps && abs((y2-y3)-(tmp.y2-tmp.y3))<eps;
        }
        il void lh(){
            swap(x1,x3);
            swap(y1,y3);
            swap(x1,x2);
            swap(y1,y2);
        }
	};
	il int iscyc(sjx & t1,sjx & t2){//是否循环同构
	    for(int i = 0;i<=2;i++){
            if(t1 == t2) return i;
            t2.lh();
	    }
	    return -1;
	}
	il pair<double,double> jxs(int x1,int x2,int y1,int y2){
        double k = _k(x1,x2,y1,y2);
        double b = y1-x1*k;
        return {k,b};
	}
	il pair<double,double> jd(pair<double,double> line1,pair<double,double> line2){
        double x = (line2.second-line1.second)/(line1.first-line2.first);
        double y = line1.first*x+line1.second;
        return {x,y};
	}
	il double getdis(int x,int y,pair<double,double> line){
        return abs(line.first-y+line.second)/sqrt(line.first*line.first+1);
	}
	il bool check(sjx t1,sjx t2,int cnt){//判断是否平行四边形可选三角形
        //C向B的方向
        int dxy = t1.x2-t1.x3;
        int dyy = t1.y2-t1.y3;
        //c向A的方向
        int dxs = t1.x1-t1.x3;
        int xys = t1.y1-t1.y3;
        int deltax = t2.x1-t1.x1;
        int deltay = t2.y1-t1.y1;
        if((deltax*dyy-deltay*dxy)%(dxs*dyy-xys*dxy)) return 0;
        if((dxs*deltay-xys*deltax)%(dxs*dyy-xys*dxy)) return 0;
        int zong = (deltax*dyy-deltay*dxy)/(dxs*dyy-xys*dxy);
        int heng = (dxs*deltay-xys*deltax)/(dxs*dyy-xys*dxy);
        int tot = ((heng-zong)%3+3)%3;
        return (tot == cnt);
    }
	il double gety(int x,pair<double,double> line){
        return line.first*x+line.second;
	}
	/*
	il bool sol(sjx x,sjx y,int cnt){
        bool flag = 0;
        sjx tmp = y;
        tmp.x1 = y.x1
	}*/
	il void work(){
	    sjx x,y,z;
	    cin >> x.x1 >> x.y1 >> x.x2 >> x.y2 >> x.x3 >> x.y3;
        cin >> y.x1 >> y.y1 >> y.x2 >> y.y2 >> y.x3 >> y.y3;
	    z = x;
	    z.x1 = z.x2+z.x3-z.x1;
	    z.y1 = z.y2+z.y3-z.y1;
        int cnt;
	    if((cnt = iscyc(x,y))!=-1){
            if(check(x,y,cnt)) cout << "YES" << endl;
            else cout << "NO" << endl;
	    } else if((cnt = iscyc(z,y))!=-1){
            if(check(z,y,cnt)) cout << "YES" << endl;
            else cout << "NO" << endl;
	    } else{
            cout << "NO" << endl;
	    }
    }
    signed main(){
		ios::sync_with_stdio(0);
		cin.tie(0);cout.tie(0);
		int t;
		cin >> t;
		while(t--){
            work();
		}
 		return 0;
    }
}
signed main(){
        myspace::main();
        return 0;
}
