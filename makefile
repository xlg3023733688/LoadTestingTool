main:Source.cpp LoadTestingTool.cpp log.cpp
	g++ Source.cpp LoadTestingTool.cpp log.cpp -o main
.PHONY:clean
clean:
	rm -f main