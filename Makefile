CC := x86_64-elf-gcc
LD := x86_64-elf-ld
INCLUDES := -I include

# ------------------------------------------------------------
# Find all source files under src/ (any directory depth)
# ------------------------------------------------------------
c_source_files := $(shell find src -type f -name '*.c')
asm_source_files := $(shell find src -type f -name '*.asm')

# Convert src/foo/bar.c -> build/foo/bar.o
c_object_files := $(patsubst src/%.c, build/%.o, $(c_source_files))
# Convert src/foo/bar.asm -> build/foo/bar.o
asm_object_files := $(patsubst src/%.asm, build/%.o, $(asm_source_files))

all_object_files := $(c_object_files) $(asm_object_files)

# ------------------------------------------------------------
# Build rules
# ------------------------------------------------------------
# Rule for C files: build/%.o depends on src/%.c
build/%.o: src/%.c
	mkdir -p $(dir $@)
	$(CC) -c $(INCLUDES) -ffreestanding $< -o $@

# Rule for assembly files: build/%.o depends on src/%.asm
build/%.o: src/%.asm
	mkdir -p $(dir $@)
	nasm -f elf64 $< -o $@

# ------------------------------------------------------------
# Targets
# ------------------------------------------------------------
.PHONY: build-x86_64
build-x86_64: $(all_object_files)
	mkdir -p dist/x86_64
	$(LD) -n -o dist/x86_64/kernel.bin -T targets/x86_64/linker.ld $(all_object_files)
	cp dist/x86_64/kernel.bin targets/x86_64/iso/boot/kernel.bin
	grub-mkrescue /usr/lib/grub/i386-pc -o dist/x86_64/kernel.iso targets/x86_64/iso

.PHONY: clean
clean:
	rm -rf build dist

run:
	qemu-system-x86_64 -cdrom dist/x86_64/kernel.iso -m 128M -cpu max