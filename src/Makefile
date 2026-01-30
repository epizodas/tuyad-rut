CFLAGS += -I. -I./include -Wall -Wextra
TARGET := tuyad-esp
OBJ_DIR = build
SRCS = $(wildcard *.c)
OBJS = $(patsubst %.c, $(OBJ_DIR)/%.o, $(SRCS))

LIBS = -llink_core -lmiddleware_implementation -largp -lplatform_port -lutils_modules -lblobmsg_json -lubox -lubus

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $@ $(LDFLAGS) $(LIBS)

$(OBJ_DIR)/%.o: %.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

clean:
	$(RM) -rf $(TARGET) $(OBJ_DIR)

.PHONY: all clean