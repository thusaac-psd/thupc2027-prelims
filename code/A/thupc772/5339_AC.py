from collections import Counter

T = int(input())
for _ in range(T):
    a = input()
    b = input()
    ca = Counter(a)
    cb = Counter(b)
    f = 0
    for x in ca:
        if cb[x] % 2 != ca[x] % 2:
            print(0, end="")
            f = 1
            break
    if not f:
        for x in cb:
            if cb[x] % 2 != ca[x] % 2:
                print(0, end="")
                f = 1
                break
        if not f:
            print(1, end="")
