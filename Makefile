# BLOOD ISLAND - PlayStation 2 (PS2SDK)
#
# Build:   make
# Output:  blood-island.elf
# ISO:     make iso   -> build/blood-island.iso (needs xorriso/genisoimage)

ifeq ($(strip $(PS2SDK)),)
$(error PS2SDK is not set - see README.md section "การติดตั้ง SDK" and export PS2SDK before building)
endif

EE_BIN = blood-island.elf

EE_OBJS = \
	src/core/main.o \
	src/core/bi_boot.o \
	src/core/bi_gfx.o \
	src/core/bi_font.o \
	src/core/bi_input.o \
	src/core/bi_time.o \
	src/anim/bi_anim.o \
	src/ui/bi_ui.o \
	src/camera/bi_camera.o \
	src/player/bi_player.o \
	src/world/bi_terrain.o \
	src/world/bi_scene.o \
	src/render/bi_render.o \
	src/weapons/bi_weapon.o \
	src/combat/bi_bullet.o \
	src/ai/bi_enemy.o \
	src/ai/bi_npc.o

EE_INCS := -Iinclude -Isrc/core -Isrc/ui -Isrc/camera -Isrc/player -Isrc/world -Isrc/render -Isrc/weapons -Isrc/combat -Isrc/ai -Isrc/anim
EE_LIBS = -lpad -ldraw -lgraph -ldma -lpacket -lkernel -lm
EE_CFLAGS += -O2 -G0 -Wall -Wextra

PROTOTYPE_BIN = build/island-prototype.elf
ISO_IMAGE = build/blood-island.iso

.PHONY: all check-sdk iso prototype clean distclean

all: $(EE_BIN)
	@echo "built $(EE_BIN)"

check-sdk:
	@sh tools/check_sdk.sh

iso: $(EE_BIN)
	@sh tools/make_iso.sh

# Previous single file exploration slice, kept as a reference build.
prototype: $(PROTOTYPE_BIN)

$(PROTOTYPE_BIN): prototype/main.c
	@mkdir -p build
	$(EE_CC) $(EE_CFLAGS) $(EE_INCS) -c $< -o build/prototype_main.o
	$(EE_CC) -T$(PS2SDK)/ee/startup/linkfile $(EE_LDFLAGS) -o $@ \
		build/prototype_main.o -L$(PS2SDK)/ee/lib \
		-Wl,-zmax-page-size=128 $(EE_LIBS)

distclean:
	$(RM) $(EE_OBJS) $(EE_BIN) $(ISO_IMAGE)
	$(RM) -r build

include $(PS2SDK)/samples/Makefile.pref
include $(PS2SDK)/samples/Makefile.eeglobal

clean:
	$(RM) $(EE_OBJS) $(EE_BIN) $(ISO_IMAGE)
	$(RM) -r build
