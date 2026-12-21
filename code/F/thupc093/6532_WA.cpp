#include <cstdio>

using namespace std;

const int MAXN = 200005;
const int MAXA = 65;
const int MAXB = 45;

int ea[MAXN], eb[MAXN];
long long cnt[MAXA][MAXB];
long long qf[MAXA][MAXB], pf[MAXA][MAXB];

int nxt[MAXN];
int head[MAXA][MAXB][3];
int tail[MAXA][MAXB][3];

int opD[MAXN];
int opId[MAXN][3];

void appendToken(int a, int b, int channel, int id) {
    nxt[id] = 0;
    if (tail[a][b][channel] == 0) {
        head[a][b][channel] = id;
        tail[a][b][channel] = id;
    } else {
        nxt[tail[a][b][channel]] = id;
        tail[a][b][channel] = id;
    }
}

int mergeList(int x, int y, int &mergedTail) {
    int mergedHead = 0;
    int cur = 0;

    while (x != 0 && y != 0) {
        int id;
        if (x <= y) {
            id = x;
            x = nxt[x];
        } else {
            id = y;
            y = nxt[y];
        }

        if (cur == 0) {
            mergedHead = id;
            cur = id;
        } else {
            nxt[cur] = id;
            cur = id;
        }
    }

    while (x != 0) {
        int id = x;
        x = nxt[x];
        if (cur == 0) {
            mergedHead = id;
            cur = id;
        } else {
            nxt[cur] = id;
            cur = id;
        }
    }

    while (y != 0) {
        int id = y;
        y = nxt[y];
        if (cur == 0) {
            mergedHead = id;
            cur = id;
        } else {
            nxt[cur] = id;
            cur = id;
        }
    }

    if (cur != 0) {
        nxt[cur] = 0;
    }
    mergedTail = cur;
    return mergedHead;
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) {
        return 0;
    }

    while (T--) {
        int n;
        if (scanf("%d", &n) != 1) {
            return 0;
        }

        long long sum = 0;
        long long g = 0;
        bool ok = true;

        for (int i = 1; i <= n; ++i) {
            long long x;
            if (scanf("%lld", &x) != 1) {
                return 0;
            }
            sum += x;

            long long v = x;
            int x2 = 0;
            int x3 = 0;

            while (v % 2 == 0) {
                v /= 2;
                ++x2;
            }
            while (v % 3 == 0) {
                v /= 3;
                ++x3;
            }

            if (i == 1) {
                g = v;
            } else if (v != g) {
                ok = false;
            }

            ea[i] = x2;
            eb[i] = x3;
        }

        int A = 0;
        int B = 0;
        long long target = sum / g;

        while (target % 2 == 0) {
            target /= 2;
            ++A;
        }
        while (target % 3 == 0) {
            target /= 3;
            ++B;
        }

        if (target != 1) {
            ok = false;
        }

        for (int i = 1; i <= n && ok; ++i) {
            if (ea[i] > A || eb[i] > B) {
                ok = false;
            }
        }

        if (!ok) {
            printf("No\n");
            continue;
        }

        for (int a = 0; a <= A; ++a) {
            for (int b = 0; b <= B; ++b) {
                cnt[a][b] = 0;
                qf[a][b] = 0;
                pf[a][b] = 0;
                for (int c = 0; c < 3; ++c) {
                    head[a][b][c] = 0;
                    tail[a][b][c] = 0;
                }
            }
        }

        for (int i = 1; i <= n; ++i) {
            nxt[i] = 0;
            ++cnt[ea[i]][eb[i]];
        }

        for (int b = 0; b < B; ++b) {
            long long p = 0;

            for (int a = 0; a <= A; ++a) {
                long long down = (b == 0 ? 0 : qf[a][b - 1]);
                long long t = cnt[a][b] + down + p;

                if (a < A) {
                    long long q;
                    if (t % 2 == 0) {
                        q = 0;
                    } else {
                        if (t < 3) {
                            ok = false;
                            break;
                        }
                        q = 1;
                    }

                    p = (t - 3 * q) / 2;
                    qf[a][b] = q;
                    pf[a][b] = p;
                } else {
                    if (t % 3 != 0) {
                        ok = false;
                        break;
                    }
                    qf[a][b] = t / 3;
                    pf[a][b] = 0;
                    p = 0;
                }
            }

            if (!ok) {
                break;
            }
        }

        if (ok) {
            long long p = 0;

            for (int a = 0; a <= A; ++a) {
                long long down = (B == 0 ? 0 : qf[a][B - 1]);
                long long t = cnt[a][B] + down + p;

                if (a < A) {
                    if (t % 2 != 0) {
                        ok = false;
                        break;
                    }

                    p = t / 2;
                    qf[a][B] = 0;
                    pf[a][B] = p;
                } else {
                    if (t != 1) {
                        ok = false;
                    }
                    qf[a][B] = 0;
                    pf[a][B] = 0;
                }
            }
        }

        if (!ok) {
            printf("No\n");
            continue;
        }

        for (int i = 1; i <= n; ++i) {
            appendToken(ea[i], eb[i], 0, i);
        }

        int opCnt = 0;

        for (int b = 0; b <= B && ok; ++b) {
            for (int a = 0; a <= A && ok; ++a) {
                int unusedTail;
                int cur = mergeList(head[a][b][0], head[a][b][1], unusedTail);
                cur = mergeList(cur, head[a][b][2], unusedTail);

                for (int c = 0; c < 3; ++c) {
                    head[a][b][c] = 0;
                    tail[a][b][c] = 0;
                }

                if (a == A && b == B) {
                    if (cur == 0 || nxt[cur] != 0) {
                        ok = false;
                    }
                    break;
                }

                long long q = (b < B ? qf[a][b] : 0);
                long long p = pf[a][b];

                for (long long k = 0; k < q; ++k) {
                    if (cur == 0 || nxt[cur] == 0 || nxt[nxt[cur]] == 0) {
                        ok = false;
                        break;
                    }

                    int parent = cur;
                    int child1 = nxt[cur];
                    int child2 = nxt[child1];
                    cur = nxt[child2];

                    nxt[parent] = 0;
                    appendToken(a, b + 1, 2, parent);

                    opD[opCnt] = 3;
                    opId[opCnt][0] = parent;
                    opId[opCnt][1] = child1;
                    opId[opCnt][2] = child2;
                    ++opCnt;
                }

                for (long long k = 0; k < p && ok; ++k) {
                    if (cur == 0 || nxt[cur] == 0) {
                        ok = false;
                        break;
                    }

                    int parent = cur;
                    int child1 = nxt[cur];
                    cur = nxt[child1];

                    nxt[parent] = 0;
                    appendToken(a + 1, b, 1, parent);

                    opD[opCnt] = 2;
                    opId[opCnt][0] = parent;
                    opId[opCnt][1] = child1;
                    ++opCnt;
                }

                if (cur != 0) {
                    ok = false;
                }
            }
        }

        if (!ok) {
            printf("No\n");
            continue;
        }

        printf("Yes\n");
        printf("%d\n", opCnt);

        for (int i = 0; i < opCnt; ++i) {
            printf("%d", opD[i]);
            for (int j = 0; j < opD[i]; ++j) {
                printf(" %d", opId[i][j]);
            }
            printf("\n");
        }
    }

    return 0;
}
