import heapq
import itertools
import os, sys
from io import BytesIO, IOBase

from collections import defaultdict, deque, Counter
from bisect import bisect_left, bisect_right
from heapq import heappush, heappop
from functools import lru_cache, reduce
from itertools import accumulate
from operator import xor
import random
import math
import sys

# sys.setrecursionlimit(10000)
# Fast IO Region
BUFSIZE = 8192


class FastIO(IOBase):
    newlines = 0

    def __init__(self, file):
        self._fd = file.fileno()
        self.buffer = BytesIO()
        self.writable = "x" in file.mode or "r" not in file.mode
        self.write = self.buffer.write if self.writable else None

    def read(self):
        while True:
            b = os.read(self._fd, max(os.fstat(self._fd).st_size, BUFSIZE))
            if not b:
                break
            ptr = self.buffer.tell()
            self.buffer.seek(0, 2), self.buffer.write(b), self.buffer.seek(ptr)
        self.newlines = 0
        return self.buffer.read()

    def readline(self):
        while self.newlines == 0:
            b = os.read(self._fd, max(os.fstat(self._fd).st_size, BUFSIZE))
            self.newlines = b.count(b"\n") + (not b)
            ptr = self.buffer.tell()
            self.buffer.seek(0, 2), self.buffer.write(b), self.buffer.seek(ptr)
        self.newlines -= 1
        return self.buffer.readline()

    def flush(self):
        if self.writable:
            os.write(self._fd, self.buffer.getvalue())
            self.buffer.truncate(0), self.buffer.seek(0)


class IOWrapper(IOBase):
    def __init__(self, file):
        self.buffer = FastIO(file)
        self.flush = self.buffer.flush
        self.writable = self.buffer.writable
        self.write = lambda s: self.buffer.write(s.encode("ascii"))
        self.read = lambda: self.buffer.read().decode("ascii")
        self.readline = lambda: self.buffer.readline().decode("ascii")


sys.stdin, sys.stdout = IOWrapper(sys.stdin), IOWrapper(sys.stdout)
input = lambda: sys.stdin.readline().rstrip("\r\n")
sys.setrecursionlimit(10000)

mag = random.getrandbits(20)

lsum = lambda l, r: (l + r) * (r - l + 1) // 2


class D:
    def __init__(self, type=int):
        self.d = defaultdict(type)
        self.mag = random.getrandbits(20)

    def __setitem__(self, key, value):
        self.d[key + self.mag] = value

    def __getitem__(self, key):
        return self.d[key + self.mag]

    def __delitem__(self, key):
        del self.d[key + self.mag]

    def __contains__(self, key):
        return key + self.mag in self.d

    def __iter__(self):
        self.keys = iter(self.d.keys())
        return self

    def __next__(self):
        return next(self.keys) - self.mag

    def __len__(self):
        return len(self.d)

    def keys(self):
        r = []
        for k in self.d.keys():
            r.append(k - self.mag)
        return r


ii = lambda: int(input())
mii = lambda: map(int, input().split())
fii = lambda: map(float, input().split())
lmii = lambda: list(map(int, input().split()))
i2c = lambda n: chr(ord('a') + n)
c2i = lambda c: ord(c) - ord('a')

mod = 998244353
# mod = 10 ** 9 + 7

res = []
for _ in range(int(input())):
    n = int(input())
    l = list(map(int, input().split()))
    g = l[0]
    for x in l:
        g = math.gcd(g, x)
    for i in range(n):
        l[i] //= g
    s = sum(l)
    n2, n3 = 1, 1
    while s % 2 == 0:
        s //= 2
        n2 += 1
    while s % 3 == 0:
        s //= 3
        n3 += 1
    if s != 1:
        print('No')
        continue
    d = Counter(l)
    M = [[0] * n3 for _ in range(n2)]
    D = {}
    N = n3 + 1
    for i in range(n2):
        for j in range(n3):
            t = 2 ** i * 3 ** j
            M[i][j] = d[t]
            D[t] = i * N + j

    flag = 1
    md = {}
    for i in range(n2):
        for j in range(n3):
            md[i * N + j] = []
    for li, x in enumerate(l):
        if x not in D:
            flag = 0
            break
        i, j = D[x] // N, D[x] % N
        md[i * N + j].append(li + 1)

    if not flag:
        print('No')
        continue

    moves = []

    def right(i, j):
        assert len(md[i * N + j]) >= 3
        M[i][j] -= 3
        M[i][j + 1] += 1
        a1 = md[i * N + j].pop()
        a2 = md[i * N + j].pop()
        a3 = md[i * N + j].pop()
        a = min(a1, a2, a3)
        md[i * N + j + 1].append(a)
        moves.append([3, a1, a2, a3])

    def down(i, j):
        M[i][j] -= 2
        M[i + 1][j] += 1
        assert len(md[i * N + j]) >= 2
        a1 = md[i * N + j].pop()
        a2 = md[i * N + j].pop()
        a = min(a1, a2)
        md[(i + 1) * N + j].append(a)
        moves.append([2, a1, a2])


    for i in range(n2 - 1):
        need = 0
        need_list = [0] * n3
        for j in range(n3 - 1, -1, -1):
            need_list[j] = need
            if M[i][j] >= need:
                if (M[i][j] - need) & 1:
                    need = 3
                else:
                    need = 0
            else:
                need -= M[i][j]
                need *= 3
        if need:
            flag = 0
            break
        for j in range(n3):
            x = need_list[j]
            for _ in range(x // 3):
                right(i, j)
            for _ in range(M[i][j] // 2):
                down(i, j)

    if not flag:
        print('No')
        continue

    for j in range(n3 - 1):
        if M[-1][j] % 3:
            flag = 0
            break
        for _ in range(M[-1][j] // 3):
            right(n2 - 1, j)

    if not flag:
        print('No')
    else:
        print('Yes')
        print(len(moves))
        for row in moves:
            print(*row)
        # res.append('Yes')
        # res.append(str(len(moves)))
        # res.append('\n'.join(' '.join(map(str, row)) for row in moves))

# print('\n'.join(res))