//首先注意到几点：
//1. 因为顶点坐标全部为整数，翻转之后图形不能为原图形的平移
//2. 翻转后的图形与原图形全等（考虑平行四边形两个部分）
//然后考虑不变量
//1. 一个点能到的位置如下：
//\vec{e_1} = \vec{12} + \vec{13}  \vec{e_2} = \vec{21} + \vec{23}  \vec{e_3} = \vec{31} + \vec{32}  线性相关！
//考虑目标点是否为e_1 , e_2与 整数(判定点1) 的线性组合
//考虑目标边集set与原边集是否全等(=>图形全等，两种方向)(判定点2)
//1e9记得long long

//喵喵本喵一定要AC呀喵

#include<bits/stdc++.h>
using namespace std;

struct vec{
    __int128 dx;
    __int128 dy;

    bool operator<(const vec& other)const {
        if(dx == other.dx) return dy < other.dy;
        else return dx < other.dx;
    }
    bool operator==(const vec& other)const {
        return dx == other.dx && dy == other.dy;
    }
};
struct point{   //区分一下，避免混乱
    __int128 x;
    __int128 y;
};
set<struct vec> init_set , aim_set;
vector<struct point> init , aim;
long long x_1 , y_1 , x_2 , y_2 , x_3 , y_3;
struct vec vec_1 , vec_2; //检查基向量

struct vec generate_vec(__int128 x_1 , __int128 y_1 , __int128 x_2 , __int128 y_2){

    __int128 jdg = 1;
    if(x_1 - x_2 < 0) jdg = -1;
    else if(x_1 == x_2 && y_1 - y_2 < 0) jdg = -1;

    return {(x_1-x_2)*jdg , (y_1-y_2)*jdg};

}

bool check(struct vec aim , struct vec vec_1 , struct vec vec_2){

    return (aim.dx * vec_2.dy - aim.dy * vec_2.dx) % (vec_1.dx * vec_2.dy - vec_1.dy * vec_2.dx) == 0 && (aim.dx * vec_1.dy - aim.dy * vec_1.dx) % (vec_1.dx * vec_2.dy - vec_1.dy * vec_2.dx) == 0;

}

bool check_1(){

    struct vec aim_1 , aim_2 , aim_3;
    aim_1 = generate_vec(init[0].x , init[0].y , aim[0].x , aim[0].y);
    aim_2 = generate_vec(init[1].x , init[1].y , aim[1].x , aim[1].y);
    aim_3 = generate_vec(init[2].x , init[2].y , aim[2].x , aim[2].y);

    return check(aim_1 , vec_1 , vec_2) && check(aim_2 , vec_1 , vec_2) && check(aim_3 , vec_1 , vec_2);

}

bool check_2(){

    return init_set == aim_set;

}

void clear_all(){

    init_set.clear();
    aim_set.clear();
    init.clear();
    aim.clear();

}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin>>T;
    for(int K=1 ; K<=T ; K++){

        cin>>x_1>>y_1>>x_2>>y_2>>x_3>>y_3;
        init.push_back({x_1 , y_1}); init.push_back({x_2 , y_2}); init.push_back({x_3 , y_3});
        init_set.insert(generate_vec(x_1 , y_1 , x_2 , y_2)); init_set.insert(generate_vec(x_1 , y_1 , x_3 , y_3)); init_set.insert(generate_vec(x_2 , y_2 , x_3 , y_3));
        vec_1 = generate_vec(2*x_1 , 2*y_1 , x_2+x_3 , y_2+y_3);  vec_2 = generate_vec(2*x_2 , 2*y_2 , x_1+x_3 , y_1+y_3);
        cin>>x_1>>y_1>>x_2>>y_2>>x_3>>y_3;
        aim.push_back({x_1 , y_1}); aim.push_back({x_2 , y_2}); aim.push_back({x_3 , y_3});
        aim_set.insert(generate_vec(x_1 , y_1 , x_2 , y_2)); aim_set.insert(generate_vec(x_1 , y_1 , x_3 , y_3)); aim_set.insert(generate_vec(x_2 , y_2 , x_3 , y_3));

        if(check_1() && check_2()) cout<<"Yes"<<endl;
        else cout<<"No"<<endl;

        clear_all();   //给我过！！

    }

    return 0;

}