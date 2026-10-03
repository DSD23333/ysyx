#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <elf.h>

#include <macro.h>
#include <color.h>

static FILE       *elf_fp;
static Elf32_Ehdr elf_head;
static Elf32_Shdr *section_head_tab;   // a set of heads, so we call it "table"

static Elf32_Shdr shstrtab_head;
static Elf32_Shdr strtab_head;
static Elf32_Shdr symbol_section_head;

static char       *shstrtab;
static char       *strtab;
static Elf32_Sym  *symbol_section;     // a array

static long count = 0; // for fread ret check

struct func_symbol {
    char *name;
    uint32_t addr;
    uint32_t size;
    struct func_symbol *next;
};
typedef  struct func_symbol func_symbol;

struct func_symbol_tab{
    int count;
    func_symbol *st;
    func_symbol *ed;
};
typedef struct func_symbol_tab func_symbol_tab;

func_symbol_tab func_tab = {0};

static void elf_head_parse(){
    count = fread(&elf_head, 52, 1, elf_fp); // hardcode to 32B machine 52B
    if(count != 1){Assert(0, "elf parsing error in elf head reading");}
}

static void section_head_tab_parse(){
    section_head_tab = (Elf32_Shdr *)calloc(elf_head.e_shnum, elf_head.e_shentsize);

    fseek(elf_fp, elf_head.e_shoff, SEEK_SET);
    count = fread(section_head_tab, elf_head.e_shentsize, elf_head.e_shnum, elf_fp);

    if(count != elf_head.e_shnum){Assert(0, "section header tab loding error");}
}

static void get_shstrtab(){
    // shstrtab_head
    shstrtab_head = section_head_tab[elf_head.e_shstrndx];

    shstrtab = (char *)calloc(1,shstrtab_head.sh_size);
    fseek(elf_fp, shstrtab_head.sh_offset, SEEK_SET);
    count = fread(shstrtab, shstrtab_head.sh_size, 1, elf_fp);
}

static void get_sections(){

    for (int i = 0; i < elf_head.e_shnum; i++) {
        Elf32_Shdr *sh = &section_head_tab[i];
        
    // symbol_section_head
        if(sh->sh_type == SHT_SYMTAB){
            symbol_section_head = section_head_tab[i];
            continue;
        }
    // strtab_head
        else if (strcmp(shstrtab + sh->sh_name,".strtab") == 0) {
            strtab_head = section_head_tab[i];
            break;
        }
    }

    symbol_section = (Elf32_Sym*)calloc(1, symbol_section_head.sh_size);
    fseek(elf_fp, symbol_section_head.sh_offset, SEEK_SET);
    count = fread(symbol_section, symbol_section_head.sh_size, 1, elf_fp);

    strtab = (char *)calloc(1, strtab_head.sh_size);
    fseek(elf_fp, strtab_head.sh_offset, SEEK_SET);
    count = fread(strtab, strtab_head.sh_size, 1, elf_fp);

}

static void get_data_from_symbol_section(){
    int num_symbols = symbol_section_head.sh_size / symbol_section_head.sh_entsize;

    for(int i = 0; i < num_symbols; i++){

        Elf32_Sym *sym = &symbol_section[i];

        unsigned char type = ELF32_ST_TYPE(sym->st_info);

        if(type == STT_FUNC){
            func_symbol *func = (func_symbol*)calloc(1, sizeof(func_symbol));
            char *name = strtab + sym->st_name;
            func->name = name;
            func->addr = sym->st_value;
            func->size = sym->st_size;
            func->next = NULL;

            if(func_tab.st == NULL){
                func_tab.st = func;
                func_tab.ed = func;
            }
            else{
                func_tab.ed->next = func;
                func_tab.ed = func;
            }
            func_tab.count += 1;
        }
    }
}


extern char *elf_file;
void load_elf(char *elf_file){
    elf_fp = fopen(elf_file, "rb");
    if(elf_fp == NULL){Assert(elf_fp, "Can not open %s", elf_file);}

    elf_head_parse();
    section_head_tab_parse();
    get_shstrtab();
    get_sections();
    get_data_from_symbol_section();

    printf(BLUE"load elf [%s] done!\n" RESET, elf_file);

    fclose(elf_fp);
}
