#include <iostream>
#include <algorithm>

using namespace std;

struct vect{
	long long x;
	long long y;
}p[3],q[3];

struct vect m[3];

bool cmp(struct vect a, struct vect b){
	if(a.x == b.x) return a.y < b.y;
	return a.x < b.x;
}
int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);
	int n;
	cin>>n;
	while(n--){
		cin>>p[0].x>>p[0].y>>p[1].x>>p[1].y>>p[2].x>>p[2].y;
		cin>>q[0].x>>q[0].y>>q[1].x>>q[1].y>>q[2].x>>q[2].y;

		struct vect e1, e2;
		e1.x = p[1].x - p[0].x;
		e1.y = p[1].y - p[0].y;

		e2.x = p[2].x - p[0].x;
		e2.y = p[2].y - p[0].y;

		long long e1e2 = e1.x*e2.y - e2.x*e1.y;

		//要判断三个点
		int check = 1;
		for(int i=0; i<3; ++i){
			q[i].x -= p[0].x;
			q[i].y -= p[0].y;// 考虑原点不为零
			m[i].y = (- q[i].x * e1.y + q[i].y * e1.x)/e1e2;
			m[i].x = (- q[i].y * e2.x + q[i].x * e2.y)/e1e2;
			//好像反了
			if((q[i].x * e1.y - q[i].y * e1.x)%e1e2 != 0){
				check = 0;break;
			}else if((q[i].y * e2.x - q[i].x * e2.y)%e1e2 != 0){
				check=0;break;
			}
		}

		//printf("check: %d\n", check);
		//还有状态检查
		//从这里可以直接考虑正交三角了
		if(check != 0){
			// 那就是坐标差？
			for(int i=0; i<3; ++i){
				if(((m[i].x - m[i].y)%3 + 3) % 3!= i){
					//printf("%d %d ", m[i].x, m[i].y);
					check = 0;
				}
			}
				//哦对哦， 这三个点要在一起
				sort(m, m+3, cmp);
				for(int i=0; i<3; ++i){
					//printf("%d ", m[i].x);
				}
				bool caseA = ((m[1].x == m[0].x) && (m[1].y == m[0].y + 1) && (m[2].x == m[0].x + 1) && m[2].y == m[0].y);//(0,0) （1，0） （0，1）
				bool caseB = ((m[1].x == m[0].x + 1) && (m[1].y == m[0].y - 1) && (m[2].x == m[0].x + 1) && m[2].y == m[0].y);//(0,0) （1，-1） （1，0）
				if(!caseA && !caseB) check = 0;
		}
		if(check == 0) printf("No\n");
		else printf("Yes\n");

	}

}
// ae_1 + be_2
//V x e_2 = a(e_1 x e_2)
//V x e_1 = b(e_1 x e_2)
//e_1 =
