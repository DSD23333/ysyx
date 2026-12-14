#include <fs.h>
#include <ramdisk.h>
#include <device.h>
#include <memory.h>
#include <common.h>

typedef size_t (*ReadFn) (void *buf, size_t offset, size_t len);
typedef size_t (*WriteFn) (const void *buf, size_t offset, size_t len);

typedef struct {
	char *name;
	size_t size;
	size_t disk_offset;
	ReadFn read;
	WriteFn write;
	size_t cursor;
} Finfo;

enum {
	FD_STDIN, FD_STDOUT, FD_STDERR,
	FD_EVENT,
	FD_FBCTL, FD_FB, FD_DISPLAY_INFO,
	FD_SBCTL, FD_SB,
	FD_END};
static int device_file_idx_max = FD_END;

size_t invalid_read(void *buf, size_t offset, size_t len) {
	panic("should not reach here");
	return 0;
}

size_t invalid_write(const void *buf, size_t offset, size_t len) {
	panic("should not reach here");
	return 0;
}

/* This is the information about all files in disk. */
static Finfo file_table[] __attribute__((used)) = {
	[FD_STDIN ]	= {"stdin"     , 0, 0, invalid_read, invalid_write, -1},
	[FD_STDOUT] = {"stdout"    , 0, 0, invalid_read, serial_write,  -1},
	[FD_STDERR] = {"stderr"    , 0, 0, invalid_read, serial_write,  -1},
	[FD_EVENT ] = {"/dev/event", 0, 0, events_read , invalid_write, -1},
	[FD_FBCTL ] = {"/dev/fbctr", 0, 0, invalid_read, fbctl_write,   -1}, // NOTE: no use yet
	[FD_FB    ] = {"/dev/fb",    0, 0, invalid_read, fb_write,       0},
	[FD_DISPLAY_INFO] = {"/proc/dispinfo", 0, 0, dispinfo_read, invalid_write, -1},
	[FD_SBCTL ]	= {"/dev/sbctl", 0, 0, sbctl_read,   sbctl_write,   -1},
	[FD_SB    ]	= {"/dev/sb"   , 0, 0, invalid_read, sb_write,      -1},
	[FD_END]	= {"END"       , 0, 0, invalid_read, invalid_write, -1},
 
#include "files.h"
};

static int file_num = 0;
void init_fs() {
	file_num = sizeof(file_table) / sizeof(Finfo);

	// add ramdisk type file read & write func ptr and init cursor for the rest
	for (int i = device_file_idx_max + 1; i < file_num; i ++){
		file_table[i].read  = ramdisk_read;
		file_table[i].write = ramdisk_write;
		file_table[i].cursor= 0;
	}

	// init fb with mm not malloc in klib
	AM_GPU_CONFIG_T am_gpu = io_read(AM_GPU_CONFIG);
	extern uint32_t *frame_buf;

	size_t pix_num = (size_t)am_gpu.width * am_gpu.height;
	size_t size = pix_num * 4;
	
	size_t nr_page = (size + PGSIZE - 1) / PGSIZE;
	frame_buf = new_page(nr_page);

	file_table[FD_FB].size = pix_num * 4;

	// set red for debug
	for(int i = 0; i < pix_num; i ++){
		frame_buf[i] = 0x00ff0000;
	}
}

// flags and mode is useless in nanos-lite
int fs_open(const char *pathname, int flags, int mode){
	for (int i = 0; i < file_num; i ++){
		if(strcmp(pathname, file_table[i].name) == 0){
			return i;
		}
	}
	panic("file can not be found [%s]\n", pathname);
	return -1;
}



size_t fs_read(int fd, void *buf, size_t len){
	if(file_table[fd].read == invalid_read) panic("this file[%d] can not read", fd);

	// NOTE: for seek no-support file, we do not manage the cursor and operate them directly
	if(fd == FD_DISPLAY_INFO || fd == FD_EVENT) return file_table[fd].read(buf, 0, len);

	// check open and boundary
	if(file_table[fd].cursor == file_table[fd].size) return 0; // EOF

	size_t count = len; // default
	if(file_table[fd].cursor + len > file_table[fd].size) count = file_table[fd].size - file_table[fd].cursor; // if file can not provide len

	count = file_table[fd].read(buf, file_table[fd].disk_offset + file_table[fd].cursor, count); // update the count if other error happen

	file_table[fd].cursor += count;
	return count;
}





size_t fs_write(int fd, const void *buf, size_t len){
	if(file_table[fd].write == invalid_write) panic("this file[%d] can not write", fd);
 
	// NOTE: for seek no-support file, we do not manage the cursor and operate them directly
	if(fd == FD_STDOUT || fd == FD_STDERR || fd == FD_SBCTL || fd == FD_SB) return file_table[fd].write(buf, 0, len);


	size_t count = len; // default
	if(file_table[fd].cursor + len > file_table[fd].size) count = file_table[fd].size - file_table[fd].cursor; // if len is to large

	count = file_table[fd].write(buf, file_table[fd].disk_offset + file_table[fd].cursor, count); // if more error happen in write count, update count

	file_table[fd].cursor += count; // the final count
	return count;
}





size_t fs_lseek(int fd, size_t offset, int whence){
	if(file_table[fd].cursor == -1) panic("file can not seek");

	switch (whence) {
		case SEEK_SET: file_table[fd].cursor  = offset; break;
		case SEEK_CUR: file_table[fd].cursor += offset; break;
		case SEEK_END: file_table[fd].cursor  = file_table[fd].size + offset; break;
		default: panic("error whence type");
	}
	if(file_table[fd].cursor < 0) panic("seek error");
	return file_table[fd].cursor;
}





int fs_close(int fd){
	// if the file is originally cant seek, do nothing
	if(file_table[fd].cursor == -1) {
		return 0;
	}

	// set cursor as 0
	file_table[fd].cursor = 0;
	return 0;
}
