APP_ID ?= demo_kit
APP_NAME ?= Demo Kit

SDK_DIR ?= sdk
BUILD_DIR ?= build/$(APP_ID)
DIST_DIR ?= dist/$(APP_ID).app
DIST_TAR ?= dist/$(APP_ID).app.tar
PORT ?= 8000
APP_SRC_ROOT := examples/$(APP_ID)/src
APP_RES_ROOT := examples/$(APP_ID)/resources

CC := x86_64-elf-gcc
# The flags PeOS builds its own apps with (but -Werror).
CFLAGS ?= -std=gnu11 -O2 -Wall -Wextra -ffreestanding -fno-stack-protector -fno-pie -Wa,--noexecstack -mno-red-zone -mcmodel=kernel
# A PeOS source tree, for sync-sdk and peos-add: the one the kit sits in, or
# a sibling checkout.
PEOS ?= $(if $(wildcard ../userland/apps),..,../peos-starlight)

APP_SRC_C := $(shell find $(APP_SRC_ROOT) -type f -name '*.c' 2>/dev/null)
APP_SRC_S := $(shell find $(APP_SRC_ROOT) -type f -name '*.S' 2>/dev/null)
APP_SRC_s := $(shell find $(APP_SRC_ROOT) -type f -name '*.s' 2>/dev/null)
APP_SRCS := $(APP_SRC_C) $(APP_SRC_S) $(APP_SRC_s)
APP_OBJS := $(patsubst $(APP_SRC_ROOT)/%,$(BUILD_DIR)/%,$(APP_SRCS))
APP_OBJS := $(APP_OBJS:.c=.o)
APP_OBJS := $(APP_OBJS:.S=.o)
APP_OBJS := $(APP_OBJS:.s=.o)
APP_DEPS := $(APP_OBJS:.o=.d)
APP_MANIFEST := examples/$(APP_ID)/bundle/app.ini
SDK_CRT0 := $(SDK_DIR)/crt0.S
SDK_LINKER := $(SDK_DIR)/linker.ld
SDK_LIB := $(SDK_DIR)/lib/libpeos.a
SDK_INCLUDE := $(SDK_DIR)/include
BUILD_CRT0 := $(BUILD_DIR)/crt0.o
DIST_BIN := $(DIST_DIR)/app.bin
DIST_MANIFEST := $(DIST_DIR)/app.ini
APP_RES_FILES := $(shell find $(APP_RES_ROOT) -type f ! -name '.DS_Store' 2>/dev/null)
DIST_RES_FILES := $(patsubst $(APP_RES_ROOT)/%,$(DIST_DIR)/resources/%,$(APP_RES_FILES))

.PHONY: help check-env scaffold check-sources check-strings build package pack serve publish publish-bundle store-pull store-init store-keys clean sync-sdk peos-add

help:
	@echo "Starlight App Kit (standalone-first)"
	@echo "  make scaffold APP_NAME='My App' APP_ID=myapp [TEMPLATE=sdl3|gl] [WIDGET=1]"
	@echo "  make build APP_ID=myapp                     # standalone: dist/myapp.app"
	@echo "  make package APP_ID=myapp                   # alias of build"
	@echo "  make serve APP_ID=myapp [PORT=8000]          # serve it: in PeOS, appget <url> installs it"
	@echo "  make pack APP_ID=myapp                      # dist/myapp.app.tar, what serve serves"
	@echo "  make publish APP_ID=myapp [STORE=store]     # into a PeStore folder, the catalog signed with KEY"
	@echo "  make publish-bundle APP_ID=id BUNDLE=dir     # an app built elsewhere (a port) into the store"
	@echo "  make store-pull [STORE=store]                # the online catalog into STORE, to publish into"
	@echo "  make store-init [STORE=store]                # an empty store, its catalog signed"
	@echo "  make store-keys [KEY=~/.peos/keys/store.key] # the store's key pair, once"
	@echo "  make check-strings APP_ID=myapp             # every language has every sentence"
	@echo "  make sync-sdk PEOS=../peos-starlight         # refresh sdk/ from a PeOS tree"
	@echo "  make peos-add APP_ID=myapp PEOS=../peos-starlight  # add the app to a PeOS tree's image"

check-env:
	python3 scripts/check_env.py --sdk-dir "$(SDK_DIR)"

TEMPLATE ?= slui
scaffold:
	python3 scripts/new_app.py --name "$(APP_NAME)" --id "$(APP_ID)" --template "$(TEMPLATE)" $(if $(WIDGET),--widget)

# Every resources/<language>/String.lang has the keys and %-values of the
# English one, and the keys the code asks for exist.
check-strings:
	python3 scripts/check_strings.py "$(APP_RES_ROOT)" --src "$(APP_SRC_ROOT)"

check-sources:
	@test -n "$(APP_SRCS)" || (echo "No sources found under $(APP_SRC_ROOT)" && exit 1)

$(BUILD_CRT0): $(SDK_CRT0)
	@mkdir -p "$(dir $@)"
	$(CC) $(CFLAGS) -I"$(SDK_INCLUDE)" -c "$<" -o "$@"

$(BUILD_DIR)/%.o: $(APP_SRC_ROOT)/%.c
	@mkdir -p "$(dir $@)"
	$(CC) $(CFLAGS) -I"$(SDK_INCLUDE)" -MMD -MP -c "$<" -o "$@"

$(BUILD_DIR)/%.o: $(APP_SRC_ROOT)/%.S
	@mkdir -p "$(dir $@)"
	$(CC) $(CFLAGS) -I"$(SDK_INCLUDE)" -MMD -MP -c "$<" -o "$@"

$(BUILD_DIR)/%.o: $(APP_SRC_ROOT)/%.s
	@mkdir -p "$(dir $@)"
	$(CC) $(CFLAGS) -I"$(SDK_INCLUDE)" -MMD -MP -c "$<" -o "$@"

# An app with a CMakeLists.txt (new_app.py --template sdl3 or gl, or a port)
# is built with the PeOS ports SDK: the x86_64-peos toolchain and the ports'
# libraries, fetched once into ~/.cache/peos-ports-sdk (scripts/
# fetch_ports_sdk.py; PEOS_PORTS_SDK=<folder> uses one already open).
APP_CMAKE := $(wildcard examples/$(APP_ID)/CMakeLists.txt)
ifneq ($(APP_CMAKE),)
$(DIST_BIN): check-sources $(APP_SRCS) $(APP_CMAKE)
	@mkdir -p "$(DIST_DIR)" "$(BUILD_DIR)"
	@sdk="$${PEOS_PORTS_SDK:-$$(python3 scripts/fetch_ports_sdk.py)}" && test -f "$$sdk/SOURCE" || \
	    { echo "No ports SDK (python3 scripts/fetch_ports_sdk.py)"; exit 1; }; \
	cmake -S "examples/$(APP_ID)" -B "$(BUILD_DIR)/cmake" -DCMAKE_TOOLCHAIN_FILE="$$sdk/cmake/peos-toolchain.cmake" \
	    -DCMAKE_BUILD_TYPE=Release >/dev/null && \
	cmake --build "$(BUILD_DIR)/cmake" -j && \
	"$$sdk/bin/x86_64-peos-strip" -o "$@" "$(BUILD_DIR)/cmake/app.bin"
else
$(DIST_BIN): check-sources $(APP_OBJS) $(BUILD_CRT0) $(SDK_LIB) $(SDK_LINKER)
	@mkdir -p "$(DIST_DIR)"
	$(CC) $(CFLAGS) -I"$(SDK_INCLUDE)" -nostdlib -ffreestanding -fno-pie \
	    -Wl,-T,"$(SDK_LINKER)" -Wl,-z,max-page-size=0x1000 -Wl,-z,noexecstack \
	    "$(BUILD_CRT0)" $(APP_OBJS) "$(SDK_LIB)" -o "$@"
endif

$(DIST_MANIFEST): $(APP_MANIFEST)
	@mkdir -p "$(DIST_DIR)"
	cp "$<" "$@"

$(DIST_DIR)/resources/%: $(APP_RES_ROOT)/%
	@mkdir -p "$(dir $@)"
	cp "$<" "$@"

build: $(DIST_BIN) $(DIST_MANIFEST) $(DIST_RES_FILES)
	@echo "Standalone bundle ready: $(DIST_DIR)"

package: build

# The bundle as one tar, for PeOS's appget: no rebuild of PeOS needed.
pack: build
	python3 scripts/pack_app.py "$(DIST_DIR)" "$(DIST_TAR)"

# PeStore (PeOS 0.14.0): the app into a store folder, the catalog signed.
# Upload STORE as it is to the store's address (scripts/publish_app.py).
# With PORTAL_TOKEN (the portal's Account page): the app goes up to PeOS
# Developer (https://developer.peoverse.com), checked, and to review
# (scripts/portal_upload.py). Without it, the store's own key signs a store
# folder here (scripts/publish_app.py).
STORE ?= store
KEY ?= $(HOME)/.peos/keys/store.key
publish: pack
ifneq ($(PORTAL_TOKEN),)
	python3 scripts/portal_upload.py --tar "$(DIST_TAR)" --shots "examples/$(APP_ID)/store"
else
	python3 scripts/publish_app.py --app-id "$(APP_ID)" --app-dir "examples/$(APP_ID)" --tar "$(DIST_TAR)" \
		--store "$(STORE)" --key "$(KEY)" $(if $(FEATURED),--featured) $(if $(MIN_PEOS),--min-peos "$(MIN_PEOS)")
endif

# An app built elsewhere, as a port (BUNDLE=../peos-d2d/out/d2d.app): its
# app.ini and resources/ are read from the bundle itself.
publish-bundle:
	@test -f "$(BUNDLE)/app.ini" || { echo "publish-bundle: BUNDLE=<the built $(APP_ID).app folder>"; exit 1; }
	@mkdir -p dist
	python3 scripts/pack_app.py "$(BUNDLE)" "dist/$(APP_ID).app.tar"
	python3 scripts/publish_app.py --app-id "$(APP_ID)" --app-dir "$(BUNDLE)" --tar "dist/$(APP_ID).app.tar" \
		--store "$(STORE)" --key "$(KEY)" $(if $(FEATURED),--featured) $(if $(MIN_PEOS),--min-peos "$(MIN_PEOS)")

# The store as it is online (its catalog and signature) into STORE: publish
# adds to that catalog, so pull it first on a machine without the folder.
STORE_URL ?= https://peoverse.com/store
store-pull:
	mkdir -p "$(STORE)"
	curl -sSf "$(STORE_URL)/catalog.json" -o "$(STORE)/catalog.json"
	curl -sSf "$(STORE_URL)/catalog.json.sig" -o "$(STORE)/catalog.json.sig"
	@echo "store-pull: $(STORE)/catalog.json from $(STORE_URL)"

# A store's first catalog, empty and signed (or the one in STORE signed again).
store-init:
	python3 scripts/publish_app.py --init --store "$(STORE)" --key "$(KEY)"

# The store's key pair, once: the private key in KEY (never in git), the
# public one beside it as .pub, for PeOS's /system/config/store.pub.
store-keys:
	@if [ -f "$(KEY)" ]; then echo "store-keys: $(KEY) is there already"; exit 1; fi
	@mkdir -p "$(dir $(KEY))" && chmod 700 "$(dir $(KEY))"
	@openssl ecparam -name prime256v1 -genkey -noout -out "$(KEY)" && chmod 600 "$(KEY)"
	@openssl ec -in "$(KEY)" -pubout -out "$(KEY:.key=.pub)" 2>/dev/null
	@echo "store-keys: private $(KEY) (keep it, never share it); public $(KEY:.key=.pub)"

# Serves the tar on PORT and prints the appget command to type in the VM.
serve: pack
	python3 scripts/serve_app.py "$(DIST_TAR)" --port "$(PORT)"

sync-sdk:
	python3 scripts/sync_sdk.py --peos "$(PEOS)"

# The app's project goes into PeOS's userland/apps/, where the image build
# compiles it like the system apps (make -C $(PEOS) run-hdd to try it).
peos-add: check-sources
	@test -d "$(PEOS)/userland/apps" || (echo "Not a PeOS tree: $(PEOS)" && exit 1)
	rm -rf "$(PEOS)/userland/apps/$(APP_ID)"
	mkdir -p "$(PEOS)/userland/apps/$(APP_ID)"
	cp -R "examples/$(APP_ID)/src" "examples/$(APP_ID)/bundle" "$(PEOS)/userland/apps/$(APP_ID)/"
	if [ -d "$(APP_RES_ROOT)" ]; then cp -R "$(APP_RES_ROOT)" "$(PEOS)/userland/apps/$(APP_ID)/"; fi
	@echo "Added to $(PEOS)/userland/apps/$(APP_ID)"

clean:
	rm -rf "$(BUILD_DIR)" "$(DIST_DIR)" "$(DIST_TAR)"

-include $(APP_DEPS)
