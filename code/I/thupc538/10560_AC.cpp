#include<bits/stdc++.h>
using namespace std;

#ifdef __unix__
#define gc getchar_unlocked
#else
#define gc _getchar_nolock
#endif
template<typename type>
inline void read(type &x){x=0;int Gflag=0,ch=gc();while(!isdigit(ch))Gflag=ch=='-',ch=gc();while(isdigit(ch))x=(x<<1)+(x<<3)+(ch^48),ch=gc();if(Gflag)x=-x;}

#define int __int128
int T, p1x, p2x, p3x, q1x, q2x, q3x, p1y, p2y, p3y, q1y, q2y, q3y;
int p1_x, p1_y, p1__x, p1__y;
int yp, yq, xq, xp, bp, bq;
int xx, yy;

struct Cha{
	
	int cx, cy;
}p12, p13, p23;
struct Point{
	
	int x, y;
}pp2, pp3;
void change(Point & p, const Cha & cha, const bool & Negetive){
	
	if(Negetive){
		
		p.x = q1x - cha.cx;
		p.y = q1y - cha.cy;
	}else{
		
		p.x = q1x + cha.cx;
		p.y = q1y + cha.cy;
	}
}
#define NO {puts("No");continue;}
#define YES {puts("Yes");continue;}
#undef int

signed main(){
	
	read(T);
	while(T--){
		
		//read
		read(p1x), read(p1y), read(p2x), read(p2y), read(p3x), read(p3y);
		read(q1x), read(q1y), read(q2x), read(q2y), read(q3x), read(q3y);
		
		if(p1x == q1x && p1y == q1y){
			
			goto MUL2;
		}
		
		//line
		
		//p1关于p2p3, p1关于p2p3'
		p1_x = p2x + p3x - p1x, p1_y = p2y + p3y - p1y;
		p1__x = (p2x << 1) - p3x, p1__y = (p2y << 1) - p3y;
//		cout << "p1'" << (int)p1_x << " " << (int)p1_y << "\n";
//		cout << "p1''" << (int)p1__x << " " << (int)p1__y << "\n";
		
		//k
		xp = p1_x-p1x;
		yp = p1_y-p1y;
		xq = p1__x-p1x;
		yq = p1__y-p1y;
		
		//xx, yy
		xx = xp * xq * (q1y - p1y) + yp * xq * p1x - xp * yq * q1x;
		yy = yp * xq - xp * yq;
		if(yy == 0)NO;
		if(xx % yy){
			
//			cout << "NNNO" << (long long)(xx / yy) << (int)xp << (int)xq <<'\n';
			NO;
		}
		xx /= yy;
		
		if(p1x == xx){
			
			if(xq != 0){
				
				yy = yq * (xx - q1x) / xq + q1y;
				if(yy != p1y && (yy - p1y) % yp)NO;
			}else{
				
				if((q1y - p1y) % yq)NO;
			}
		}else if(xp == 0)
			NO;
		if(q1x == xx){
			
			if(xp != 0){
				
				yy = yp * (xx - p1x) / xp + p1y;
				if(yy != q1y && (yy - q1y) % yq)NO;
			}else{
				
				if((q1y - p1y) % yp)NO;
			}
		}else if(xq == 0)
			NO;
		if((xp ? ((p1x - xx) % xp) : 0) || (xq ? ((q1x - xx) % xq) : 0))
			NO;
		
//		yy = yp * (xx - p1x) / xp + p1y;
		
//		cout << "O" << (int)xx << " " << (int)yy << "\n";
		//tri
		MUL2:
			;
		p12.cx = p2x - p1x, p12.cy = p2y - p1y;
		p13.cx = p3x - p1x, p13.cy = p3y - p1y;
		p23.cx = p3x - p2x, p23.cy = p3y - p2y;
//		cout << "_p12|" << (int)p12.cx << " " << (int)p12.cy << "\n";
//		cout << "_p13|" << (int)p13.cx << " " << (int)p13.cy << "\n";
//		cout << "_p23|" << (int)p23.cx << " " << (int)p23.cy << "\n\n";
		
		change(pp2, p12, 0);
		change(pp3, p13, 0);
//		cout << "q1 " << (int)q1x << " " << (int)q1y << "\n\n";
//		cout << "p2'" << (int)pp2.x << " " << (int)pp2.y << "|";
//		cout << "p3'" << (int)pp3.x << " " << (int)pp3.y << "\n";
		if(q2x == pp2.x && q2y == pp2.y && q3x == pp3.x && q3y == pp3.y)YES;
		change(pp2, p23, 0);
//		cout << "p2'" << (int)pp2.x << " " << (int)pp2.y << "|";
//		cout << "p3'" << (int)pp3.x << " " << (int)pp3.y << "\n";
		if(q2x == pp2.x && q2y == pp2.y && q3x == pp3.x && q3y == pp3.y)YES;
		change(pp3, p12, 1);
//		cout << "p2'" << (int)pp2.x << " " << (int)pp2.y << "|";
//		cout << "p3'" << (int)pp3.x << " " << (int)pp3.y << "\n";
		if(q2x == pp2.x && q2y == pp2.y && q3x == pp3.x && q3y == pp3.y)YES;
		change(pp2, p13, 1);
//		cout << "p2'" << (int)pp2.x << " " << (int)pp2.y << "|";
//		cout << "p3'" << (int)pp3.x << " " << (int)pp3.y << "\n";
		if(q2x == pp2.x && q2y == pp2.y && q3x == pp3.x && q3y == pp3.y)YES;
		change(pp3, p23, 1);
//		cout << "p2'" << (int)pp2.x << " " << (int)pp2.y << "|";
//		cout << "p3'" << (int)pp3.x << " " << (int)pp3.y << "\n";
		if(q2x == pp2.x && q2y == pp2.y && q3x == pp3.x && q3y == pp3.y)YES;
		change(pp2, p12, 0);
//		cout << "p2'" << (int)pp2.x << " " << (int)pp2.y << "|";
//		cout << "p3'" << (int)pp3.x << " " << (int)pp3.y << "\n";
		if(q2x == pp2.x && q2y == pp2.y && q3x == pp3.x && q3y == pp3.y)YES;
//		cout <<"NOHE";
		NO;
//		YES;
	}
	
	
	return 0;
}
/*
7
0 0 1 0 0 1
0 0 1 0 0 1
0 0 1 0 0 1
1 1 1 0 0 1
0 0 1 0 0 1
1 0 2 0 1 1
0 0 2 0 0 2
2 2 2 0 0 2
0 0 2 0 0 2
1 1 3 1 1 3
0 0 2 0 0 2
2 2 4 2 2 4
0 0 2 0 0 2
0 0 0 2 2 0
*/