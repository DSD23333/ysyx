#include <dlfcn.h>
#include <capstone/capstone.h>
#include <common.h>

#if defined(__APPLE__)
#define CS_LIB_SUFFIX "5.dylib"
#elif defined(__linux__)
#define CS_LIB_SUFFIX "so.5"
#else
#error "Unsupported platform"
#endif

using  disasm = size_t (*)(csh handle, const uint8_t *code, size_t code_size, uint64_t address, size_t count, cs_insn **insn);
static disasm cs_disasm_dl = NULL;

using my_free = void (*)(cs_insn *insn, size_t count);
static my_free cs_free_dl = NULL;

static csh handle;

void init_disasm() {
	void *dl_handle;
	dl_handle = dlopen("tools/capstone/repo/libcapstone." CS_LIB_SUFFIX, RTLD_LAZY);
	assert(dl_handle);

	using open = cs_err (*)(cs_arch arch, cs_mode mode, csh *handle);
	open cs_open_dl = NULL;
	cs_open_dl = (open)dlsym(dl_handle, "cs_open");
	assert(cs_open_dl);
	
	cs_disasm_dl = (disasm)dlsym(dl_handle, "cs_disasm");
	assert(cs_disasm_dl);
	
	cs_free_dl = (my_free)dlsym(dl_handle, "cs_free");
	assert(cs_free_dl);
	
	cs_arch arch = CS_ARCH_RISCV;
	cs_mode mode = CS_MODE_RISCV32;
		int ret = cs_open_dl(arch, mode, &handle);
	assert(ret == CS_ERR_OK);
}

void disassemble(char *str, int size, uint64_t pc, uint8_t *code, int nbyte) {
	cs_insn *insn;
	size_t count = cs_disasm_dl(handle, code, nbyte, pc, 0, &insn);
	assert(count == 1);
	int ret = snprintf(str, size, "%s", insn->mnemonic);
	if (insn->op_str[0] != '\0') {
		snprintf(str + ret, size - ret, "\t%s", insn->op_str);	
	}
	cs_free_dl(insn, count);
}
