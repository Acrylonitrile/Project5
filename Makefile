all: proj5.exe

project5.o: project5.cpp IntersectionSimulationClass.h
	g++ -std=c++98 -Wall -c project5.cpp -o project5.o

IntersectionSimulationClass.o: IntersectionSimulationClass.cpp IntersectionSimulationClass.h EventClass.h SortedListClass.h FIFOQueueClass.h CarClass.h random.h convertToLower.h
	g++ -std=c++98 -Wall -c IntersectionSimulationClass.cpp -o IntersectionSimulationClass.o

EventClass.o: EventClass.cpp EventClass.h constants.h
	g++ -std=c++98 -Wall -c EventClass.cpp -o EventClass.o

CarClass.o: CarClass.cpp CarClass.h constants.h
	g++ -std=c++98 -Wall -c CarClass.cpp -o CarClass.o

random.o: random.cpp random.h
	g++ -std=c++98 -Wall -c random.cpp -o random.o

convertToLower.o: convertToLower.cpp convertToLower.h
	g++ -std=c++98 -Wall -c convertToLower.cpp -o convertToLower.o

proj5.exe: project5.o IntersectionSimulationClass.o EventClass.o CarClass.o random.o convertToLower.o
	g++ -std=c++98 -Wall IntersectionSimulationClass.o EventClass.o CarClass.o random.o convertToLower.o project5.o -o proj5.exe

clean:
	rm -f *.o *.exe