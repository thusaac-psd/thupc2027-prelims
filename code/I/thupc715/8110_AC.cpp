#include<bits/stdc++.h>

#define int __int128
#define fi first
#define se second

using namespace std;
using ll=__int128;

constexpr signed N=2e5+10;
constexpr ll MOD=998244353;
constexpr ll MAXN=7;

__int128 abs(__int128 x){
    if(x<0)return -x;
    return x;
}

	int a[MAXN][MAXN];//增广矩阵
    int x[MAXN];//解集
    bool free_x[MAXN];//标记是否是不确定的变元
    int gcd(int a,int b){
        if(b == 0) return a; else return gcd(b,a%b);
    }
    inline int lcm(int a,int b){
        return a/gcd(a,b)*b;//先除后乘防溢出
    }
    // 高斯消元法解方程组(Gauss-Jordan elimination).(-2表示有浮点数解，但无整数解，
    //-1表示无解，0表示唯一解，大于0表示无穷解，并返回自由变元的个数)
    //有equ个方程，var个变元。增广矩阵行数为equ,分别为0到equ-1,列数为var+1,分别为0到var.
    int Gauss(int equ,int var){
        int i,j,k;
        int max_r;// 当前这列绝对值最大的行.
        int col;//当前处理的列
        int ta,tb;
        int LCM;
        int temp;
        int free_x_num;
        int free_index;
 
        for(int i=0;i<=var;i++){
            x[i]=0;
            free_x[i]=true;
        }
 
        // 转换为阶梯阵.
        col=0; // 当前处理的列
        for(k = 0;k < equ && col < var;k++,col++){// 枚举当前处理的行.
        // 找到该col列元素绝对值最大的那行与第k行交换.(为了在除法时减小误差)
            max_r=k;
            for(i=k+1;i<equ;i++){
                if(abs(a[i][col])>abs(a[max_r][col])) max_r=i;
            }
            if(max_r!=k){// 与第k行交换.
                for(j=k;j<var+1;j++) swap(a[k][j],a[max_r][j]);
            }
            if(a[k][col]==0){// 说明该col列第k行以下全是0了，则处理当前行的下一列.
                k--;
                continue;
            }
            for(i=k+1;i<equ;i++){// 枚举要删去的行.
                if(a[i][col]!=0){
                    LCM = lcm(abs(a[i][col]),abs(a[k][col]));
                    ta = LCM/abs(a[i][col]);
                    tb = LCM/abs(a[k][col]);
                    if(a[i][col]*a[k][col]<0)tb=-tb;//异号的情况是相加
                    for(j=col;j<var+1;j++){
                        a[i][j] = a[i][j]*ta-a[k][j]*tb;
                    }
                }
            }
        }
        // 1. 无解的情况: 化简的增广阵中存在(0, 0, ..., a)这样的行(a != 0).
        for (i = k; i < equ; i++){ // 对于无穷解来说，如果要判断哪些是自由变元，那么初等行变换中的交换就会影响，则要记录交换.
            if (a[i][col] != 0) return -1;
        }
        // 2. 无穷解的情况: 在var * (var + 1)的增广阵中出现(0, 0, ..., 0)这样的行，即说明没有形成严格的上三角阵.
        // 且出现的行数即为自由变元的个数.
        if (k < var){
            return var - k; // 自由变元有var - k个.
        }
        // 3. 唯一解的情况: 在var * (var + 1)的增广阵中形成严格的上三角阵.
        // 计算出Xn-1, Xn-2 ... X0.
        for (i = var - 1; i >= 0; i--){
            temp = a[i][var];
            for (j = i + 1; j < var; j++){
                if (a[i][j] != 0) temp -= a[i][j] * x[j];
            }
            if (temp % a[i][i] != 0) return -2; // 说明有浮点数解，但无整数解.
            x[i] = temp / a[i][i];
        }
        return 0;
    }
// 版权声明：本文为CSDN博主「StarrYooSkY」的原创文章，遵循CC 4.0 BY-SA版权协议，转载请附上原文出处链接及本声明。
// 原文链接：https://blog.csdn.net/StarrYooSkY/article/details/99978623

pair<ll,ll> n[4],nn[4];
ll xx[4],yy[4];
void solve(){
	long long t;
	for(int i=1;i<=3;++i){
		cin>>t;
		n[i].fi=t;
		cin>>t;
		n[i].se=t;
	}
	for(int i=1;i<=3;++i){
		cin>>t;
		nn[i].fi=t;
		cin>>t;
		nn[i].se=t;
	}
	
	ll s1=abs((n[2].fi-n[1].fi)*(n[3].se-n[1].se)-(n[2].se-n[1].se)*(n[3].fi-n[1].fi));
	ll s2=abs((nn[2].fi-nn[1].fi)*(nn[3].se-nn[1].se)-(nn[2].se-nn[1].se)*(nn[3].fi-nn[1].fi));
	if(s1!=s2){
		cout<<"No\n";
		return;
	}
	
	memset(xx,0,sizeof xx);
	memset(yy,0,sizeof yy);
	for(int i=1;i<=3;++i){
		for(int j=1;j<=3;++j){
			xx[i]+=n[j].fi;
			yy[i]+=n[j].se;
		}
	}
	for(int i=1;i<=3;++i){
		xx[i]-=n[i].fi*3;
		yy[i]-=n[i].se*3;
		// cout<<xx[i]<<' '<<yy[i]<<'\n';
	}
	
	for(int i=1;i<=3;++i){
		ll dx=nn[i].fi-n[i].fi;
		ll dy=nn[i].se-n[i].se;
		memset(a,0,sizeof a);
		memset(x,0,sizeof x);
		memset(free_x,0,sizeof free_x);	
		for(int j=0;j<2;++j)a[0][j]=xx[j+1],a[1][j]=yy[j+1];
		a[0][2]=dx,a[1][2]=dy;
		auto res=Gauss(2,2);
		if(res<0){
			cout<<"No\n";
			return;
		}
	}
	
	cout<<"Yes\n";
	
}

signed main(){
	cin.tie(0);
	
	signed T; cin>>T;
	while(T--)solve();
	
	return 0;
}