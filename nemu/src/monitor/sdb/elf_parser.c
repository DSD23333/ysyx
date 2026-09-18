#include <common.h>
#include <stdio.h>
#include <elf.h>

static FILE       *elf_fp;
static Elf32_Ehdr elf_head;
static Elf32_Shdr *section_head_tab;   // a array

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

//NOTE: final output of parsing, set as a global var
func_symbol_tab func_tab = {0};



//NOTE: this debug print func is gen by AI.
static void print_elf_head(void) __attribute_used__;
static void print_elf_head(void) {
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
//NOTE: this debug print func is partly gen by AI.
static void print_section_headers(void) __attribute_used__;
static void print_section_headers(void) {
    if (section_head_tab == NULL || elf_head.e_shnum == 0) {
        printf("Section headers not loaded.\n");
        return;
    }

    printf("\nThere are %d section headers, starting at offset 0x%x:\n\n", elf_head.e_shnum, elf_head.e_shoff);
    printf("Section Headers:\n");
    printf("  [Nr] %-17s %-8s %-8s %-8s %-6s %-2s %-3s %-2s\n",
           "Name", "Type", "Addr", "Off", "Size", "ES", "Flg", "Lk");

    for (int i = 0; i < elf_head.e_shnum; i++) {
        Elf32_Shdr *sh = &section_head_tab[i];
        
        const char *name = (shstrtab && sh->sh_name) ? (shstrtab + sh->sh_name) : "";

        printf("  [%2d] %-17.17s %08x %08x %08x %08x %06x %03x %2d\n",
               i,
               name,
               sh->sh_type,
               sh->sh_addr,
               sh->sh_offset,
               sh->sh_size,
               sh->sh_entsize,
               (unsigned int)sh->sh_flags,
               sh->sh_link);
    }
}
//NOTE: this debug print func is gen by AI.
static void print_symbols(void) __attribute_used__;
static void print_symbols(void) {
    if (symbol_section == NULL || strtab == NULL) {
        printf("Symbol section or strtab not loaded.\n");
        return;
    }

    // 计算符号表中条目的总数量
    int num_symbols = symbol_section_head.sh_size / symbol_section_head.sh_entsize;

    printf("\nSymbol table '.symtab' contains %d entries:\n", num_symbols);
    printf("   [Nr] Value    Size     Type    Bind   Ndx Name\n");

    for (int i = 0; i < num_symbols; i++) {
        Elf32_Sym *sym = &symbol_section[i];

        // 提取符号类型与绑定属性
        unsigned char type = ELF32_ST_TYPE(sym->st_info);
        unsigned char bind = ELF32_ST_BIND(sym->st_info);

        // 将类型转化为可读字符串
        const char *type_str = "NOTYPE";
        switch (type) {
            case STT_OBJECT:  type_str = "OBJECT"; break;
            case STT_FUNC:    type_str = "FUNC";   break;
            case STT_SECTION: type_str = "SECTION";break;
            case STT_FILE:    type_str = "FILE";   break;
            case STT_COMMON:  type_str = "COMMON"; break;
            case STT_TLS:     type_str = "TLS";    break;
        }

        // 将绑定属性转化为可读字符串
        const char *bind_str = "LOCAL";
        switch (bind) {
            case STB_GLOBAL:  bind_str = "GLOBAL"; break;
            case STB_WEAK:    bind_str = "WEAK";   break;
        }

        // 获取符号名称（从 .strtab 偏移处提取）
        const char *name = (sym->st_name != 0) ? (strtab + sym->st_name) : "";

        // 格式化输出 (参考 readelf -s)
        printf("  [%3d] %08x %-8u %-7s %-6s %3d %s\n",
               i,
               sym->st_value,
               sym->st_size,
               type_str,
               bind_str,
               sym->st_shndx,
               name);
    }
}

static void print_func() __attribute_used__;
static void print_func(){
    printf("func num: %d\n",func_tab.count);
    func_symbol *print_st = func_tab.st;
    while (print_st->next != NULL) {
        printf("addr: 0x%08x size: %d\t name: %s\n", print_st->addr,print_st->size, print_st->name);
        print_st = print_st->next;
    }
    printf("addr: 0x%08x size: %d\t name: %s\n", print_st->addr,print_st->size, print_st->name);
}

static void elf_head_parse(){
    count = fread(&elf_head, 52, 1, elf_fp); // hardcode to 32B machine 52B
    if(count != 1){
        Assert(0, "elf parsing error in elf head reading");
    }
}

static void section_head_tab_parse(){
    section_head_tab = calloc(elf_head.e_shnum, elf_head.e_shentsize);

    fseek(elf_fp, elf_head.e_shoff, SEEK_SET);
    count = fread(section_head_tab, elf_head.e_shentsize, elf_head.e_shnum, elf_fp);

    if(count != elf_head.e_shnum){
        Assert(0, "section header tab loding error");
    }
}


static void get_data_form_shrtab(){

    // shstrtab_head
    shstrtab_head = section_head_tab[elf_head.e_shstrndx];
    shstrtab = calloc(1,shstrtab_head.sh_size);
    fseek(elf_fp, shstrtab_head.sh_offset, SEEK_SET);
    count = fread(shstrtab, shstrtab_head.sh_size, 1, elf_fp);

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

    strtab = calloc(1, strtab_head.sh_size);
    fseek(elf_fp, strtab_head.sh_offset, SEEK_SET);
    count = fread(strtab, strtab_head.sh_size, 1, elf_fp);

    symbol_section = calloc(1, symbol_section_head.sh_size);
    fseek(elf_fp, symbol_section_head.sh_offset, SEEK_SET);
    count = fread(symbol_section, symbol_section_head.sh_size, 1, elf_fp);
}

static void get_data_from_symbol_tab(){
    int num_symbols = symbol_section_head.sh_size / symbol_section_head.sh_entsize;

    for(int i = 0; i < num_symbols; i++){

        Elf32_Sym *sym = &symbol_section[i];

        unsigned char type = ELF32_ST_TYPE(sym->st_info);

        if(type == STT_FUNC){
            func_symbol *func = calloc(1, sizeof(func_symbol));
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
void elf_parse(){
    elf_fp = fopen(elf_file, "rb");
    if(elf_fp == NULL){
        Assert(elf_fp, "Can not open '%s'", elf_file);
    }
    elf_head_parse();
    section_head_tab_parse();
    get_data_form_shrtab();
    get_data_from_symbol_tab();

    Log("elf file parsin done!");

    fclose(elf_fp);
}
