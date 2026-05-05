# E-Ticaret Sistemi - Makefile (MinGW ile derlenecektir)
# Kullanim: make

CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

# Kaynak dosyalar
SRCS = main.cpp Modul1.cpp Modul2.cpp Modul3.cpp Modul4.cpp \
       Modul5.cpp Modul6.cpp Modul7.cpp Modul8.cpp

# Hedef çalıştırılabilir
TARGET = eticaret

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRCS)

clean:
	del $(TARGET).exe 2>NUL || rm -f $(TARGET)

.PHONY: all clean
