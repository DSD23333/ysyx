#include <stdio.h>
#include <common.h>
#include <Vtop.h>
#include <Vtop___024root.h>

#include <monitor/tools/snapshot.h>
#include <reg/reg.h>

extern Vtop* top;
extern uint8_t pmem[]; // NOTE: do not write *pmem, gcc treats it as another symbol

void save_snapshot(char *filename){
	if(filename == NULL) return;
	char path[32] = {0};
	sprintf(path, "./snap/%s", filename);

	snap_head_t head = {
		.arch        = 4,

		.numb_of_reg = 32,

			// mstatus;
			// mepc   ;
			// mcause ;
			// mtvec  ;
		.numb_of_csr = 4,

		.size_of_mem = CONFIG_MSIZE
	};

	FILE* fp = fopen(path, "wb");

	// write head
	fwrite(&head,             sizeof(snap_head_t),    1, fp);

	// write PC
	fwrite(&(top->PC),        sizeof(top->PC),        1, fp);

	// write regs
	fwrite(&(top->registers), sizeof(top->registers), 1, fp);

	// write csrs
	fwrite(&(top->rootp->top__DOT__i_CSR__DOT__mstatus), head.arch, 1, fp);
	fwrite(&(top->rootp->top__DOT__i_CSR__DOT__mepc),    head.arch, 1, fp);
	fwrite(&(top->rootp->top__DOT__i_CSR__DOT__mcause),  head.arch, 1, fp);
	fwrite(&(top->rootp->top__DOT__i_CSR__DOT__mtvec),   head.arch, 1, fp);

	// write mem
	fwrite(pmem, CONFIG_MSIZE,    1, fp);

	fclose(fp);
	Log("snapshot saved to [%s]", path);
}

void load_snapshot(char *filename) {
    if (filename == NULL) return;

    char path[256];
    snprintf(path, sizeof(path), "./snap/%s", filename);

    FILE *fp = fopen(path, "rb");
    if (fp == NULL) {
        perror("snapshot open failed");
        return;
    }

    snap_head_t head;

    uint32_t pc;
    uint32_t regs[32];

    csr_debug_pack_t csr_pack;

    uint8_t *mem = NULL;

    // ========================================================
    // 1. Read header
    // ========================================================

    if (fread(&head, sizeof(head), 1, fp) != 1) {
        goto fail;
    }

    // Validate snapshot format
    if (head.arch        != 4 ||
        head.numb_of_reg != 32 ||
        head.numb_of_csr != 4 ||
        head.size_of_mem != CONFIG_MSIZE) {

        Log("invalid snapshot format");
        goto fail;
    }

    // ========================================================
    // 2. Read PC
    // ========================================================

    if (fread(&pc, sizeof(pc), 1, fp) != 1) {
        goto fail;
    }

    // ========================================================
    // 3. Read GPRs
    // ========================================================

    if (fread(regs, sizeof(uint32_t), 32, fp) != 32) {
        goto fail;
    }

    // ========================================================
    // 4. Read CSRs
    // ========================================================

    if (fread(&csr_pack.mstatus, sizeof(uint32_t), 1, fp) != 1)
        goto fail;

    if (fread(&csr_pack.mepc, sizeof(uint32_t), 1, fp) != 1)
        goto fail;

    if (fread(&csr_pack.mcause, sizeof(uint32_t), 1, fp) != 1)
        goto fail;

    if (fread(&csr_pack.mtvec, sizeof(uint32_t), 1, fp) != 1)
        goto fail;

    // ========================================================
    // 5. Read memory
    // ========================================================

    mem = (uint8_t *)malloc(CONFIG_MSIZE);

    if (mem == NULL) {
        Log("snapshot memory allocation failed");
        goto fail;
    }

    if (fread(mem, 1, CONFIG_MSIZE, fp) != CONFIG_MSIZE) {
        goto fail;
    }

    fclose(fp);
    fp = NULL;

    // ========================================================
    // 6. Restore NPC state
    // ========================================================

    // Restore memory first
    memcpy(pmem, mem, CONFIG_MSIZE);

    // Restore GPRs
    for (uint32_t i = 0; i < 32; i++) {
        debug_write_reg(regs[i], i);
    }

    // Restore CSRs
    debug_write_csr(csr_pack);

    // Restore PC last
    debug_write_pc(pc);

    free(mem);

    Log("snapshot loaded from [%s]", path);
    return;

fail:
    Log("failed to load snapshot [%s]", path);

    if (fp != NULL)
        fclose(fp);

    free(mem);
}
