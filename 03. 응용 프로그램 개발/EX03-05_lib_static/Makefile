TARGET = mycalStatic2
OBJS = main.o
LIB_DIR = lib
LIB_TARGET = $(LIB_DIR)/libmycal.a
LIB_OBJS = $(LIB_DIR)/plus.o $(LIB_DIR)/minus.o
CC = aarch64-linux-gnu-gcc
AR = aarch64-linux-gnu-ar
CFLAGS = -c

all: lib app
        @echo "build finished!"

# 명령이 없는 코드를 활용하여 libmycal.a 반복 생성 방지
lib: $(LIB_TARGET)

$(LIB_TARGET): $(LIB_OBJS)
        $(AR) crv $(LIB_TARGET) $^

app: $(TARGET)

$(TARGET): $(OBJS)
        $(CC) -o $(TARGET) $^ $(LIB_TARGET)
        
%.o: %.c
        $(CC) $(CFLAGS) -o $@ $<

clean:
        @rm -f $(TARGET) $(OBJS) $(LIB_TARGET) $(LIB_OBJS)
        @echo "clean finished!"

