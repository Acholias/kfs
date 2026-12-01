ASM = nasm
CC = i686-elf-gcc
LD = ld

ASMFLAGS = -f elf32
CFLAGS = -m32 -nostdlib -nostdinc -fno-builtin -fno-stack-protector \
		 -nostartfiles -nodefaultlibs -ffreestanding -Wall -Wextra -Werror -c
LDFLAGS = -m elf_i386 -T $(SRC_DIR)/linker.ld

SRC_DIR = srcs
BUILD_DIR = build
ISO_DIR = iso
BOOT_DIR = $(ISO_DIR)/boot
GRUB_DIR = $(BOOT_DIR)/grub

C_SOURCES =	$(SRC_DIR)/kernel.c \
			$(SRC_DIR)/cpu/gdt.c \
			$(SRC_DIR)/cpu/panic.c \
			$(SRC_DIR)/cpu/idt.c \
			$(SRC_DIR)/cpu/isr_handler.c \
			$(SRC_DIR)/cpu/exceptions.c \
			$(SRC_DIR)/drivers/vga.c \
			$(SRC_DIR)/drivers/terminal.c \
			$(SRC_DIR)/drivers/screens.c \
			$(SRC_DIR)/drivers/keyboard.c \
			$(SRC_DIR)/drivers/scancode_queue.c \
			$(SRC_DIR)/memory/pmm.c \
			$(SRC_DIR)/memory/heap.c \
			$(SRC_DIR)/memory/paging.c \
			$(SRC_DIR)/memory/vmalloc.c \
			$(SRC_DIR)/shell/shell.c \
			$(SRC_DIR)/shell/shell_color.c \
			$(SRC_DIR)/shell/utils.c \
			$(SRC_DIR)/libk/ft_strlen.c \
			$(SRC_DIR)/libk/ft_list_new.c \
			$(SRC_DIR)/libk/ft_list_size.c \
			$(SRC_DIR)/libk/ft_list_add_back.c \
			$(SRC_DIR)/libk/ft_list_add_front.c \
			$(SRC_DIR)/libk/ft_list_delone.c \
			$(SRC_DIR)/libk/ft_list_clear.c \
			$(SRC_DIR)/libk/ft_memset.c \
			$(SRC_DIR)/libk/ft_memcpy.c \
			$(SRC_DIR)/libk/printk.c

ASM_SOURCES =	$(SRC_DIR)/boot/boot.s \
				$(SRC_DIR)/cpu/gdt_flush.s \
				$(SRC_DIR)/cpu/idt_flush.s \
				$(SRC_DIR)/cpu/isr.s

ASM_OBJECTS = $(patsubst $(SRC_DIR)/%.s,$(BUILD_DIR)/%.o,$(ASM_SOURCES))
C_OBJECTS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(C_SOURCES))
OBJECTS = $(ASM_OBJECTS) $(C_OBJECTS)

KERNEL = $(BUILD_DIR)/kernel.bin
ISO = kfs-3.iso

all: $(ISO)

$(ISO): $(KERNEL)
	@mkdir -p $(GRUB_DIR)
	@cp $(KERNEL) $(BOOT_DIR)/kernel.bin
	@echo '' >> $(GRUB_DIR)/grub.cfg
	@echo 'menuentry "KFS" {' >> $(GRUB_DIR)/grub.cfg
	@echo '	multiboot /boot/kernel.bin' >> $(GRUB_DIR)/grub.cfg
	@echo '	boot' >> $(GRUB_DIR)/grub.cfg
	@echo '}' >> $(GRUB_DIR)/grub.cfg
	@grub-mkrescue -o $(ISO) $(ISO_DIR) 2>/dev/null || grub2-mkrescue -o $(ISO) $(ISO_DIR)
	@echo -e "\033[32mISO créée : $(ISO)\033[0m"

$(KERNEL): $(OBJECTS)
	@mkdir -p $(BUILD_DIR)
	@$(LD) $(LDFLAGS) -o $@ $^
	@echo -e "\033[32mKernel compilé : $(KERNEL)\033[0m"

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.s
	@mkdir -p $(dir $@)
	@$(ASM) $(ASMFLAGS) $< -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) $< -o $@

run: $(ISO)
	qemu-system-i386 -cdrom $(ISO)

debug: $(ISO)
	qemu-system-i386 -cdrom $(ISO) -d int,cpu_reset -no-reboot -no-shutdown -D qemu.log

fclean:
	@rm -rf $(BUILD_DIR) $(ISO_DIR) $(ISO)
	@echo -e "\033[31mFiles and folder : $(BUILD_DIR) $(ISO_DIR) $(ISO) deleted\033[0m"

purge:
	@rm -rf $(BUILD_DIR) $(ISO_DIR) $(ISO)
	@rm -rf qemu.log
	@echo -e "\033[31mFiles and folder : $(BUILD_DIR) $(ISO_DIR) $(ISO) qemu.log deleted\033[0m"


re: fclean all

.PHONY: all fclean re run purge debug
