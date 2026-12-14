SHELL := /bin/bash
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
# SRC = main.cpp scheduler.cpp fb.cpp fcfs.cpp rr.cpp spn.cpp srt.cpp hrrn.cpp aging.cpp
SRC = main.cpp scheduler.cpp fb.cpp hrrn.cpp aging.cpp fcfs_RR.cpp spn.cpp srt.cpp

# build the program required by the lab (binary name: lab6)
lab6: $(SRC) common.h
	$(CXX) $(CXXFLAGS) $(SRC) -o lab6

# run every case in testcases/ (official ones and ours, same pattern NNx-input.txt / NNx-output.txt)
# prints a score per policy list; "make test V=1" also lists every failing case
test: lab6
	@declare -A P T; pass=0; total=0; failed=""; \
	for f in testcases/*-input.txt; do \
	  id=$$(basename $$f -input.txt); k=$$(sed -n 2p $$f | tr -d '\r'); \
	  total=$$((total+1)); T[$$k]=$$((T[$$k]+1)); \
	  if ./lab6 < $$f 2>/dev/null | diff -q testcases/$$id-output.txt - > /dev/null; \
	  then pass=$$((pass+1)); P[$$k]=$$((P[$$k]+1)); else failed="$$failed $$id"; fi; \
	done; \
	for k in $$(printf '%s\n' "$${!T[@]}" | sort); do printf "  policies %-26s %3d/%-3d\n" "$$k" "$${P[$$k]:-0}" "$${T[$$k]}"; done; \
	echo "PASSED $$pass/$$total"; \
	if [ -n "$(V)" ] && [ -n "$$failed" ]; then echo "FAILED:$$failed"; fi

# show the difference for one case:  make diff ID=07a   (< expected, > yours)
diff: lab6
	./lab6 < testcases/$(ID)-input.txt | diff testcases/$(ID)-output.txt -

clean:
	rm -f lab6