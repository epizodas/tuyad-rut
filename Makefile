CFLAGS = -Wall -Wextra
SRC_DIR := src
OBJ_DIR = obj
TARGET := tuyad
SOURCES := $(wildcard $(SRC_DIR)/*.c)
OBJECTS := $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SOURCES))

TUYA_SDK_ROOT = ./tuya-iot-core-sdk-shared-lib

INCLUDE_PATHS = \
    -I$(TUYA_SDK_ROOT)/utils \
    -I$(TUYA_SDK_ROOT)/interface \
    -I$(TUYA_SDK_ROOT)/include \
    -I$(TUYA_SDK_ROOT)/examples/subdevice_basic_demo \
    -Iinclude

LIB_PATH = -L$(TUYA_SDK_ROOT)/build/lib
LIBS = -llink_core -lmiddleware_implementation -lplatform_port -lutils_modules

RPATH = -Wl,-rpath,$(TUYA_SDK_ROOT)/build/lib

.PHONY: all build main clean run install_libs

all: build_libs main

build_libs:
	mkdir -p $(TUYA_SDK_ROOT)/build
	cd $(TUYA_SDK_ROOT)/build && cmake .. -DBUILD_SHARED_LIBS=ON && make -j$(nproc)

build: $(OBJECTS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) $(INCLUDE_PATHS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

main: build $(OBJECTS)
	$(CC) $(OBJECTS) $(LIB_PATH) $(LIBS) $(RPATH) -o $(TARGET)

clean:
	$(RM) -r $(OBJ_DIR) $(TARGET)

run: $(TARGET)
	./$(TARGET)