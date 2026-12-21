CXX = g++
CXXFLAGS = -std=c++17 -g -Wall -Wextra -Iinclude

SRCS = src/Tarih.cpp \
       src/DosyaYoneticisi.cpp \
       src/StajBasvurusu.cpp \
       src/StajSonlandirma.cpp \
       src/StajDegerlendirme.cpp \
       src/Kullanici.cpp \
       src/Ogrenci.cpp \
       src/KomisyonUyesi.cpp

OBJS = $(patsubst src/%.cpp,build/%.o,$(SRCS))
TARGET = staj_app

TEST_BINS = tests/test_tarih \
            tests/test_dosya \
            tests/test_basvuru \
            tests/test_degerlendirme

.PHONY: all clean tests test

all: $(TARGET)

build:
	mkdir -p build

build/%.o: src/%.cpp include/%.h | build
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/main.o: main.cpp | build
	$(CXX) $(CXXFLAGS) -c main.cpp -o build/main.o

$(TARGET): $(OBJS) build/main.o
	$(CXX) $(CXXFLAGS) $(OBJS) build/main.o -o $(TARGET)

tests/test_tarih: tests/test_tarih.cpp build/Tarih.o
	$(CXX) $(CXXFLAGS) tests/test_tarih.cpp build/Tarih.o -o $@

tests/test_dosya: tests/test_dosya.cpp $(OBJS)
	$(CXX) $(CXXFLAGS) tests/test_dosya.cpp $(OBJS) -o $@

tests/test_basvuru: tests/test_basvuru.cpp $(OBJS)
	$(CXX) $(CXXFLAGS) tests/test_basvuru.cpp $(OBJS) -o $@

tests/test_degerlendirme: tests/test_degerlendirme.cpp $(OBJS)
	$(CXX) $(CXXFLAGS) tests/test_degerlendirme.cpp $(OBJS) -o $@

tests: $(TEST_BINS)

test: tests
	./tests/test_tarih
	./tests/test_dosya
	./tests/test_basvuru
	./tests/test_degerlendirme

clean:
	rm -rf build $(TARGET) $(TEST_BINS)
