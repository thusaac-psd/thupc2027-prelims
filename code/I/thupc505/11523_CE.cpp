#include <bits/stdc++.h>
#define int __int128
using namespace std;

int p[3][2], q[3][2];

void write(int x) {
    if(x < 0) {
        putchar('-');
        x = -x;
    }
    if(x > 9) write(x / 10);
    putchar(x % 9 + '0');
}

void A() {
    for (int i = 0; i < 3; i++) {
        signed x, y;
        cin >> x >> y;
        p[i][0] = x;
        p[i][1] = y;
    }
    for (int i = 0; i < 3; i++) {
        signed x, y;
        cin >> x >> y;
        q[i][0] = x;
        q[i][1] = y;
        q[i][0] -= p[0][0];
        q[i][1] -= p[0][1];
    }
    for (int i = 2; i >= 0; i--) {
        p[i][0] -= p[0][0];
        p[i][1] -= p[0][1];
    }
    if (p[1][0] == 0) {
        swap(p[1][0], p[2][0]);
        swap(p[1][1], p[2][1]);
        swap(q[1][0], q[2][0]);
        swap(q[1][1], q[2][1]);
    }
    int flag = 0;
    int fac = p[1][0], sft = p[1][1];
    for (int i = 0; i <= 2; i++) {
        for (int j = 0; j <= 1; j++) {
            p[i][j] *= fac;
            q[i][j] *= fac;
        }
    }
    for (int i = 0; i <= 2; i++) {
        p[i][1] -= p[i][0] / fac * sft;
        q[i][1] -= q[i][0] / fac * sft;
    }
    fac = p[2][1], sft = p[2][0];
    for (int i = 0; i <= 2; i++) {
        for (int j = 0; j <= 1; j++) {
            p[i][j] *= fac;
            q[i][j] *= fac;
        }
    }
    for (int i = 0; i <= 2; i++) {
        p[i][0] -= p[i][1] / fac * sft;
        q[i][0] -= q[i][1] / fac * sft;
    }
    for (int i = 0; i <= 2; i++) {
        if (q[i][0] % p[1][0])
            flag = 1;
        q[i][0] /= p[1][0];
        if (q[i][1] % p[2][1])
            flag = 1;
        q[i][1] /= p[2][1];
    }
    //todo
    // for(int i = 0; i <= 2; i++) {
    //     write(p[i][0]);
    //     cout << ' ';
    //     write(p[i][1]);
    //     cout << endl;
    //     //cout << q[i][0] << ' ' << q[i][1] << '\n';
    // }
    // so we need to judge the type of triangles
    int32_t shape = 0, rt = 0;
    for(int i = 0; i <= 2; i++) {
        if(i == 0) {
            if(q[0][1] == q[1][1] && q[0][0] == q[2][0]) rt = 0;
            if(q[0][1] == q[2][1] && q[0][0] == q[1][0]) rt = 0;
        } else if(i == 1) {
            if(q[1][1] == q[0][1] && q[1][0] == q[2][0]) rt = 1;
            if(q[1][1] == q[2][1] && q[1][0] == q[0][0]) rt = 1;
        } else {
            if(q[2][1] == q[0][1] && q[2][0] == q[1][0]) rt = 2;
            if(q[2][1] == q[1][1] && q[2][0] == q[0][0]) rt = 2;
        }
    }
    int x_min = min({q[0][0], q[1][0], q[2][0]});
    int y_min = min({q[0][1], q[1][1], q[2][1]});
    int x_max = max({q[0][0], q[1][0], q[2][0]});
    int y_max = max({q[0][1], q[1][1], q[2][1]});
    if(q[rt][0] == x_max && q[rt][1] == y_max) shape = 3; 
    else if(q[rt][0] == x_max && q[rt][1] == y_min) shape = 2;
    else if(q[rt][0] == x_min && q[rt][1] == y_max) shape = 4;
    else if(q[rt][0] == x_min && q[rt][1] == y_min) shape = 1;
    if(shape == 3) {
        q[rt][0] = x_min, q[rt][1] = y_min;
    } else if(shape == 2 || shape == 4) {
        flag = 1;
    }
    if(x_max - x_min != 1 || y_max - y_min != 1) flag = 1;
    int32_t a = rt, b = 0, c = 0;
    for(int i = 0; i <= 2; i++) {
        if(i == rt) continue;
        if(q[i][0] == x_max && q[i][1] == y_min) b = i;
        else c = i;
    }
    int difx = abs(q[a][0]), dify = abs(q[a][1]);
    q[a][0] %= 3, q[b][0] %= 3;
    if(a == 0 && b == 1 && c == 2) {
        if(q[a][0] != q[a][1]) flag = 1;
    } else if(a == 0 && b == 2 && c == 1) {
        flag = 1;
    } else if(a == 1 && b == 0 && c == 2) {
        flag = 1;
    } else if(a == 1 && b == 2 && c == 0) {
        //left = 1
        q[a][0] = (q[a][0] + 2) % 3;
        if(q[a][0] != q[a][1]) flag = 1;
    } else if(a == 2 && b == 0 && c == 1) {
        //right = 1
        q[a][0] = (q[a][0] + 1) % 3;
        if(q[a][0] != q[a][1]) flag = 1;
    } else if(a == 2 && b == 1 && c == 0) {
        flag = 1;
    }
    if (flag) {
        cout << "No\n";
        return;
    } else {
        cout << "Yes\n";
        return;
    }

}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    signed t = 1;
    cin >> t;
    while (t--) {
        A();
    }
    return 0;
}