CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
SRCS     = main.cpp Account.cpp Action.cpp BSTree.cpp Manager.cpp

firm: $(SRCS) *.h
	$(CXX) $(CXXFLAGS) -o $@ $(SRCS)

run: firm
	./firm

clean:
	rm -f firm

.PHONY: run clean
