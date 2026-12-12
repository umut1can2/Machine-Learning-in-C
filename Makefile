UNAME_S := $(shell uname -s)

ifeq ($(UNAME_S),Darwin)
  CC = /usr/bin/clang
else
  CC = clang
endif
CFLAGS = -Wall -Wextra -std=c11 -O2 -Iinclude
# uyarilari ac, o2 optimizasyon, include yolunu listeye ekle
DBGFLAGS = -Wall -Wextra -std=c11 -g -fsanitize=address -Iinclude
# debug icin gdb ye -g ile gom, san icin ciktiyi ayarla include u gom
LDFLAGS = -lm # lmath otomatik eklenmiyor bazen

SRC_DIR = src
TEST_DIR = tests
BUILD_DIR = build

# src/ ve src/models/ altindaki main.c haric tum .c dosyalari
LIB_SRC = $(filter-out $(SRC_DIR)/main.c, $(wildcard $(SRC_DIR)/*.c $(SRC_DIR)/models/*.c))
MAIN_SRC = $(SRC_DIR)/main.c

# tests/ altindaki tum *_test.c dosyalari ve cikti binary listesi
TEST_SRCS = $(wildcard $(TEST_DIR)/*_test.c)
TEST_BINS = $(patsubst $(TEST_DIR)/%_test.c, $(BUILD_DIR)/%_test, $(TEST_SRCS))

UNAME_S := $(shell uname -s)

ifeq (asm,$(firstword $(MAKECMDGOALS)))
  FN := $(wordlist 2,$(words $(MAKECMDGOALS)),$(MAKECMDGOALS))
  $(eval $(FN):;@:)
endif

# "make test <isim>" yazildiginda ikinci argumani TEST_NAME degiskenine atar
ifeq (test,$(firstword $(MAKECMDGOALS)))
  TEST_NAME := $(word 2,$(MAKECMDGOALS))
  ifneq ($(TEST_NAME),)
    $(eval $(TEST_NAME):;@:)
  endif
endif

.PHONY: all run test clean asm

all: $(BUILD_DIR)/app

$(BUILD_DIR)/app: $(MAIN_SRC) $(LIB_SRC)
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

run: all
	./$(BUILD_DIR)/app

# spesifik veya tum testleri calistirmak icin:
# § make test -> tum testleri calistirir
# §  make test linreg  -> sadece tests/linreg_test.c dosyasini derler ve calistirir
test: $(if $(TEST_NAME),$(BUILD_DIR)/$(TEST_NAME)_test,$(TEST_BINS))
ifneq ($(TEST_NAME),)
	@./$(BUILD_DIR)/$(TEST_NAME)_test
else
	@for bin in $(TEST_BINS); do ./$$bin || exit 1; done
endif

$(BUILD_DIR)/%_test: $(TEST_DIR)/%_test.c $(LIB_SRC)
	@mkdir -p $(BUILD_DIR)
	$(CC) $(DBGFLAGS) $^ -o $@ $(LDFLAGS)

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