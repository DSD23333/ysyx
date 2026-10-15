#include <proc.h>
#include <elf.h>
#include <ramdisk.h>

#ifdef __LP64__
# define Elf_Ehdr Elf64_Ehdr
# define Elf_Phdr Elf64_Phdr
#else
# define Elf_Ehdr Elf32_Ehdr
# define Elf_Phdr Elf32_Phdr
#endif


Elf_Ehdr elf_head = {};
Elf_Phdr pro_head = {}; // which is update in for loop

// FIXME: add pcb and file name feature
static uintptr_t loader(PCB *pcb, const char *filename) {

	// read the elf head
	ramdisk_read(&elf_head, 0, sizeof(Elf_Ehdr));

	// read pro_head info form elf_head
	int pro_head_num = elf_head.e_phnum;
	int pro_head_off = elf_head.e_phoff;

	// read PT_LOAD pro_head
	for(int i = 0; i < pro_head_num; i++){

		ramdisk_read(&pro_head, pro_head_off + i * sizeof(Elf_Phdr), sizeof(Elf_Phdr));

		if(pro_head.p_type == PT_LOAD){

			// NOTE:: it is ok to read p_memsz when there is bss, and then memset to 0
			// but if the file has nothing below data segment, it is dangerous!!
			ramdisk_read((void*)pro_head.p_vaddr, pro_head.p_offset, pro_head.p_memsz);

			// if necessary set bss to 0
			if(pro_head.p_filesz != pro_head.p_memsz){
				memset((void*)pro_head.p_vaddr + pro_head.p_filesz, 0, pro_head.p_memsz - pro_head.p_filesz);
			}
		}
	}

	return elf_head.e_entry;
}

void naive_uload(PCB *pcb, const char *filename) {
	// load and get entry point
	uintptr_t entry = loader(pcb, filename);

	Log("Jump to entry = %p", entry);

	// just call it like func!
	((void(*)())entry) ();
}

