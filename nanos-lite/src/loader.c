#include <proc.h>
#include <elf.h>
#include <ramdisk.h>
#include <fs.h>

#ifdef __LP64__
# define Elf_Ehdr Elf64_Ehdr
# define Elf_Phdr Elf64_Phdr
#else
# define Elf_Ehdr Elf32_Ehdr
# define Elf_Phdr Elf32_Phdr
#endif

#if defined(__ISA_AM_NATIVE__)
# define EXPECT_TYPE EM_X86_64
#elif defined(__ISA_RISCV32__) || defined (__ISA_RISCV32E__) || defined (__ISA_RISCV64__)
# define EXPECT_TYPE EM_RISCV
#else
# error Unsupported ISA
#endif

Elf_Ehdr elf_head = {};
Elf_Phdr pro_head = {}; // which is update in for loop

uintptr_t loader(PCB *pcb, const char *filename) {

	// read the elf head
	int fd = fs_open(filename, 0, 0);
	fs_read(fd, &elf_head, sizeof(Elf_Ehdr));

	// check magic (the type changing below is awesome)
	assert(*(uint32_t *)elf_head.e_ident == 0x464c457f);

	// check ISA
	uint16_t ISA = elf_head.e_machine;

	if(EXPECT_TYPE != ISA) panic("ISA ERROR");



	// read pro_head info form elf_head
	int pro_head_num = elf_head.e_phnum;
	int pro_head_off = elf_head.e_phoff;

	// read PT_LOAD pro_head
	for(int i = 0; i < pro_head_num; i++){

		fs_lseek(fd, pro_head_off + i * sizeof(Elf_Phdr), SEEK_SET);
		fs_read(fd, &pro_head, sizeof(Elf_Phdr));

		if(pro_head.p_type == PT_LOAD){
			Log("PT_LOAD: [%p, %p), filesz=%p, memsz=%p",
        		(void *)pro_head.p_vaddr,
        		(void *)(pro_head.p_vaddr + pro_head.p_memsz),
        		(void *)pro_head.p_filesz,
        		(void *)pro_head.p_memsz);

			// NOTE:: it is ok to read p_memsz when there is bss, and then memset to 0
			// but if the file has nothing below data segment, it is dangerous!!
			fs_lseek(fd, pro_head.p_offset, SEEK_SET);
			fs_read(fd, (void*)pro_head.p_vaddr, pro_head.p_memsz);

			// if necessary set bss to 0
			if(pro_head.p_filesz != pro_head.p_memsz){
				memset((void*)pro_head.p_vaddr + pro_head.p_filesz, 0, pro_head.p_memsz - pro_head.p_filesz);
			}
		}
	}

	fs_close(fd);
	return elf_head.e_entry;
}

// this is a tmp test func
void naive_uload(PCB *pcb, const char *filename) {
	// load and get entry point
	uintptr_t entry = loader(pcb, filename);

	Log("Jump to entry = %p", entry);
	((void(*)())entry) ();
}

