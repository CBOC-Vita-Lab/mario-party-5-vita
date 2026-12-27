SECTIONS {
  .gcov_info ALIGN(4) : {
    __gcov_info_start = .;
    KEEP(*(.gcov_info .gcov_info.*))
    __gcov_info_end = .;
  }
} INSERT AFTER .rodata;
