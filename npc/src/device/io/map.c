#include <Vtop.h>
#include <isa.h>
#include <memory/paddr.h>
#include <memory/vaddr.h>
#include <device/map.h>
#include <host/cc_info.h>
// #include <monitor/sdb/trace.h>
extern Vtop* top;

#define IO_SPACE_MAX (32 * 1024 * 1024)

static uint8_t *io_space = NULL; // static start point of IO space
static uint8_t *p_space = NULL;  // point to the last available start point in IO space, add up by new_space()

// assign some free space in io_space for device
uint8_t* new_space(int size) {
    uint8_t *p = p_space;
    // page aligned;
    size = (size + (PAGE_SIZE - 1)) & ~PAGE_MASK;
    p_space += size;
    assert(p_space - io_space < IO_SPACE_MAX);
    return p;
}

static void check_bound(IOMap *map, paddr_t addr) {
    if (map == NULL) {
        Assert(map != NULL, "device: address (" FMT_PADDR ") is out of bound at pc = " FMT_WORD, addr, top->PC);
    } else {
        Assert(addr <= map->high && addr >= map->low,
            "address (" FMT_PADDR ") is out of bound {%s} [" FMT_PADDR ", " FMT_PADDR "] at pc = " FMT_WORD,
            addr, map->name, map->low, map->high, cc_info.PC);
    }
}

static void invoke_callback(io_callback_t c, paddr_t offset, int len, bool is_write) {
    if (c != NULL) { c(offset, len, is_write); }
}

void init_map() {
    io_space = (uint8_t *)malloc(IO_SPACE_MAX);
    assert(io_space);
    p_space = io_space;
}

word_t map_read(paddr_t addr, int len, IOMap *map) {
    assert(len >= 1 && len <= 8);

    // dtrace(map->name, NULL);

    check_bound(map, addr);
    paddr_t offset = addr - map->low;

    invoke_callback(map->callback, offset, len, false); // device will prepare data for host to read
    word_t ret = host_read((char*)map->space + offset, len);
    return ret;
}

void map_write(paddr_t addr, int len, word_t data, IOMap *map) {
    assert(len >= 1 && len <= 8);

    // dtrace(map->name, NULL);

    check_bound(map, addr);
    paddr_t offset = addr - map->low;

    host_write((char*)map->space + offset, len, data);
    invoke_callback(map->callback, offset, len, true); // this call the device to deal the data
}





