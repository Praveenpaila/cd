def getLargestString(s, k):
    hash = {}
    
    # count frequency
    for i in s:
        hash[i] = hash.get(i, 0) + 1
    
    # sort characters descending
    chars = sorted(hash.keys(), reverse=True)
    
    res = ""
    
    while True:
        flag = False
        
        for i in range(len(chars)):
            ch = chars[i]
            
            if hash[ch] == 0:
                continue
            
            # take up to k times
            take = min(hash[ch], k)
            res += ch * take
            hash[ch] -= take
            
            # if still remaining, need breaker
            if hash[ch] > 0:
                for j in range(i + 1, len(chars)):
                    if hash[chars[j]] > 0:
                        res += chars[j]
                        hash[chars[j]] -= 1
                        break
                else:
                    return res
            
            flag = True
            break
        
        if not flag:
            break
    
    return res