TARGET_DIR = target
OBJ_DIR = $(TARGET_DIR)/obj

SRC_DIR = src
TEST_DIR = tests
VENDOR_DIR = vendor


CPPFLAGS := $(CPPFLAGS) -MMD -MD

CFLAGS := $(CFLAGS) -std=c11 -Wall -Wextra -pedantic -fPIC -DLIBFUN_ASSERTIONS -O0 -g3


SRCS = $(wildcard $(SRC_DIR)/*.c)
TEST_SRCS = $(wildcard $(TEST_DIR)/*.c)

OBJS = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRCS))
LIB_OBJS = $(filter-out $(OBJ_DIR)/main.o,$(OBJS))
TEST_OBJS = $(patsubst $(TEST_DIR)/%.c,$(OBJ_DIR)/%.test.o,$(TEST_SRCS))


TARGET = $(TARGET_DIR)/cm
TEST_TARGETS = $(patsubst $(TEST_DIR)/%.c,$(TARGET_DIR)/%.test,$(TEST_SRCS))

default: all

# External libraries
LIBFUN_DIR := $(VENDOR_DIR)/libfun
LIBFUN_MODE := debug

$(LIBFUN_DIR)/libfun.mk: | $(LIBFUN_DIR)/
	cd $(LIBFUN_DIR)/ && \
		git init -q && \
		git remote add origin https://github.com/metwse/libfun.git && \
		git fetch --depth 1 origin 4c6941f60e9b596a5615152eab48e0e0c958b5ec && \
		git checkout -q FETCH_HEAD

include $(LIBFUN_DIR)/libfun.mk


all: $(TARGET) $(TEST_TARGETS)


# Library & test targets.
$(TARGET): $(OBJS) $(LIBFUN)
	$(CC) $(CFLAGS) -o $@ $^ $(CPPFLAGS)

$(TARGET_DIR)/%.test: $(OBJ_DIR)/%.test.o $(LIB_OBJS) $(LIBFUN)
	$(CC) $(CFLAGS) -o $@ $^ $(CPPFLAGS)


# Object targets.
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)/
	$(CC) $(CFLAGS) -o $@ $< -c $(CPPFLAGS)

$(OBJ_DIR)/%.test.o: $(TEST_DIR)/%.c | $(OBJ_DIR)/
	$(CC) $(CFLAGS) -o $@ $< -c $(CPPFLAGS)


# Automatic directory targets.
.SECONDARY:
$(TARGET_DIR)%/:
	mkdir -p $@
.SECONDARY:
$(VENDOR_DIR)%/:
	mkdir -p $@


clean:
	$(RM) -r $(TARGET_DIR)
clean-vendor:
	$(RM) -r $(VENDOR_DIR)

.PHONY: clean clean-vendor default all

-include $(wildcard $(OBJ_DIR)/*.d)
