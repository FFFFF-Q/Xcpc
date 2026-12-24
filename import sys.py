import sys

times = input().split()
m = int(times[0])
n = int(times[1])

rank1 = []
rank2 = []
ans = []
cnt = 0

for line in sys.stdin:
	line = line.rstrip('\r\n')
	if cnt < m :
		cnt += 1
		rank1.append(line)
	
	else:
		rank2.append(line)
for x in range(max(n, m)):
	if x < m:
		if rank1[x] in ans:
			continue
		else:
			ans.append(rank1[x])
	if x < n:
		if rank2[x] in ans:
			continue
		else:
			ans.append(rank2[x])
for a in ans:
	print(a)
		