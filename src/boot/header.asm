section .multiboot_header
header_start:
    ; Magic number
    dd 0xe85250d6
    ; Architecture (0 = i386 protected mode)
    dd 0
    ; Header length
    dd header_end - header_start
    ; Checksum
    dd 0x100000000 - (0xe85250d6 + 0 + (header_end - header_start))

    ; --- MEMORY MAP REQUEST TAG ---
    dw 1          ; Type: MULTIBOOT2_TAG_TYPE_MMAP
    dw 0          ; Flags
    dd 16         ; Tag size (8 byte header + 8 bytes data)
    dd 0          ; Entry size (0 = use default 24 bytes)
    dd 0          ; Entry version
    ; -----------------------------

    ; End tag
    dw 0
    dw 0
    dd 8
header_end: