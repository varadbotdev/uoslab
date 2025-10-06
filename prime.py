def is_prime(n, i=2):
    if n < 2: return False
    if i*i > n: return True
    if n % i == 0: return False
    return is_prime(n, i+1)

def primes(limit, current=2):
    if current > limit: return []
    if is_prime(current): return [current] + primes(limit, current+1)
    return primes(limit, current+1)

print(primes(int(input())))