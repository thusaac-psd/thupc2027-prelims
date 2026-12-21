#include <bits/extc++.h>
#define int long long

using namespace std;

int T;

struct node {
    int x, y, id;

    bool operator<(const node &b) const {
        return x == b.x ? y < b.y : x < b.x;
    }

    bool operator==(const node &b) const {
        return x == b.x && y == b.y;
    }
} p[3], p2[3], tar[3], tar2[3];

node delta(node a, node b) {
    return {b.x - a.x, b.y - a.y};
}

long double calc(node a, node b) {
    if (a.x == b.x) return (b.y > a.y ? 1 : -1) * 3e9;
    return ((long double) (b.y - a.y)) / (b.x - a.x);
}

signed main() {
    //ios::sync_with_stdio(false);
    //cin.tie(0);
    //cout.tie(0);
    cin >> T;
    while (T --) {
        for (int i = 0; i < 3; ++i) {
            cin >> p[i].x >> p[i].y;
            p[i].id = i;
        }
        for (int i = 0; i < 3; ++i) cin >> tar[i].x >> tar[i].y;
        for (int i = 0; i < 3; ++i) tar2[i].x = tar[i].x, tar2[i].y = tar[i].y;
        for (int i = 0; i < 3; ++i) {
            p2[i].x = p[i].x, p2[i].y = p[i].y;
            p2[i].id = i;
        }
        sort(p, p + 3);
        sort(tar, tar + 3);
        if (delta(p[0], p[1]) == delta(tar[0], tar[1]) && delta(p[2], p[1]) == delta(tar[2], tar[1]) && delta(p[0], p[2]) == delta(tar[0], tar[2])) {
            node d1 = delta(p[0], p[1]), d2 = delta(p[0], p[2]), dd = delta(p[0], tar[0]);
            //if (d1.y < 0) d1 = {-d1.x, -d1.y};
            //if (d2.x > 0) d2 = {-d2.x, -d2.y};
            long double k1 = calc(p[0], p[1]), k2 = calc(p[0], p[2]);
            int targ1 = 0, targ2 = 0;
            if (k1 > k2) {
                d2 = {-d2.x, -d2.y};
                targ1 = p[1].id;
                targ2 = p[2].id;
            } else d1 = {-d1.x, -d1.y}, targ1 = p[2].id, targ2 = p[1].id;
            int xx, yy, tmpx, tmpy;
            tmpx = dd.x * d1.y - dd.y * d1.x, tmpy = d2.x * d1.y - d2.y * d1.x;
            if (abs(tmpx) % abs(tmpy) != 0) {
                cout << "No\n";
            } else {
                yy = tmpx / tmpy;
                if (d1.x == 0) {
                    if (abs(dd.x - yy * d2.x) == 0) {
                        //cout << "Yes\n";
                        if (abs(dd.y - yy * d2.y) % abs(d1.y) == 0) {
                            xx = (dd.y - yy * d2.y) / d1.y;
                            int sum = xx + yy;
                            if (sum < 0) sum += 3 * (abs(sum) / 3) + 6;
                            sum %= 3;
                            while (sum --) {
                                swap(p2[p[0].id], p2[targ1]);
                                swap(p2[p[0].id], p2[targ2]);
                            }
                            if (delta(p2[0], p2[1]) == delta(tar2[0], tar2[1]) && delta(p2[2], p2[1]) == delta(tar2[2], tar2[1]) && delta(p2[0], p2[2]) == delta(tar2[0], tar2[2])) {
                                cout << "Yes\n";
                            } else {
                                cout << "No\n";
                            }
                        }  else {
                            cout << "No\n";
                        }
                    } else {
                        cout << "No\n";
                    }
                } else if (abs(dd.x - yy * d2.x) % abs(d1.x) != 0) {
                    cout << "No\n";
                } else {
                    //cout << "Yes\n";
                    xx = (dd.x - yy * d2.x) / d1.x;
                    int sum = xx + yy;
                    if (sum < 0) sum += 3 * (abs(sum) / 3) + 6;
                    sum %= 3;
                    while (sum --) {
                        swap(p2[p[0].id], p2[targ1]);
                        swap(p2[p[0].id], p2[targ2]);
                    }
                    if (delta(p2[0], p2[1]) == delta(tar2[0], tar2[1]) && delta(p2[2], p2[1]) == delta(tar2[2], tar2[1]) && delta(p2[0], p2[2]) == delta(tar2[0], tar2[2])) {
                        cout << "Yes\n";
                    } else {
                        cout << "No\n";
                    }
                }
            }
        } else {
            int target = 0;
            for (int i = 0; i < 2; ++i) {
                if (p2[i] == p[0]) target = i;
            }
            p[0].x = p[1].x + p[2].x - p[0].x;
            p[0].y = p[1].y + p[2].y - p[0].y;
            sort(p, p + 3);
            p2[target].x = p2[(target + 1) % 3].x + p2[(target + 2) % 3].x - p2[target].x;
            p2[target].y = p2[(target + 1) % 3].y + p2[(target + 2) % 3].y - p2[target].y;
            if (delta(p[0], p[1]) == delta(tar[0], tar[1]) && delta(p[2], p[1]) == delta(tar[2], tar[1]) && delta(p[0], p[2]) == delta(tar[0], tar[2])) {
                node d1 = delta(p[0], p[1]), d2 = delta(p[0], p[2]), dd = delta(p[0], tar[0]);
                //if (d1.y < 0) d1 = {-d1.x, -d1.y};
                //if (d2.x > 0) d2 = {-d2.x, -d2.y};
                long double k1 = calc(p[0], p[1]), k2 = calc(p[0], p[2]);
                int targ1 = 0, targ2 = 0;
                if (k1 > k2) {
                    d2 = {-d2.x, -d2.y};
                    targ1 = p[1].id;
                    targ2 = p[2].id;
                } else d1 = {-d1.x, -d1.y}, targ1 = p[2].id, targ2 = p[1].id;
                int xx, yy, tmpx, tmpy;
                tmpx = dd.x * d1.y - dd.y * d1.x, tmpy = d2.x * d1.y - d2.y * d1.x;
                if (abs(tmpx) % abs(tmpy) != 0) {
                    cout << "No\n";
                } else {
                    yy = tmpx / tmpy;
                    if (d1.x == 0) {
                        if (abs(dd.x - yy * d2.x) == 0) {
                            //cout << "Yes\n";
                            if (abs(dd.y - yy * d2.y) % abs(d1.y) == 0) {
                            xx = (dd.y - yy * d2.y) / d1.y;
                            int sum = xx + yy;
                            if (sum < 0) sum += 3 * (abs(sum) / 3) + 6;
                            sum %= 3;
                            while (sum --) {
                                swap(p2[p[0].id], p2[targ1]);
                                swap(p2[p[0].id], p2[targ2]);
                            }
                            if (delta(p2[0], p2[1]) == delta(tar2[0], tar2[1]) && delta(p2[2], p2[1]) == delta(tar2[2], tar2[1]) && delta(p2[0], p2[2]) == delta(tar2[0], tar2[2])) {
                                cout << "Yes\n";
                            } else {
                                cout << "No\n";
                            }
                        }  else {
                            cout << "No\n";
                        }
                        } else {
                            cout << "No\n";
                        }
                    } else if (abs(dd.x - yy * d2.x) % abs(d1.x) != 0) {
                        cout << "No\n";
                    } else {
                        //cout << "Yes\n";
                        xx = (dd.x - yy * d2.x) / d1.x;
                        int sum = xx + yy;
                        if (sum < 0) sum += 3 * (abs(sum) / 3) + 6;
                        sum %= 3;
                        while (sum --) {
                            swap(p2[p[0].id], p2[targ1]);
                            swap(p2[p[0].id], p2[targ2]);
                        }
                        if (delta(p2[0], p2[1]) == delta(tar2[0], tar2[1]) && delta(p2[2], p2[1]) == delta(tar2[2], tar2[1]) && delta(p2[0], p2[2]) == delta(tar2[0], tar2[2])) {
                            cout << "Yes\n";
                        } else {
                            cout << "No\n";
                        }
                    }
                }
            } else {
                cout << "No\n";
            }
        }
    }
    return 0;
}