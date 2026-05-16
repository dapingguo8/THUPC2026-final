def check(N, b, p):
	tmp = N
	digits = []
	while N:
		r = N % b
		digits.append(r)
		N //= b
		for i in range(p - 1):
			if N % b != r:
				return 0
			digits.append(N % b)
			N //= b
	return 1

T = int(input())
while T > 0:
	T -= 1
	N = int(input())

	ans = 0
	if N >= 3:
		ans = 1
	if N % 2 == 0 and N >= 8:
		ans = 2

	i = 3
	while i * i < N:
		if N % i == 0:
			ans += check(N, i - 1, 2) + check(N, N // i - 1, 2)
		i += 1
	if i * i == N:
		ans += check(N, i - 1, 2)

	for i in range(3, 63):
		for j in range(2, 1000001):
			sumk = powj = 1
			for k in range(1, i):
				powj *= j
				sumk += powj
				if sumk > N:
					break
			if sumk > N:
				break
			if N % sumk == 0:
				ans += check(N, j, i)
		if j == 2:
			break

	print(ans)