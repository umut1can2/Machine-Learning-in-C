CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2 -Iinclude
# uyarilari ac, o2 optimizasyon, include yolunu listeye ekle
DBGFLAGS = -Wall -Wextra -std=c11 -g -fsanitize=address -Iinclude
# debug icin gdb ye -g ile gom, san icin ciktiyi ayarla include u gom

SRC_DIR = src
TEST_DIR = tests
BUILD_DIR = build

LIB_SRC = $(filter-out $(SRC_DIR)/main.c, $(wildcard $(SRC_DIR)/*.c)) # main.c haricindeki tum dosyalar
MAIN_SRC = $(SRC_DIR)/main.c
TEST_SRC = $(TEST_DIR)/matrix_test.c

UNAME_S := $(shell uname -s)

# "make asm <fonksiyon_adi>" yazildiginda ikinci argumani FN degiskenine atar
ifeq (asm,$(firstword $(MAKECMDGOALS)))
  FN := $(wordlist 2,$(words $(MAKECMDGOALS)),$(MAKECMDGOALS))
  $(eval $(FN):;@:)
endif

.PHONY: all run test clean asm

all: $(BUILD_DIR)/app

$(BUILD_DIR)/app: $(MAIN_SRC) $(LIB_SRC)
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

run: all
	./$(BUILD_DIR)/app

test: $(TEST_SRC) $(LIB_SRC)
	@mkdir -p $(BUILD_DIR)
	$(CC) $(DBGFLAGS) $^ -o $(BUILD_DIR)/matrix_test
	./$(BUILD_DIR)/matrix_test

clean:
	rm -rf $(BUILD_DIR)

# direkt assembly ciktilarini goruntuleme
# ilerisi icin optimizasyon da yardimci
# derleyici -O2 de oldugu icin zaten temel fonksiyonlari SIMD komutlariyla optimize ediyor.
asm:
	@if [ -z "$(FN)" ]; then echo "Kullanim: make asm <fonksiyon_adi>"; exit 1; fi
	@$(CC) $(CFLAGS) -c $(SRC_DIR)/matrix.c -o /tmp/matrix_inspect.o
ifeq ($(UNAME_S),Darwin)
	@objdump -d --disassemble-symbols=_$(FN) /tmp/matrix_inspect.o
else
	@objdump -d -M intel --disassemble=$(FN) /tmp/matrix_inspect.o
endif
	@rm -f /tmp/matrix_inspect.o