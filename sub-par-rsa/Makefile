

all: decrypt encrypt keygen

tests: numberTheory_CATCH_TESTS ReallyLongInt_CATCH_TESTS

decrypt: decrypt.cpp ReallyLongInt.o numberTheory.h numberTheory.tpp
	g++ -Wall -g -o decrypt decrypt.cpp ReallyLongInt.o

encrypt: encrypt.cpp ReallyLongInt.o numberTheory.h numberTheory.tpp
	g++ -Wall -g -o encrypt encrypt.cpp ReallyLongInt.o

keygen: keygen.cpp primegen.cpp ReallyLongInt.o numberTheory.h numberTheory.tpp
	g++ -Wall -g -o keygen keygen.cpp primegen.cpp ReallyLongInt.o 

ReallyLongInt.o: ReallyLongInt.cpp ReallyLongInt.h
	g++ -Wall -g -c ReallyLongInt.cpp

ReallyLongInt_CATCH_TESTS: test/ReallyLongInt_CATCH_TESTS.cpp ReallyLongInt.cpp ReallyLongInt.h test/catch.hpp
	g++ -Wall -g -I. --coverage -o ReallyLongIntTests test/ReallyLongInt_CATCH_TESTS.cpp ReallyLongInt.cpp

numberTheory_CATCH_TESTS: test/numberTheory_CATCH_TESTS.cpp numberTheory.tpp numberTheory.h ReallyLongInt.o test/catch.hpp
	g++ -Wall -g  -I. --coverage -o numberTheoryTests test/numberTheory_CATCH_TESTS.cpp ReallyLongInt.o

clean:
	rm -f *.o decrypt encrypt keygen ReallyLongIntTests numberTheoryTests
	rm -f -r *.gcda *.gcno *.gcov *.info coverage
	rm -f *~
	rm -f private.key public.key
	rm -f some_file_dec.txt
	rm -f sime_file_enc.txt
