CC := gcc
PKG_CONFIG := pkg-config
CFLAGS := -Wall -Wextra -std=c11 -g $(shell $(PKG_CONFIG) --cflags gtk4)
LDLIBS := $(shell $(PKG_CONFIG) --libs gtk4) -lm
SRC := src/main.c src/academic_calendar.c src/timetable.c src/attendance.c src/projection.c
OBJ := $(SRC:.c=.o)
TARGET := AttendanceCalculator.exe
.PHONY: all clean
all: $(TARGET)
$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $@ $(LDLIBS)
src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@
clean:
	rm -f $(OBJ) $(TARGET)
