def getMaximumOnes(log, k):
    n = len(log)
    if k >= n:
        return n

    best = 0
    for start in range(n - k + 1):
        run = 0
        for i in range(n):
            in_block = start <= i < start + k
            if log[i] == "1" or in_block:
                run += 1
                best = max(best, run)
            else:
                run = 0
    return best

def longest_unique(s):
    seen = set()
    left = 0
    best = 0
    for right in range(len(s)):
        while s[right] in seen:
            seen.remove(s[left])
            left += 1
        seen.add(s[right])
        best = max(best, right - left + 1)
    return best