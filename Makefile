# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: lumugot <lumugot@42angouleme.fr>           +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/02 10:35:12 by lumugot           #+#    #+#              #
#    Updated: 2026/12/18 22:48:44 by lumugot          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

ASM = nasm
CC = i686-elf-gcc
LD = ld

ASMFLAGS = -f elf32
CFLAGS = -m32 -nostdlib -nostdinc -fno-builtin -fno-stack-protector \
         -nostartfiles -nodefaultlibs -ffreestanding -Wall -Wextra -Werror \
         -MMD -MP -c
LDFLAGS = -m elf_i386 -T $(SRC_DIR)/linker.ld

SRC_DIR = srcs
BUILD_DIR = build
ISO_DIR = iso
BOOT_DIR = $(ISO_DIR)/boot
GRUB_DIR = $(BOOT_DIR)/grub

ROOT_C =	$(SRC_DIR)/kernel.c

BOOT_ASM =	$(SRC_DIR)/boot/boot.s

CPU_C =		$(SRC_DIR)/cpu/gdt.c \
			$(SRC_DIR)/cpu/idt.c \
			$(SRC_DIR)/cpu/isr_handler.c \
			$(SRC_DIR)/cpu/irq.c \
			$(SRC_DIR)/cpu/pic.c \
			$(SRC_DIR)/cpu/exceptions.c \
			$(SRC_DIR)/cpu/panic.c \
			$(SRC_DIR)/cpu/registers.c \
			$(SRC_DIR)/cpu/stack_save.c

CPU_ASM =	$(SRC_DIR)/cpu/gdt_flush.s \
			$(SRC_DIR)/cpu/idt_flush.s \
			$(SRC_DIR)/cpu/isr.s

DRIVERS_C =	$(SRC_DIR)/drivers/vga.c \
			$(SRC_DIR)/drivers/terminal.c \
			$(SRC_DIR)/drivers/screens.c \
			$(SRC_DIR)/drivers/keyboard.c \
			$(SRC_DIR)/drivers/scancode_queue.c \
			$(SRC_DIR)/drivers/scrollback.c \

MEMORY_C =	$(SRC_DIR)/memory/pmm.c \
			$(SRC_DIR)/memory/paging.c \
			$(SRC_DIR)/memory/heap.c \
			$(SRC_DIR)/memory/vmalloc.c

SIGNALS_C =	$(SRC_DIR)/signals/signal.c

SYSCALL_C = $(SRC_DIR)/syscalls/syscall.c

SHELL_C =	$(SRC_DIR)/shell/shell.c \
			$(SRC_DIR)/shell/commands.c \
			$(SRC_DIR)/shell/cmd_system.c \
			$(SRC_DIR)/shell/cmd_session.c \
			$(SRC_DIR)/shell/cmd_memory.c \
			$(SRC_DIR)/shell/cmd_debug.c \
			$(SRC_DIR)/shell/cmd_test.c \
			$(SRC_DIR)/shell/cmd_color.c \
			$(SRC_DIR)/shell/login.c \
			$(SRC_DIR)/shell/prompt.c 

SESSION_C =	$(SRC_DIR)/session/session.c

LIBK_C =	$(SRC_DIR)/libk/list_add_back.c \
			$(SRC_DIR)/libk/list_add_front.c \
			$(SRC_DIR)/libk/list_clear.c \
			$(SRC_DIR)/libk/list_delone.c \
			$(SRC_DIR)/libk/list_new.c \
			$(SRC_DIR)/libk/list_size.c \
			$(SRC_DIR)/libk/memcpy.c \
			$(SRC_DIR)/libk/memset.c \
			$(SRC_DIR)/libk/memmove.c \
			$(SRC_DIR)/libk/strlen.c \
			$(SRC_DIR)/libk/atoi.c \
			$(SRC_DIR)/libk/strcmp.c \
			$(SRC_DIR)/libk/strncmp.c \
			$(SRC_DIR)/libk/printk.c

C_SOURCES = $(ROOT_C) $(CPU_C) $(DRIVERS_C) $(MEMORY_C) $(SHELL_C) $(LIBK_C) $(SIGNALS_C) $(SYSCALL_C) $(SESSION_C)
ASM_SOURCES = $(BOOT_ASM) $(CPU_ASM)

ASM_OBJECTS = $(patsubst $(SRC_DIR)/%.s,$(BUILD_DIR)/%.o,$(ASM_SOURCES))
C_OBJECTS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(C_SOURCES))
OBJECTS = $(ASM_OBJECTS) $(C_OBJECTS)
DEPS = $(C_OBJECTS:.o=.d)

KERNEL = $(BUILD_DIR)/kernel.bin
ISO = kfs-4.iso

all: $(ISO)

$(ISO): $(KERNEL)
	@mkdir -p $(GRUB_DIR)
	@cp $(KERNEL) $(BOOT_DIR)/kernel.bin
	@printf 'menuentry "KFS-4" {\n\tmultiboot /boot/kernel.bin\n\tboot\n}\n' > $(GRUB_DIR)/grub.cfg
	@grub-mkrescue --compress=xz --fonts= --locales= --themes= -o $(ISO) $(ISO_DIR) 2>/dev/null || grub2-mkrescue --compress=xz --fonts= --locales= --themes= -o $(ISO) $(ISO_DIR)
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
	@qemu-system-i386 -cdrom $(ISO)

debug: $(ISO)
	qemu-system-i386 -cdrom $(ISO) -d int,cpu_reset -no-reboot -no-shutdown -D qemu.log

fclean:
	@rm -rf $(BUILD_DIR) $(ISO_DIR) $(ISO) qemu.log
	@echo -e "\033[31mFiles and folder : $(BUILD_DIR) $(ISO_DIR) $(ISO) qemu.log deleted\033[0m"

purge:
	@rm -rf $(BUILD_DIR) $(ISO_DIR) $(ISO)
	@rm -rf qemu.log
	@echo -e "\033[31mFiles and folder : $(BUILD_DIR) $(ISO_DIR) $(ISO) qemu.log deleted\033[0m"

re: fclean all

-include $(DEPS)

.PHONY: all fclean re run debug purge
