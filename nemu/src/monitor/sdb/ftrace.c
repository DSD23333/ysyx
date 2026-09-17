#include <common.h>
#include <stdio.h>
#include <elf.h>

static FILE       *fp;
static Elf32_Ehdr elf_head;
static Elf32_Shdr *section_head_tab; // a array

static long count = 0; // for fread check

#define LEN 32
struct symbol_func{
    char name[LEN];
    uint32_t st;
    uint32_t ed;
};
typedef struct symbol_func symbol_func ;

//NOTE: this debug print func is gen by AI.
void print_elf_head(void) {
    printf("ELF Header:\n");
    printf("  Magic:   ");
    for (int i = 0; i < EI_NIDENT; i++) {
        printf("%02x ", elf_head.e_ident[i]);
    }
    printf("\n");

    printf("  Type:                              0x%x (%hu)\n", elf_head.e_type, elf_head.e_type);
    printf("  Machine:                           0x%x (%hu)\n", elf_head.e_machine, elf_head.e_machine);
    printf("  Version:                           0x%x\n",       elf_head.e_version);
    printf("  Entry point address:               0x%x\n",       elf_head.e_entry);
    printf("  Start of program headers:          %u (bytes into file)\n", elf_head.e_phoff);
    printf("  Start of section headers:          %u (bytes into file)\n", elf_head.e_shoff);
    printf("  Flags:                             0x%x\n",       elf_head.e_flags);
    printf("  Size of this header:               %hu (bytes)\n", elf_head.e_ehsize);
    printf("  Size of program headers:           %hu (bytes)\n", elf_head.e_phentsize);
    printf("  Number of program headers:         %hu\n",        elf_head.e_phnum);
    printf("  Size of section headers:           %hu (bytes)\n", elf_head.e_shentsize);
    printf("  Number of section headers:         %hu\n",        elf_head.e_shnum);
    printf("  Section header string table index: %hu\n",        elf_head.e_shstrndx);
}
//NOTE: this debug print func is gen by AI.
void print_section_headers(void) {
    if (section_head_tab == NULL || elf_head.e_shnum == 0) {
        printf("Section headers not loaded.\n");
        return;
    }

    char *shstrtab = NULL;
    if (elf_head.e_shstrndx != SHN_UNDEF && elf_head.e_shstrndx < elf_head.e_shnum) {
        Elf32_Shdr *strtab_hdr = &section_head_tab[elf_head.e_shstrndx];
        shstrtab = malloc(strtab_hdr->sh_size);
        if (shstrtab != NULL) {
            fseek(fp, strtab_hdr->sh_offset, SEEK_SET);
            if (fread(shstrtab, 1, strtab_hdr->sh_size, fp) != strtab_hdr->sh_size) {
                free(shstrtab);
                shstrtab = NULL;
            }
        }
    }

    printf("\nThere are %d section headers, starting at offset 0x%x:\n\n", elf_head.e_shnum, elf_head.e_shoff);
    printf("Section Headers:\n");
    printf("  [Nr] %-17s %-8s %-8s %-8s %-6s %-2s %-3s %-2s\n",
           "Name", "Type", "Addr", "Off", "Size", "ES", "Flg", "Lk");

    for (int i = 0; i < elf_head.e_shnum; i++) {
        Elf32_Shdr *sh = &section_head_tab[i];
        
        const char *name = (shstrtab && sh->sh_name) ? (shstrtab + sh->sh_name) : "";

        printf("  [%2d] %-17.17s %08x %08x %08x %06x %03x %2d\n",
               i,
               name,
               sh->sh_addr,
               sh->sh_offset,
               sh->sh_size,
               sh->sh_entsize,
               (unsigned int)sh->sh_flags,
               sh->sh_link);
    }

    if (shstrtab) {
        free(shstrtab);
    }
}



void elf_head_parse(FILE *fp){
    count = fread(&elf_head, 52, 1, fp); // hardcode to 32B machine 52B
    if(count != 1){
        Assert(0, "elf parsing error in elf head reading");
    }
}

void section_head_parse(){
    section_head_tab = calloc(elf_head.e_shnum, sizeof(Elf32_Shdr));
    fseek(fp, elf_head.e_shoff, SEEK_SET);
    count = fread(section_head_tab, elf_head.e_shentsize, elf_head.e_shnum, fp);
    if(count != elf_head.e_shnum){
        Assert(0, "section header loding error");
    }
}

void init_elf(char *filename){
    fp = fopen(filename, "rb");
    if(fp == NULL){
        Assert(fp, "Can not open '%s'", filename);
    }
    elf_head_parse(fp);
    section_head_parse();
    print_section_headers();

    fclose(fp);
}

void check_parse_res();
