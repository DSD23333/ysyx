#include <fs.h>
#include <ramdisk.h>
#include <device.h>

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

enum {FD_STDIN, FD_STDOUT, FD_STDERR, FD_EVENT, FD_FBCTR, FD_FB, FD_DISPLAY_INFO, FD_END};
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
	[FD_STDIN ]	= {"stdin"     , 0, 0, invalid_read, invalid_write},
	[FD_STDOUT] = {"stdout"    , 0, 0, invalid_read, serial_write },
	[FD_STDERR] = {"stderr"    , 0, 0, invalid_read, serial_write },
	[FD_EVENT ] = {"/dev/event", 0, 0, events_read , invalid_write},
	[FD_FBCTR ] = {"/dev/fbctr", 0, 0, invalid_read, invalid_write},
	[FD_FB    ] = {"/dev/fb",    0, 0, invalid_read, invalid_write},
	[FD_DISPLAY_INFO] = {"/proc/dispinfo", 0, 0, dispinfo_read, invalid_write},
	[FD_END]	= {"END"       , 0, 0, invalid_read, invalid_write},
#include "files.h"
};

static int file_num = 0;
void init_fs() {
	file_num = sizeof(file_table) / sizeof(Finfo);

	// add ramdisk read & write func ptr and init cursor for the rest
	for (int i = device_file_idx_max + 1; i < file_num; i ++){
		file_table[i].read  = ramdisk_read;
		file_table[i].write = ramdisk_write;
		file_table[i].cursor= 0;
	}

	// TODO: initialize the size of /dev/fb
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
	if(fd <= device_file_idx_max){
		return file_table[fd].read(buf, 0, len); // offset is useless here
	}

	// check open and boundary
	if(file_table[fd].cursor == file_table[fd].size) return 0; // EOF

	size_t count = len; // default
	if(file_table[fd].cursor + len > file_table[fd].size) count = file_table[fd].size - file_table[fd].cursor; // if file can not provide len

	count = file_table[fd].read(buf, file_table[fd].disk_offset + file_table[fd].cursor, count); // update the count if other error happen

	file_table[fd].cursor += count;
	return count;
}

// FIXME: like fs_read
size_t fs_write(int fd, const void *buf, size_t len){
	// check open and boundary
	if(fd != 0 && fd != 1 && fd != 2 && fd != 3){
		if(file_table[fd].cursor + len > file_table[fd].size) {
			return -1;
		}
	}

	size_t count = file_table[fd].write(buf, file_table[fd].disk_offset + file_table[fd].cursor, len);
	file_table[fd].cursor += count;
	return count;
}

size_t fs_lseek(int fd, size_t offset, int whence){
	if(fd <= FD_DISPLAY_INFO) panic("file can not seek");

	switch (whence) {
		case SEEK_SET: file_table[fd].cursor  = offset; break;
		case SEEK_CUR: file_table[fd].cursor += offset; break;
		case SEEK_END: file_table[fd].cursor  = file_table[fd].size + offset; break;
		default: panic("error whence type");
	}
	return file_table[fd].cursor;
}

int fs_close(int fd){
	file_table[fd].cursor = 0;
	return 0;
}
